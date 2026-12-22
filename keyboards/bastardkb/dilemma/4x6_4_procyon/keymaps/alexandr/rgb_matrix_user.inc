// EMBERS: smoldering fireplace embers for QMK RGB Matrix.
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Setup:
//   1. Put this file next to keymap.c (it must be named rgb_matrix_user.inc)
//   2. In the keymap's rules.mk:  RGB_MATRIX_CUSTOM_USER = yes
//   3. Rebuild and flash. The effect goes to the end of the list (RM_NEXT / RGB_MOD),
//      from code: rgb_matrix_mode(RGB_MATRIX_CUSTOM_EMBERS);
//
// Brightness and speed are changed with the usual RGB keys. Hue and saturation
// are ignored: the colors come from the embers_palette table below.
//
// On their own the embers glow red and only the hottest ones reach a dim dark orange.
// A key press instantly heats its key to the yellow maximum, then the yellow slowly
// fades away and the key cools down to the usual flicker.
// Pressing again brings it back to the maximum. To disable: EMBERS_POKE 0.
//
// Any EMBERS_* value can be overridden in the keymap's config.h without editing this file.
//
// IMPORTANT: do not add #pragma once here, QMK includes this file several times.

RGB_MATRIX_EFFECT(EMBERS)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// ----------------------------- Settings ------------------------------------
// Contribution of the three noise layers to the heat. The sum must not exceed 256.
#    ifndef EMBERS_BED
#        define EMBERS_BED 112 // large patches of heat slowly drifting across the keyboard
#    endif
#    ifndef EMBERS_COAL
#        define EMBERS_COAL 108 // each ember flares up and dies down on its own
#    endif
#    ifndef EMBERS_FLICKER
#        define EMBERS_FLICKER 36 // small fast flicker
#    endif
// Higher value = more dark, almost extinguished embers.
#    ifndef EMBERS_DARKNESS
#        define EMBERS_DARKNESS 70
#    endif
// Heat ceiling without key presses, 0..255: 128 red, 192 dark orange, 255 yellow.
#    ifndef EMBERS_IDLE_MAX
#        define EMBERS_IDLE_MAX 170
#    endif

// Reaction to key presses.
#    ifndef EMBERS_POKE
#        define EMBERS_POKE 1 // 0 = do not react to key presses
#    endif
#    ifndef EMBERS_POKE_RISE_MS
#        define EMBERS_POKE_RISE_MS 50 // time for a key to heat up to the maximum, ms
#    endif
#    ifndef EMBERS_POKE_COOL_MS
#        define EMBERS_POKE_COOL_MS 3000 // cooling: the heat drops to about a third in this time
#    endif

// Colors from a cold ember to a glowing one, {R, G, B}, evenly spaced stops.
// Too yellow: decrease G. Too red: increase G. The first four stops are the embers' own
// colors (up to EMBERS_IDLE_MAX), the last one is only reached by key presses.
static const uint8_t PROGMEM embers_palette[5][3] = {
    {5, 0, 0},      // almost extinguished
    {50, 0, 0},     // dark red
    {125, 5, 0},    // red heat
    {190, 34, 0},   // dark orange
    {255, 100, 6},  // glowing hot, key presses only
};
// ---------------------------------------------------------------------------

static uint8_t embers_hash(uint16_t cell, uint8_t salt) {
    uint16_t v = cell * 25173u + salt * 13849u + 7919u;
    v ^= v >> 7;
    v *= 40503u;
    v ^= v >> 9;
    v *= 25173u;
    return v >> 8;
}

static uint8_t embers_lerp(uint8_t a, uint8_t b, uint8_t frac) {
    return a + (int16_t)(((int32_t)((int16_t)b - a) * frac) >> 8);
}

static uint8_t embers_smooth(uint8_t f) { // 3f^2 - 2f^3
    uint8_t sq = ((uint16_t)f * f) >> 8;
    return ((uint16_t)sq * (uint16_t)(765 - 2 * f)) >> 8;
}

// Smooth noise over time. The upper 16 bits of phase are the segment number, the lower ones the fraction.
// When phase overflows, the sequence wraps around without a jump.
static uint8_t embers_noise(uint32_t phase, uint8_t salt) {
    uint16_t cell = phase >> 16;
    return embers_lerp(embers_hash(cell, salt), embers_hash(cell + 1, salt), embers_smooth(phase >> 8));
}

// Large patches of heat: grid nodes 32 units apart in LED coordinates (0..224 x 0..64).
#    define EMBERS_GRID_W 9
#    define EMBERS_GRID_H 4

#    if EMBERS_POKE > 0
#        include "matrix.h"

#        define EMBERS_FUEL_MAX 0xFFFF

// fuel jumps to the maximum on a key press and cools down, glow follows it quickly but smoothly.
static uint16_t embers_fuel[RGB_MATRIX_LED_COUNT];
static uint16_t embers_glow[RGB_MATRIX_LED_COUNT];

