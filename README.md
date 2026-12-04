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
- Download the firmware [here](https://github.com/danilolucasmd/lily58/actions).
- Connect the left haft of the keyboard to the computer via the usb-c port.
- Press the rest button twice.
- Copy the the `left` haft of the firmware to the `nicenano` drive.
- Disconnect the usb-c, and repeat for the right haft.
- (Optional) If you want to clear all bt profiles and start fresh. Copy over the `reset` firmware to both halves of the keyboard. Repeat the steps above.

## Hardware
- Wired version (QMK)
  - ProMicro atmega32u4 (Arduino)
  - OLED ssd1306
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

## Animations
- [zmk-nice-oled](https://github.com/mctechnology17/zmk-nice-oled)

## Layers
ZMK and QMK share the same layout. The diagram is generated from `config/lily58.keymap` (see `AGENTS.md`).

![Keymap](keymap.svg)

- **Lower:** hold the Backspace thumb or the right outer thumb.
- **Raise:** hold the left outer thumb.
- **Game:** toggle with Lower + G. The Alt/Space thumb becomes a plain Space for instant, holdable jumps, Super becomes Alt, and the Raise key becomes Super.
- **Mod-taps:** Ctrl/Esc and Alt/Space send the modifier instantly; a quick tap sends Esc or Space.
- **Caps Word:** double tap Left Shift.
- **Encoder (ZMK only):** volume.
