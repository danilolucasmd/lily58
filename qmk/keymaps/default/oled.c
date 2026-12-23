#include QMK_KEYBOARD_H
#include "layers.h"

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
    // Any redraw turns the OLED back on, so the ticking clock would keep it awake forever.
    // The right half's synced timer can trail the left's activity stamp, wrapping idle to a huge value.
    uint32_t idle = last_input_activity_elapsed();
    if (idle > OLED_TIMEOUT && idle < UINT32_MAX / 2) {
        oled_off();
        return false;
    }
    if (is_keyboard_master()) {
        render_status();
    } else {
        render_uptime();
    }
    return false;
}
#endif
