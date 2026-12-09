#include QMK_KEYBOARD_H

enum layer_number {
    _BASE = 0,
    _LOWER,
    _RAISE,
    _SCROLL,
    _GAME,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* LAYER0 (Base)
    * ,-----------------------------------------.                    ,-----------------------------------------.
    * |  `   |  1   |  2   |  3   |  4   |  5   |                    |  6   |  7   |  8   |  9   |  0   |  -   |
    * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
    * | Tab  |  Q   |  W   |  E   |  R   |  T   |                    |  Y   |  U   |  I   |  O   |  P   |  \   |
    * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
    * |Ctl/E |  A   |  S   |  D   |  F   |  G   |-------.    ,-------|  H   |  J   |  K   |  L   |  ;   |  '   |
    * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
    * |Shift |  Z   |  X   |  C   |  V   |  B   |  [    |    |   ]   |  N   |  M   |  ,   |  .   |  /   |Shift |
    * `-----------------------------------------/       /     \      \-----------------------------------------'
    *                   | MO2  |  GUI  |   Alt   | BSPC/L1 |  SPC  | Enter | Del  | MO1  |
    *                   |      |       |         |         |       |       |      |      |
    *                   `----------------------------'           '--------------------'
    */
    [_BASE] = LAYOUT(
        KC_GRV,         KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                      KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_TAB,         KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        LCTL_T(KC_ESC), KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                      KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT,        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_LBRC, KC_RBRC, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                                MO(2), KC_LGUI, KC_LALT, LT(1,KC_BSPC), KC_SPC, KC_ENT, KC_DEL, MO(1)
    ),

    /* LAYER1 (Nav / Media / Symbols)
    * ,-----------------------------------------.                    ,-----------------------------------------.
    * | TRNS |      |      |      |      |      |                    | TRNS |  [   |  ]   |  {   |  }   |  =   |
    * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
    * | TRNS |      |      |      |      |      |                    | TRNS | PgUp |      |      |      |  +   |
    * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
    * | TRNS |      |      | PgDn |      | Game |-------.    ,-------| Left | Down |  Up  |Right |      |      |
    * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
    * | TRNS |      |      |      |      |      |      |    |       | Play | Mute | Vol- | Vol+ |      |      |
    * `-----------------------------------------/       /     \      \-----------------------------------------'
    *                   | TRNS |      |      |         |       |      |      | TRNS |
    *                   |      |      |      |         |       |      |      |      |
    *                   `----------------------------'           '--------------------'
    */
    [_LOWER] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_LBRC, KC_RBRC, KC_LCBR, KC_RCBR, KC_EQL,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_PGUP, KC_TRNS, KC_TRNS, KC_TRNS, KC_PLUS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_PGDN, KC_TRNS, TG(_GAME),                 KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_MPLY, KC_MUTE, KC_VOLD, KC_VOLU, KC_TRNS, KC_TRNS,
                                KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    /* LAYER2 (Mouse / F keys)
    * ,-----------------------------------------.                    ,-----------------------------------------.
    * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |                    |  F7  |  F8  |  F9  | F10  | F11  | F12  |
    * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
    * | TRNS | TRNS | TRNS | TRNS | TRNS | TRNS |                    | TRNS |      |      |      |      |      |
    * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
    * | TRNS | TRNS | TRNS | TRNS |      |      |-------.    ,-------| Left | Down |  Up  |Right |      |      |
    * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
    * |Scroll| TRNS | TRNS | TRNS | TRNS | TRNS |      |    |       |      |      |      |      |      |      |
    * `-----------------------------------------/       /     \      \-----------------------------------------'
    *                   | TRNS |      |      |         | Btn1 | Btn2 |      |      |
    *                   |      |      |      |         |       |       |      |      |
    *                   `----------------------------'           '--------------------'
    * Left Shift holds the Scroll layer; Ctrl + Left/Down/Up/Right moves slowly.
    */
    [_RAISE] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                     KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT, KC_TRNS, KC_TRNS,
        MO(_SCROLL), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, MS_BTN1, MS_BTN2, MS_BTN3, KC_TRNS
    ),

    /* LAYER3 (Scroll): held with Raise + Left Shift in either order; H/J/K/L scroll left/down/up/right */
    [_SCROLL] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    /* LAYER4 (Game): toggled with Lower + G; Alt becomes SPC; GUI becomes Alt and MO2 becomes GUI */
    [_GAME] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                KC_LGUI, KC_LALT, KC_SPC,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    )
};

// Mirror ZMK's hold-while-undecided: Ctrl is live from the first instant, tap still sends Esc.
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == LCTL_T(KC_ESC)) {
        if (record->event.pressed) {
            register_mods(MOD_BIT(KC_LCTL));
        } else {
            unregister_mods(MOD_BIT(KC_LCTL));
        }
    }
    return true;
}

// Left Shift then Raise also opens Scroll, hiding Shift from the host so the wheel isn't read as Shift+wheel.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static bool scrolling, restore_shift;

    if (keycode == KC_LSFT && !record->event.pressed) {
        restore_shift = false;
    } else if (keycode == MO(_RAISE)) {
        if (record->event.pressed && (get_mods() & MOD_BIT(KC_LSFT))) {
            del_mods(MOD_BIT(KC_LSFT));
            send_keyboard_report();
            layer_on(_SCROLL);
            scrolling = restore_shift = true;
        } else if (!record->event.pressed && scrolling) {
            layer_off(_SCROLL);
            if (restore_shift) {
                add_mods(MOD_BIT(KC_LSFT));
                send_keyboard_report();
            }
            scrolling = restore_shift = false;
        }
    }
    return true;
}

// Only Left Shift uses this: QMK times the Caps Word double tap from press to press.
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    return keycode == KC_LSFT ? 400 : TAPPING_TERM;
}

// Caps Word: control which keys continue it and which break it.
// Unlike QMK's default, KC_MINS is NOT shifted here, so '-' and '_' type
// literally while Caps Word stays active (matches the ZMK continue-list).
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Continue Caps Word, WITH shift applied (letters get capitalized).
        case KC_A ... KC_Z:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;

        // Continue Caps Word, WITHOUT shifting (typed as-is).
        case KC_1 ... KC_0:
        case KC_MINS:
        case KC_UNDS:
        case KC_BSPC:
        case KC_DEL:
            return true;

        // Holding Shift must NOT break Caps Word — needed so Shift+'-' types
        // '_' (and any other shifted char) while Caps Word stays active.
        case KC_LSFT:
        case KC_RSFT:
            return true;

        // Anything else breaks Caps Word.
        default:
            return false;
    }
}

// Precision mouse: while the mouse layer is active, holding Ctrl caps the cursor
// speed here instead of letting it accelerate up to MOUSEKEY_MAX_SPEED.
#define MOUSEKEY_PRECISION_SPEED 12

void housekeeping_task_user(void) {
    static bool precision = false;
    bool        wanted    = layer_state_is(_RAISE) && (get_mods() & MOD_MASK_CTRL);

    if (wanted != precision) {
        precision    = wanted;
        mk_max_speed = wanted ? MOUSEKEY_PRECISION_SPEED : MOUSEKEY_MAX_SPEED;
    }
}
