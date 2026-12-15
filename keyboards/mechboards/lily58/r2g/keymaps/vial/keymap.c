// Copyright 2025 Dasky (@daskygit)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#include "dynamic_keymap.h"
#include "send_string.h"
#include "via.h"

// RWL58 factory layout from RWL58-Pre-v2.0.vil. The last two keys on each
// layer are the encoder buttons. Preserve disabled vs transparent positions.
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Base
    [0] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSPC,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_MINS,
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_LBRC,    KC_RBRC, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                                   KC_LALT, KC_LGUI, MO(1),   KC_SPC,     KC_SPC,  MO(2),   KC_ENT,  KC_DEL,
                                   KC_MUTE,                                                          KC_MPLY
    ),

    // Navigation (left thumb)
    [1] = LAYOUT(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_BSPC,
        XXXXXXX, KC_INS,  KC_HOME, KC_PGUP, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, KC_UP,   XXXXXXX, XXXXXXX, KC_EQL,
        KC_LSFT, KC_DEL,  KC_END,  KC_PGDN, XXXXXXX, XXXXXXX,                      XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, XXXXXXX, KC_NUHS,
        KC_LCTL, KC_GRV,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                   KC_LALT, KC_ENT,  XXXXXXX, KC_SPC,     KC_SPC,  MO(3),   KC_ENT,  KC_DEL,
                                   _______,                                                          _______
    ),

    // Function keys and symbols (right thumb)
    [2] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                        KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, KC_UP,   XXXXXXX, XXXXXXX, KC_EQL,
        KC_LSFT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, XXXXXXX, KC_NUHS,
        KC_LCTL, KC_NUBS, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,    KC_LCTL, MC_0,    KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_RSFT,
                                   KC_LALT, _______, MO(3),   KC_SPC,     KC_SPC,  _______, KC_ENT,  _______,
                                   _______,                                                          _______
    ),

    // Caps Lock (both thumbs)
    [3] = LAYOUT(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_CAPS, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                   _______,                                                          _______
    ),
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT) },
    [1] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [2] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [3] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
};
#endif
// clang-format on

// VIA checks the build ID after this hook. Remember a pending reset here,
// then let the normal startup code initialise the keymap and erase macros.
static bool defaults_pending;

void via_init_kb(void) {
    defaults_pending = !via_eeprom_is_valid() || !eeconfig_is_enabled();
}

void keyboard_post_init_user(void) {
    if (!defaults_pending) {
        return;
    }
    defaults_pending = false;

    // N on layer 2 uses editable Vial macro 0. Copy its exact down/up order,
    // including the terminating zero, only after Vial has reset its buffer.
    uint8_t cut_macro[] = SS_DOWN(X_LCTL) SS_DOWN(X_X) SS_UP(X_LCTL) SS_UP(X_X);
    if (sizeof(cut_macro) <= dynamic_keymap_macro_get_buffer_size()) {
        dynamic_keymap_macro_set_buffer(0, sizeof(cut_macro), cut_macro);
    }

    // RGB lives outside the Vial keymap. Apply the profile on a fresh build
    // on each controller, leaving saved edits alone on ordinary reconnects.
    eeconfig_update_rgb_matrix_default();
}

#ifdef RGB_MATRIX_ENABLE
// Run on the existing display tick. QMK synchronises the USB half's HSV.
static void update_idle_rgb(void) {
    static bool    dimmed;
    static uint8_t normal_value;
    static uint8_t dim_value;

    if (!is_keyboard_master() || !rgb_matrix_is_enabled() || rgb_matrix_get_suspend_state()) {
        return;
    }

    const uint32_t idle_ms = last_input_activity_elapsed();
    const uint8_t  value   = rgb_matrix_get_val();
    if (dimmed) {
        if (value != dim_value) {
            // A brightness adjustment in Vial takes precedence over our saved level.
            dimmed = false;
        } else if (idle_ms < RWL58_RGB_DIM_MS) {
            rgb_matrix_sethsv_noeeprom(rgb_matrix_get_hue(), rgb_matrix_get_sat(), normal_value);
            dimmed = false;
        }
        return;
    }

    if (idle_ms >= RWL58_RGB_DIM_MS && idle_ms < RGB_MATRIX_TIMEOUT && value > 1) {
        normal_value = value;
        dim_value    = (value + 3u) / 4u;
        rgb_matrix_sethsv_noeeprom(rgb_matrix_get_hue(), rgb_matrix_get_sat(), dim_value);
        dimmed = true;
    }
}

// Returning true keeps the existing LCD task running on both halves.
bool display_task_user(void) {
    update_idle_rgb();
    return true;
}
#endif
