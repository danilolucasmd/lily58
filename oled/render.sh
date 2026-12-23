#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
cc -std=gnu11 -Wall -Werror -DOLED_ENABLE '-DQMK_KEYBOARD_H="qmk_stub.h"' -Ioled -Iqmk/keymaps/default oled/preview.c -o "$bin"
"$bin" > oled.svg
