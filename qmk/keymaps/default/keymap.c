#include QMK_KEYBOARD_H

enum layer_number {
    _BASE = 0,
    _ARROWS,
    _MOUSE,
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

    /* LAYER1 (Arrows / Media / Symbols)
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
    [_ARROWS] = LAYOUT(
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
    [_MOUSE] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                     KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT, KC_TRNS, KC_TRNS,
        MO(_SCROLL), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, MS_BTN1, MS_BTN2, MS_BTN3, KC_TRNS
    ),

    /* LAYER3 (Scroll): held with Mouse + Left Shift in either order; H/J/K/L scroll left/down/up/right */
    [_SCROLL] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    /* LAYER4 (Game): toggled with Arrows + G; Alt becomes SPC; GUI becomes Alt and MO2 becomes GUI */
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

// Left Shift then Mouse also opens Scroll, hiding Shift from the host so the wheel isn't read as Shift+wheel.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static bool scrolling, restore_shift;

    if (keycode == KC_LSFT && !record->event.pressed) {
        restore_shift = false;
    } else if (keycode == MO(_MOUSE)) {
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
    bool        wanted    = layer_state_is(_MOUSE) && (get_mods() & MOD_MASK_CTRL);

    if (wanted != precision) {
        precision    = wanted;
        mk_max_speed = wanted ? MOUSEKEY_PRECISION_SPEED : MOUSEKEY_MAX_SPEED;
    }
}

#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

enum mod_icon { ICON_GUI, ICON_ALT, ICON_CTL, ICON_SFT };

static const char PROGMEM box_outline[32] = {
    0xFC, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0xFC, 0x00,
    0x1F, 0x20, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x20, 0x1F, 0x00
};
static const char PROGMEM box_fill[32] = {
    0xFC, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE, 0xFC, 0x00,
    0x1F, 0x3F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x3F, 0x1F, 0x00
};
static const char PROGMEM mod_glyphs[][32] = {
    [ICON_GUI] = {
        0x00, 0x00, 0x00, 0x30, 0x48, 0x48, 0xF0, 0x40, 0xF0, 0x48, 0x48, 0x30, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x06, 0x09, 0x09, 0x07, 0x01, 0x07, 0x09, 0x09, 0x06, 0x00, 0x00, 0x00, 0x00
    },
    [ICON_ALT] = {
        0x00, 0x00, 0x00, 0x20, 0x20, 0x20, 0x40, 0x80, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00
    },
    [ICON_CTL] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x40, 0x20, 0x40, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00
    },
    [ICON_SFT] = {
        0x00, 0x00, 0x00, 0x80, 0xC0, 0xA0, 0x10, 0x08, 0x10, 0xA0, 0xC0, 0x80, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x08, 0x08, 0x08, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    },
};

// Each icon is 16x16 in a 32px wide buffer: two pages of 16 bytes, and a held mod is drawn inverted.
static void render_mod_icon(enum mod_icon icon, bool held, uint8_t x, uint8_t page) {
    for (uint8_t i = 0; i < 32; i++) {
        uint8_t glyph = pgm_read_byte(&mod_glyphs[icon][i]);
        uint8_t byte  = held ? pgm_read_byte(&box_fill[i]) & ~glyph : pgm_read_byte(&box_outline[i]) | glyph;
        oled_write_raw_byte(byte, (page + i / 16) * 32 + x + i % 16);
    }
}

static const char PROGMEM digits[10][5] = {
    { 0x3E, 0x51, 0x49, 0x45, 0x3E },
    { 0x00, 0x42, 0x7F, 0x40, 0x00 },
    { 0x72, 0x49, 0x49, 0x49, 0x46 },
    { 0x21, 0x41, 0x49, 0x4D, 0x33 },
    { 0x18, 0x14, 0x12, 0x7F, 0x10 },
    { 0x27, 0x45, 0x45, 0x45, 0x39 },
    { 0x3C, 0x4A, 0x49, 0x49, 0x31 },
    { 0x41, 0x21, 0x11, 0x09, 0x07 },
    { 0x36, 0x49, 0x49, 0x49, 0x36 },
    { 0x46, 0x49, 0x49, 0x29, 0x1E },
};

static const char PROGMEM letters[26][5] = {
    ['A' - 'A'] = { 0x7C, 0x12, 0x11, 0x12, 0x7C },
    ['B' - 'A'] = { 0x7F, 0x49, 0x49, 0x49, 0x36 },
    ['C' - 'A'] = { 0x3E, 0x41, 0x41, 0x41, 0x22 },
    ['E' - 'A'] = { 0x7F, 0x49, 0x49, 0x49, 0x41 },
    ['G' - 'A'] = { 0x3E, 0x41, 0x41, 0x51, 0x73 },
    ['L' - 'A'] = { 0x7F, 0x40, 0x40, 0x40, 0x40 },
    ['M' - 'A'] = { 0x7F, 0x02, 0x1C, 0x02, 0x7F },
    ['N' - 'A'] = { 0x7F, 0x04, 0x08, 0x10, 0x7F },
    ['O' - 'A'] = { 0x3E, 0x41, 0x41, 0x41, 0x3E },
    ['R' - 'A'] = { 0x7F, 0x09, 0x19, 0x29, 0x46 },
    ['S' - 'A'] = { 0x26, 0x49, 0x49, 0x49, 0x32 },
    ['U' - 'A'] = { 0x3F, 0x40, 0x40, 0x40, 0x3F },
    ['W' - 'A'] = { 0x3F, 0x40, 0x38, 0x40, 0x3F },
};

