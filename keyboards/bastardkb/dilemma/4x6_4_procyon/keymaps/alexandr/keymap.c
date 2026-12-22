/**
 * Copyright 2021 Charly Delay <charly@codesink.dev> (@0xcharly)
 * Copyright 2023 casuanoob <casuanoob@hotmail.com> (@casuanoob)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H
#include "bk_pointing_device.h"

enum dilemma_keymap_layers {
    LAYER_BASE = 0,
    LAYER_NUM,
    LAYER_PTR,
};

_Static_assert(LAYER_PTR == AUTO_MOUSE_DEFAULT_LAYER, "AUTO_MOUSE_DEFAULT_LAYER in config.h must match LAYER_PTR");

// The Argos module owns the tap dance table, so tap/hold keys are built on LT()/MT()
// and handled in process_record_user().

// Tap: the key itself, hold: see tap_hold_get_hold_keycode().
#define TH_GRES LT(0, KC_GRV)  // hold: Esc
#define TH_UPHM LT(0, KC_PGUP) // hold: Home, with Shift: mouse button 5
#define TH_DNEN LT(0, KC_PGDN) // hold: End, with Shift: mouse button 4
#define TH_PLML LT(0, KC_PPLS) // hold: *
#define TH_MNDV LT(0, KC_PMNS) // hold: /
#define TH_TBCW LT(0, KC_TAB)  // hold: Caps Word

// Hold: the modifier, tap: custom action. F21-F23 only make the keycodes unique, they are never sent.
#define TH_CLGU MT(MOD_LGUI, KC_F21) // tap: switch input language
#define TH_TGAL MT(MOD_LALT, KC_F22) // tap: toggle LAYER_PTR
#define TH_NUCT MT(MOD_RCTL, KC_F23) // tap: toggle LAYER_NUM

#define MT_MNSF MT(MOD_LSFT, KC_EQL)
#define MT_EQTL MT(MOD_LCTL, KC_MINS)
#define MT_SLSF MT(MOD_RSFT, KC_QUOT)
#define MT_QTTL MT(MOD_RCTL, KC_BSLS)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [LAYER_BASE] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
       TH_GRES,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,    KC_0, KC_RBRC,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       TH_TBCW,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,       KC_Y,    KC_U,    KC_I,    KC_O,    KC_P, KC_LBRC,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       MT_MNSF,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,       KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN, MT_SLSF,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       MT_EQTL,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,       KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH, MT_QTTL,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                         TH_CLGU,  KC_ENT,  KC_SPC, KC_BSPC,    TH_UPHM, TH_DNEN, TH_TGAL, TH_NUCT
  //                    ╰───────────────────────────────────╯ ╰───────────────────────────────────╯
  ),

  [LAYER_NUM] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
        EE_CLR,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,      KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_CALC,   KC_NO,   KC_NO, RM_NEXT, KC_VOLU, KC_MNXT,    KC_PEQL,   KC_P7,   KC_P8,   KC_P9,  KC_TAB, KC_RGHT,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_PSCR, RM_SPDU, RM_VALU, RM_TOGG, KC_MUTE, KC_MPLY,    TH_PLML,   KC_P4,   KC_P5,   KC_P6,   KC_P0, KC_LEFT,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_SLEP, RM_SPDD, RM_VALD, RM_PREV, KC_VOLD, KC_MPRV,    TH_MNDV,   KC_P1,   KC_P2,   KC_P3, KC_PCMM, KC_PDOT,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
  //                    ╰───────────────────────────────────╯ ╰───────────────────────────────────╯
  ),

  [LAYER_PTR] = LAYOUT(
  // ╭──────────────────────────────────────────────────────╮ ╭──────────────────────────────────────────────────────╮
        KC_ESC,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,      KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
        KC_TAB, DRG_TOG, DRGSCRL, MS_BTN2, MS_BTN1, MS_BTN3,    MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR,   KC_NO,  KC_F12,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_LSFT,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT, KC_RSFT, KC_RSFT,
  // ├──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────┤
       KC_LCTL,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    MS_BTN3, MS_BTN1, MS_BTN2, DRGSCRL, DRG_TOG, KC_RCTL,
  // ╰──────────────────────────────────────────────────────┤ ├──────────────────────────────────────────────────────╯
                         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
  //                    ╰───────────────────────────────────╯ ╰───────────────────────────────────╯
  ),
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [LAYER_BASE] = {ENCODER_CCW_CW(KC_UP, KC_DOWN), ENCODER_CCW_CW(KC_LEFT, KC_RGHT)},
    [LAYER_NUM]  = {ENCODER_CCW_CW(KC_BRIU, KC_BRID), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [LAYER_PTR]  = {ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(MS_WHLL, MS_WHLR)},
};
// clang-format on

// Tap/hold part

static uint16_t tap_hold_get_hold_keycode(uint16_t keycode) {
    switch (keycode) {
        case TH_GRES:
            return KC_ESC;
        case TH_UPHM:
            return KC_HOME;
        case TH_DNEN:
            return KC_END;
        case TH_PLML:
            return KC_PAST;
        case TH_MNDV:
            return KC_PSLS;
        default:
            return KC_NO;
    }
}

static void tap_without_shift(uint16_t keycode) {
    const uint8_t mods = get_mods();
    del_mods(MOD_MASK_SHIFT);
    tap_code16(keycode);
    set_mods(mods);
    send_keyboard_report();
}

static void toggle_pointer_layer(void) {
    // Tell the auto mouse code about manual toggles, otherwise it turns the layer off on timeout.
    if (layer_state_is(LAYER_PTR)) {
        if (get_auto_mouse_toggle()) {
            auto_mouse_toggle();
        }
        layer_off(LAYER_PTR);
    } else {
        if (get_auto_mouse_enable() && !get_auto_mouse_toggle()) {
            auto_mouse_toggle();
        }
        layer_on(LAYER_PTR);
    }
}

// The bk_pointing_device module calls this function and QMK calls it again if it returns true,
// so every branch with side effects must return false.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    const bool is_tap  = record->tap.count > 0;
    const bool pressed = record->event.pressed;

    switch (keycode) {
        case TH_UPHM:
        case TH_DNEN:
            if (pressed && (get_mods() & MOD_MASK_SHIFT)) {
                tap_without_shift(keycode == TH_UPHM ? MS_BTN5 : MS_BTN4);
                return false;
            }
            // fall through
        case TH_GRES:
        case TH_PLML:
        case TH_MNDV:
            if (is_tap) {
                return true;
            }
            if (pressed) {
                register_code16(tap_hold_get_hold_keycode(keycode));
            } else {
                unregister_code16(tap_hold_get_hold_keycode(keycode));
            }
            return false;

        case TH_TBCW:
            if (is_tap) {
                return true;
            }
            if (pressed) {
                caps_word_on();
            }
            return false;

        case TH_CLGU:
            if (!is_tap) {
                return true;
            }
            if (pressed) {
                SEND_STRING(SS_DOWN(X_LGUI) SS_DOWN(X_SPC) SS_DELAY(200) SS_UP(X_SPC) SS_UP(X_LGUI));
            }
            return false;

        case TH_TGAL:
            if (!is_tap) {
                return true;
            }
            if (pressed) {
                toggle_pointer_layer();
            }
            return false;

        case TH_NUCT:
            if (!is_tap) {
                return true;
            }
            if (pressed) {
                layer_invert(LAYER_NUM);
            }
            return false;
    }
    return true;
}

// Auto pointer layer part

extern bkpd_config_t g_bkpd_config;

// Any trackpad movement turns the pointer layer on; toggled drag-scroll keeps it on.
bool auto_mouse_activation(report_mouse_t mouse_report) {
    return mouse_report.x != 0 || mouse_report.y != 0 || (layer_state_is(LAYER_PTR) && bkpd_mode_get_active_id() != MODE_NORMAL);
}

// By default any non-mouse key turns the auto mouse layer off, which would make arrows and F-keys
// on LAYER_PTR work only once. Report such keys as mouse keys, but cancel out the key tracker
// change made by the caller, so they neither turn the layer off nor extend its timeout.
bool is_mouse_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!IS_MOUSEKEY(keycode)) {
        set_auto_mouse_key_tracker(get_auto_mouse_key_tracker() + (record->event.pressed ? -1 : 1));
    }
    return true;
}

void keyboard_post_init_user(void) {
    // First boot defaults, applied once after an EEPROM reset, later both are configurable in Argos / VIA.
    if (eeconfig_read_user() == 0) {
        g_bkpd_config.auto_mouse_time = AUTO_MOUSE_TIME;
        bkpd_set_auto_mouse_layer_enabled(true); // also saves the config
        rgb_matrix_enable();
        rgb_matrix_mode(RGB_MATRIX_CUSTOM_EMBERS);
        eeconfig_update_user(1);
    }
    // The module stores the timeout but does not restore it on boot.
    if (g_bkpd_config.auto_mouse_time != 0) {
        set_auto_mouse_timeout(g_bkpd_config.auto_mouse_time);
    }
}

// Overrides part

const key_override_t delete_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);

const key_override_t *key_overrides[] = {
    &delete_key_override,
};

// Caps Word part

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        case KC_MINS:
        case KC_SCLN:
        case KC_QUOT:
        case KC_RBRC:
        case KC_LBRC:
        case KC_GRV:
        case KC_DOT:
        case KC_COMM:
            add_weak_mods(MOD_BIT(KC_LSFT)); // Apply shift to next key.
            return true;

        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;

        default:
            return false; // Deactivate Caps Word.
    }
}
