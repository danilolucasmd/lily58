#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define PROGMEM
#define pgm_read_byte(p) (*(const uint8_t *)(p))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define OLED_TIMEOUT 60000

#define MOD_MASK_CTRL 0x11
#define MOD_MASK_SHIFT 0x22
#define MOD_MASK_ALT 0x44
#define MOD_MASK_GUI 0x88

typedef uint32_t layer_state_t;
typedef enum { OLED_ROTATION_0, OLED_ROTATION_90, OLED_ROTATION_180, OLED_ROTATION_270 } oled_rotation_t;
typedef struct {
    bool caps_lock;
} led_t;

extern layer_state_t layer_state;

uint8_t  get_mods(void);
bool     is_caps_word_on(void);
led_t    host_keyboard_led_state(void);
uint8_t  get_highest_layer(layer_state_t state);
bool     layer_state_is(uint8_t layer);
uint8_t  get_current_wpm(void);
bool     is_keyboard_master(void);
uint32_t timer_read32(void);
uint32_t timer_elapsed32(uint32_t last);
uint32_t sync_timer_read32(void);
uint32_t last_input_activity_elapsed(void);
bool     oled_off(void);
void     oled_write_raw_byte(uint8_t data, uint16_t index);
void     oled_write_pixel(uint8_t x, uint8_t y, bool on);