static uint8_t glyph_column(char c, uint8_t col) {
    return c >= '0' && c <= '9' ? pgm_read_byte(&digits[c - '0'][col]) : pgm_read_byte(&letters[c - 'A'][col]);
}

// The OLED font only aligns to 6px cells, so words are drawn by pixel to center them on the 32px width.
static void render_word_centered(const char *word, uint8_t page) {
    uint8_t len   = strlen(word);
    uint8_t start = (32 - (len * 6 - 1)) / 2;
    for (uint8_t x = 0; x < 32; x++) {
        uint8_t col  = x - start;
        uint8_t byte = 0;
        if (x >= start && col < len * 6 && col % 6 < 5) {
            byte = glyph_column(word[col / 6], col % 6);
        }
        oled_write_raw_byte(byte, page * 32 + x);
    }
}

#define WPM_HISTORY 30

static uint8_t wpm_history[WPM_HISTORY];

static uint8_t wpm_row(uint8_t wpm, uint8_t peak) {
    return 30 - (uint16_t)MIN(wpm, peak) * 29 / peak;
}

// 32x32 box with a dotted grid, scrolling one sample per second, scaled to the recent peak (at least 60 WPM).
static void render_wpm_graph(uint8_t page) {
    static uint32_t sampled = 0;
    if (timer_elapsed32(sampled) >= 1000) {
        sampled = timer_read32();
        memmove(wpm_history, wpm_history + 1, WPM_HISTORY - 1);
        wpm_history[WPM_HISTORY - 1] = get_current_wpm();
    }

    uint8_t peak = 60;
    for (uint8_t i = 0; i < WPM_HISTORY; i++) {
        peak = MAX(peak, wpm_history[i]);
    }

    for (uint8_t x = 0; x < 32; x++) {
        uint32_t col = 0xFFFFFFFF;
        if (x > 0 && x < 31) {
            col = 1UL | (1UL << 31);
            if (x % 8 == 0) col |= 0x55555555UL;
            if (x % 2 == 0) col |= (1UL << 8) | (1UL << 16) | (1UL << 24);

            uint8_t i    = x - 1;
            uint8_t cur  = wpm_row(wpm_history[i], peak);
            uint8_t prev = i > 0 ? wpm_row(wpm_history[i - 1], peak) : cur;
            for (uint8_t y = MIN(cur, prev); y <= MAX(cur, prev); y++) {
                col |= 1UL << y;
            }
        }
        for (uint8_t p = 0; p < 4; p++) {
            oled_write_raw_byte(col >> (p * 8), (page + p) * 32 + x);
        }
    }
}

static void render_status(void) {
    uint8_t wpm = get_current_wpm();
    char    wpm_text[4];
    uint8_t n = 0;
    if (wpm >= 100) wpm_text[n++] = '0' + wpm / 100;
    if (wpm >= 10) wpm_text[n++] = '0' + wpm / 10 % 10;
    wpm_text[n++] = '0' + wpm % 10;
    wpm_text[n]   = '\0';
    render_wpm_graph(3);
    render_word_centered(wpm_text, 8);

    uint8_t mods = get_mods();
    bool    caps = is_caps_word_on() || host_keyboard_led_state().caps_lock;
    render_mod_icon(ICON_GUI, mods & MOD_MASK_GUI, 0, 10);
    render_mod_icon(ICON_ALT, mods & MOD_MASK_ALT, 16, 10);
    render_mod_icon(ICON_CTL, mods & MOD_MASK_CTRL, 0, 12);
    render_mod_icon(ICON_SFT, (mods & MOD_MASK_SHIFT) || caps, 16, 12);

    const char *layer;
    switch (get_highest_layer(layer_state & ~((layer_state_t)1 << _GAME))) {
        case _ARROWS: layer = "ARROW"; break;
        case _MOUSE:  layer = "MOUSE"; break;
        case _SCROLL: layer = "SCRL"; break;
        default:      layer = "BASE"; break;
    }
    render_word_centered(layer, 15);
    render_word_centered(layer_state_is(_GAME) ? "GAME" : "NORM", 1);
}

// Digits drawn 3x so two of them fill the 32px width; y is in pixels, not pages.
static void render_big_number(uint8_t value, uint8_t y) {
    char text[2] = { '0' + value / 10, '0' + value % 10 };
    for (uint8_t d = 0; d < 2; d++) {
        for (uint8_t col = 0; col < 5; col++) {
            uint8_t bits = glyph_column(text[d], col);
            for (uint8_t row = 0; row < 7; row++) {
                bool on = bits & (1 << row);
                for (uint8_t i = 0; i < 9; i++) {
                    oled_write_pixel(d * 16 + col * 3 + i % 3, y + row * 3 + i / 3, on);
                }
            }
        }
    }
}

// Uptime as a clock: minutes over seconds for the first hour, then hours over minutes.
static void render_uptime(void) {
    uint32_t seconds = sync_timer_read32() / 1000;
    bool     blink   = seconds % 2;
    if (seconds < 3600) {
        render_big_number(seconds / 60, 38);
        render_big_number(seconds % 60, 69);
    } else {
        render_big_number(seconds / 3600 % 24, 38);
        render_big_number(seconds / 60 % 60, 69);
    }
    for (uint8_t i = 0; i < 4; i++) {
        oled_write_pixel(12 + i % 2, 63 + i / 2, blink);
        oled_write_pixel(18 + i % 2, 63 + i / 2, blink);
    }
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_status();
    } else {
        render_uptime();
    }
    return false;
}
#endif
