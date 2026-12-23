## Lily58 Keyboard Build

This repository contains everything related to my Lily58 keyboard build. It includes the custom keymap, QMK/ZMK firmware configuration, build notes, and any additional files or documentation relevant to this setup.

The Lily58 is a column-staggered ortholinear split mechanical keyboard featuring a 6×4 layout per half, plus an additional 4 thumb keys. It is designed with ergonomics in mind, offering a more natural typing position and improved comfort during long typing sessions.

![20260204_105359](https://github.com/user-attachments/assets/d0d8aff7-7c34-476c-9130-1e7ceed3ec32)

## Firmware
#### QMK
- Clone the [official qmk firmware](https://github.com/qmk/qmk_firmware), and setup `qmk` cli.
- Override the `keyboards/lily58/keymaps/default` dir with the content of the `keymaps/defualt` of this repo.
- Compile the firmware
```bash
qmk compile -kb lily58 -km default
```
- Flash the firmware (on both sides)
```bash
qmk flash -kb lily58 -km default
```
#### ZMK
Builds locally in ZMK's Docker image (`zmkfirmware/zmk-build-arm`), so Docker is the only requirement. The ZMK checkout and build output are cached in `~/.cache/zmk-lily58`.
- Build and flash both halves, left first. The script tells you when to double-tap reset on each half and copies the firmware once the `NICENANO` drive appears.
```bash
./zmk/zmk.sh flash
```
- Flash a single half.
```bash
./zmk/zmk.sh flash left
```
- Build without flashing.
```bash
./zmk/zmk.sh build
```
- (Optional) To clear all bt profiles and start fresh, flash the `reset` firmware to both halves, then flash the normal firmware again.
```bash
./zmk/zmk.sh flash reset
```

## Hardware
- Wired version (QMK)
  - ProMicro atmega32u4 (Arduino)
- Wireless version (ZMK)
  - ProMicro nrf52840 (nice!nano clone)
  - LI-ion battery 301230 (110mah)
- 3D printed case
  - [Gabbajoe printables](https://www.printables.com/model/625411-lily58-keyboard-high-profile-case)
- 3D printed plate (Just got the plate from this project)
  - [kooziecup printables](https://www.printables.com/model/730538-aurora-lily58-mx-style-switch-case)
- 3D printed keycaps (The outer key of the thumb cluster on both halves)
  - [Scottokebs repo](https://github.com/joe-scotto/scottokeeb)

(You need **two** of each component above, one for each haft of the keyboard)

## Displays
#### QMK
The left OLED shows the mode (NORM or GAME), a WPM graph, the held modifiers (Shift also lights up with Caps Word), and the layer. The right OLED shows uptime as a clock. The image is rendered from `qmk/keymaps/default/oled.c` (see `AGENTS.md`).

![QMK OLEDs](oled.svg)

#### ZMK
- [zmk-nice-oled](https://github.com/mctechnology17/zmk-nice-oled)

## Layers
ZMK and QMK share the same layout. The diagram is generated from `config/lily58.keymap` (see `AGENTS.md`).

![Keymap](keymap.svg)

- **Arrows:** hold the Backspace thumb or the right outer thumb.
- **Mouse:** hold the left outer thumb.
- **Scroll:** hold Mouse and Left Shift, in either order; H/J/K/L scroll left/down/up/right.
- **Game:** toggle with Arrows + G. The Alt thumb becomes Space, Super becomes Alt, and the Mouse key becomes Super.
- **Ctrl/Esc:** sends Ctrl instantly; a quick tap sends Esc.
- **Caps Word:** double tap Left Shift.
- **Encoder (ZMK only):** volume.
