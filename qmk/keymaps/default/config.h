/*
This is the c configuration file for the keymap

Copyright 2012 Jun Wako <wakojun@gmail.com>
Copyright 2015 Jack Humbert

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// Select hand configuration
#define SPLIT_USB_DETECT
#define MASTER_LEFT

// Split ajust
#define SPLIT_USB_TIMEOUT 2000
#define SPLIT_WATCHDOG_ENABLE
#define SPLIT_WATCHDOG_TIMEOUT 3000

// Mouse keys match ZMK's &mmv: a linear ramp over 300 ms to 3000 px/s, reported every 16 ms.
#define MOUSEKEY_INTERVAL 16
#define MOUSEKEY_MOVE_DELTA 1
#define MOUSEKEY_MAX_SPEED 48
#define MOUSEKEY_TIME_TO_MAX 19

// Scroll matches ZMK's &msc: a steady 20 wheel steps per second with no ramp.
#define MOUSEKEY_WHEEL_DELAY 50
#define MOUSEKEY_WHEEL_INTERVAL 50
#define MOUSEKEY_WHEEL_MAX_SPEED 1
#define MOUSEKEY_WHEEL_TIME_TO_MAX 1

// TAP setup
#define TAPPING_TERM 200
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM 0
#define HOLD_ON_OTHER_KEY_PRESS

// Unused one-shot support removed so the firmware fits in flash with the game layer.
#define NO_ACTION_ONESHOT

// Keeps the right OLED awake while typing on the left half.
#define SPLIT_ACTIVITY_ENABLE

// Caps Word
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD
