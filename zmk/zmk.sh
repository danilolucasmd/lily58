#!/usr/bin/env bash
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
cache=${XDG_CACHE_HOME:-$HOME/.cache}/zmk-lily58
image=zmkfirmware/zmk-build-arm:3.5
dev=/dev/disk/by-label/NICENANO
export DOCKER_CONTEXT=${DOCKER_CONTEXT:-default}

usage() {
    echo "usage: $0 build|flash [left|right|reset]  (no side = left, then right)" >&2
    exit 1
}

shield_for() {
    case $1 in
        left) echo "lily58_left nice_oled" ;;
        right) echo "lily58_right nice_oled" ;;
        reset) echo "settings_reset" ;;
        *) usage ;;
    esac
}

build() {
    local target=$1
    mkdir -p "$cache/config"
    cp "$repo/config/west.yml" "$cache/config/west.yml"
    docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
        -e TARGET="$target" -e SHIELD="$(shield_for "$target")" \
        -v "$cache:/ws" -v "$repo:/repo:ro" -w /ws \
        "$image" bash -euo pipefail -c '
            [ -d .west ] || west init -l config
            if ! cmp -s config/west.yml .west/updated-west.yml; then
                west update --fetch-opt=--filter=tree:0
                cp config/west.yml .west/updated-west.yml
            fi
            west zephyr-export >/dev/null
            west build -p auto -s zmk/app -d "build/$TARGET" -b nice_nano_v2 -- \
                -DSHIELD="$SHIELD" -DZMK_CONFIG=/repo/config -DZMK_EXTRA_MODULES=/repo
        '
    echo "Built $target: $cache/build/$target/zephyr/zmk.uf2"
}

spin() {
    local msg=$1 cond=$2 frames='|/-\' i=0
    while eval "$cond" 2>/dev/null; do
        printf '\r%s %s' "$msg" "${frames:i++%4:1}"
        sleep 0.15
    done
    printf '\r%s ✓\n' "$msg"
}

flash() {
    local target=$1 mnt=
    while [[ -e $dev ]]; do sleep 0.3; done
    echo
    echo ">>> Plug in the ${target^^} half and double-tap its reset button."
    until [[ -e $dev ]]; do sleep 0.3; done
    echo "Bootloader found, mounting the drive..."

    for _ in $(seq 20); do
        mnt=$(findmnt -nro TARGET "$(readlink -f "$dev")" || true)
        [[ -n $mnt ]] && break
        udisksctl mount --no-user-interaction -b "$dev" >/dev/null 2>&1 || true
        sleep 0.5
    done
    [[ -n $mnt ]] || { echo "Could not mount $dev" >&2; exit 1; }

    { cp "$cache/build/$target/zephyr/zmk.uf2" "$mnt/" && sync; } 2>/dev/null &
    local pid=$!
    spin "Flashing $target" "kill -0 $pid"
    wait "$pid" || echo "Copy reported an error (the board may have rebooted early); check that the $target half works."
    spin "Waiting for the $target half to reboot" "[[ -e $dev ]]"
    echo "Done: $target flashed and rebooted."
}

[[ $# -ge 1 && $# -le 2 ]] || usage
action=$1
if [[ $# -eq 2 ]]; then
    shield_for "$2" >/dev/null
    targets=("$2")
else
    targets=(left right)
fi
case $action in build | flash) ;; *) usage ;; esac

for t in "${targets[@]}"; do build "$t"; done
if [[ $action == flash ]]; then
    for t in "${targets[@]}"; do flash "$t"; done
fi
