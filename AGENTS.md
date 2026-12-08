# Lily58 keymaps

This repo holds two firmwares for the same keyboard: ZMK (`config/lily58.keymap`, wireless) and QMK (`qmk/keymaps/default/keymap.c`, wired). They share one layout.

## The two keymaps must stay identical

Every layer must match key for key between ZMK and QMK. When you change a key in one, make the same change in the other in the same task. Firmware-only features with no counterpart (Bluetooth, OLED power, the ZMK encoder) are the only allowed differences.

Behaviour should match too. If a change alters timing or how a key resolves (tap vs hold, Caps Word), port it to the other firmware or tell the user why it can't be ported.

## Every layout change updates the diagram

`keymap.svg` is the layout shown in the README. It is generated from the ZMK keymap with [keymap-drawer](https://github.com/caksoylar/keymap-drawer), so never edit it by hand. After any change to keys or layers, regenerate it from the repo root:

```bash
uvx --from keymap-drawer==0.23.0 keymap -c keymap_drawer.config.yaml parse -z config/lily58.keymap \
  | uvx --from keymap-drawer==0.23.0 keymap -c keymap_drawer.config.yaml draw - > keymap.svg
```

Then check the result:

- `grep -oE '>&[A-Za-z_][^;<]*<' keymap.svg` must print nothing. Any hit is a raw binding the config does not know; add a readable label for it under `raw_binding_map` (custom behaviours) or `zmk_keycode_map` (keycodes) in `keymap_drawer.config.yaml` and regenerate.
- If a layer was added, removed, or renamed, or its activation key moved, update the notes under "Layers" in `README.md`.
- Update the ASCII layout comments above each layer in both keymap files so they match the bindings.

## Verifying QMK

QMK must still compile and fit in flash (the ATmega32u4 has little room left). Compile a temporary copy and delete it afterwards, so the user's own `qmk_firmware` keymap stays untouched:

```bash
Q=~/Code/qmk_firmware; T=$Q/keyboards/lily58/keymaps/zz_tmp
cp -r qmk/keymaps/default "$T" && (cd "$Q" && qmk compile -kb lily58 -km zz_tmp); rm -rf "$T" "$Q"/lily58_rev1_zz_tmp.hex
```

## Verifying ZMK

Build both halves locally in Docker and make sure both succeed. Never flash; that needs the user at the board.

```bash
./zmk/zmk.sh build
```
