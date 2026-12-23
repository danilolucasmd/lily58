#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "qmk_stub.h"
#include "oled.c"

#define WIDTH 32
#define HEIGHT 128
#define SCALE 4
#define GAP 48
#define LABEL 56

layer_state_t   layer_state;
static uint8_t  mods, wpm;
static bool     master, caps;
static uint32_t now;
static uint8_t  buffer[WIDTH * HEIGHT / 8];

uint8_t  get_mods(void) { return mods; }
bool     is_caps_word_on(void) { return caps; }
led_t    host_keyboard_led_state(void) { return (led_t){0}; }
bool     layer_state_is(uint8_t layer) { return layer_state & (1UL << layer); }
uint8_t  get_current_wpm(void) { return wpm; }
bool     is_keyboard_master(void) { return master; }
uint32_t timer_read32(void) { return now; }
uint32_t timer_elapsed32(uint32_t last) { return now - last; }
uint32_t sync_timer_read32(void) { return now; }
uint32_t last_input_activity_elapsed(void) { return 0; }
bool     oled_off(void) { return false; }

uint8_t get_highest_layer(layer_state_t state) {
    for (int8_t i = 31; i > 0; i--) {
        if (state & (1UL << i)) return i;
    }
    return 0;
}

void oled_write_raw_byte(uint8_t data, uint16_t index) { buffer[index] = data; }

void oled_write_pixel(uint8_t x, uint8_t y, bool on) {
    uint8_t *byte = &buffer[x + y / 8 * WIDTH];
    *byte         = on ? *byte | 1 << y % 8 : *byte & ~(1 << y % 8);
}

static bool lit(uint8_t x, uint8_t y) { return buffer[x + y / 8 * WIDTH] & 1 << y % 8; }

struct scenario {
    const char   *title, *subtitle;
    bool          master;
    layer_state_t layers;
    uint8_t       mods;
    uint32_t      uptime_ms;
};

static const struct scenario scenarios[] = {
    {"Left", "normal mode", true, 0, 0, 0},
    {"Left", "game, Arrows + Shift held", true, 1UL << _GAME | 1UL << _ARROWS, MOD_MASK_SHIFT, 0},
    {"Right", "first hour (MM over SS)", false, 0, 0, (12 * 60 + 35) * 1000UL},
    {"Right", "after an hour (HH over MM)", false, 0, 0, (2 * 3600 + 5 * 60 + 1) * 1000UL},
};

static const uint8_t typing[] = {0, 0, 12, 34, 51, 63, 70, 74, 68, 72, 80, 86, 78, 64, 40, 22, 30, 55, 71, 82, 90, 95, 88, 79, 75, 81, 77, 70, 73, 72};

static void render(const struct scenario *s, int column) {
    master      = s->master;
    layer_state = s->layers;
    mods        = s->mods;
    now         = 1000;
    for (uint8_t i = 0; i < sizeof(typing); i++) {
        wpm = typing[i];
        now += 1000;
        oled_task_user();
    }
    if (!master) {
        now = s->uptime_ms;
        oled_task_user();
    }

    int left = GAP / 2 + column * (WIDTH * SCALE + GAP);
    printf("<g transform=\"translate(%d %d)\">\n", left, GAP / 2);
    printf("<rect x=\"-8\" y=\"-8\" width=\"%d\" height=\"%d\" rx=\"6\" class=\"screen\"/>\n", WIDTH * SCALE + 16, HEIGHT * SCALE + 16);
    for (uint8_t y = 0; y < HEIGHT; y++) {
        for (uint8_t x = 0; x < WIDTH; x++) {
            if (!lit(x, y)) continue;
            uint8_t run = 1;
            while (x + run < WIDTH && lit(x + run, y)) run++;
            printf("<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\"/>\n", x * SCALE, y * SCALE, run * SCALE, SCALE);
            x += run - 1;
        }
    }
    printf("<text x=\"%d\" y=\"%d\" class=\"title\">%s</text>\n", WIDTH * SCALE / 2, HEIGHT * SCALE + 30, s->title);
    printf("<text x=\"%d\" y=\"%d\" class=\"subtitle\">%s</text>\n", WIDTH * SCALE / 2, HEIGHT * SCALE + 46, s->subtitle);
    printf("</g>\n");
}

int main(void) {
    int count = sizeof(scenarios) / sizeof(scenarios[0]);
    int width = count * (WIDTH * SCALE + GAP);
    int height = HEIGHT * SCALE + GAP + LABEL;
    printf("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" width=\"%d\" height=\"%d\">\n", width, height, width, height);
    printf("<style>rect{fill:#e6f0ff}rect.screen{fill:#0d0d0d}text{fill:#888;font:14px sans-serif;text-anchor:middle}.title{font-weight:bold;fill:#666}.subtitle{font-size:12px}</style>\n");
    for (int i = 0; i < count; i++) {
        fflush(stdout);
        if (fork() == 0) {
            render(&scenarios[i], i);
            fflush(stdout);
            _exit(0);
        }
        wait(NULL);
    }
    printf("</svg>\n");
    return 0;
}