static void embers_update_keys(uint8_t dt, bool init) {
    if (init) {
        memset(embers_fuel, 0, sizeof(embers_fuel));
        memset(embers_glow, 0, sizeof(embers_glow));
    }

    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        embers_fuel[i] -= (uint32_t)embers_fuel[i] * dt / EMBERS_POKE_COOL_MS;
    }

    // Read the matrix directly: on split keyboards each half sees its own keys,
    // no extra synchronization is needed.
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_row_t now = matrix_get_row(row);
        if (!now) continue;
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if (!(now & ((matrix_row_t)1 << col))) continue;
            uint8_t leds[LED_HITS_TO_REMEMBER];
            uint8_t count = rgb_matrix_map_row_column_to_led(row, col, leds);
            for (uint8_t n = 0; n < count; n++) {
                embers_fuel[leds[n]] = EMBERS_FUEL_MAX; // does not cool down while the key is held
            }
        }
    }

    const uint32_t rise = (uint32_t)EMBERS_FUEL_MAX * dt / EMBERS_POKE_RISE_MS;
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        uint32_t glow  = embers_glow[i] + rise;
        embers_glow[i] = glow < embers_fuel[i] ? glow : embers_fuel[i];
    }
}
#    endif

static bool EMBERS(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    static uint32_t phase;
    static uint32_t last_time;
    static uint8_t  grid[EMBERS_GRID_H][EMBERS_GRID_W];

    if (params->iter == 0) {
        // Accumulate the phase instead of multiplying the timer: changing the speed causes no jump.
        uint32_t dt = params->init ? 0 : g_rgb_timer - last_time;
        last_time   = g_rgb_timer;
        if (dt > 200) dt = 200;
        phase += dt * (8 + rgb_matrix_config.speed / 13);
#    if EMBERS_POKE > 0
        embers_update_keys(dt, params->init);
#    endif

        for (uint8_t gy = 0; gy < EMBERS_GRID_H; gy++) {
            for (uint8_t gx = 0; gx < EMBERS_GRID_W; gx++) {
                uint8_t salt = gy * EMBERS_GRID_W + gx;
                // Phase offset, so that the nodes do not change direction at the same time.
                grid[gy][gx] = embers_noise(phase + ((uint32_t)embers_hash(salt, 201) << 8), salt);
            }
        }
    }

    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();

        uint8_t x = g_led_config.point[i].x;
        uint8_t y = g_led_config.point[i].y;
        if (y > 95) y = 95;

        // Layer 1: patches of heat.
        const uint8_t* row = &grid[y >> 5][x >> 5];
        uint8_t        fx  = embers_smooth((x & 31) << 3);
        uint8_t        fy  = embers_smooth((y & 31) << 3);
        uint8_t        bed = embers_lerp(embers_lerp(row[0], row[1], fx), embers_lerp(row[EMBERS_GRID_W], row[EMBERS_GRID_W + 1], fx), fy);

        // Layers 2 and 3: each ember's own rhythm and small flicker.
        uint32_t offset  = (uint32_t)embers_hash(i, 77) << 11;
        uint8_t  coal    = embers_noise(phase * 3 + offset, i);
        uint8_t  flicker = embers_noise(phase * 17 + offset, i ^ 0x5A);

        int16_t heat = ((uint16_t)bed * EMBERS_BED + (uint16_t)coal * EMBERS_COAL) >> 8;
        // Hot embers flicker more, extinguished ones are almost still.
        heat += ((uint16_t)flicker * EMBERS_FLICKER >> 8) * (uint16_t)heat >> 7;

        // Stretch the contrast, otherwise the sum of the noises stays around the middle.
        heat = (heat - EMBERS_DARKNESS) * 2;
        if (heat < 0) heat = 0;
        if (heat > 255) heat = 255;
        heat = (uint16_t)heat * EMBERS_IDLE_MAX / 255; // yellow is reserved for key presses

#    if EMBERS_POKE > 0
        // glow goes from the ember's own flicker (0) to the yellow maximum (0xFFFF).
        heat += (uint32_t)(255 - heat) * embers_glow[i] >> 16;
#    endif

        // Heat -> color, then the overall brightness.
        uint8_t idx  = heat >> 6;
        uint8_t frac = (heat & 63) << 2;
        uint8_t rgb[3];
        for (uint8_t c = 0; c < 3; c++) {
            uint8_t lo = pgm_read_byte(&embers_palette[idx][c]);
            uint8_t hi = pgm_read_byte(&embers_palette[idx + 1][c]);
            rgb[c]     = ((uint16_t)embers_lerp(lo, hi, frac) * (rgb_matrix_config.hsv.v + 1)) >> 8;
        }
        rgb_matrix_set_color(i, rgb[0], rgb[1], rgb[2]);
    }

    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
