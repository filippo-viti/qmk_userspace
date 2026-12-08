/* Copyright 2021 @ Keychron (https://www.keychron.com)
 * Copyright 2024-2026 @ filippo-viti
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

// clang-format off

/*
 * Requires GNOME / XKB Compose Key set to Menu (`compose:menu` -> KC_APP).
 * Keeps the OS layout as pure English (US) with zero dead keys.
 */
#define COMPOSE_KEY KC_APP

#define KC_TASK LGUI(KC_TAB)
#define KC_FLXP LGUI(KC_E)

enum layers {
    MAC_BASE,
    MAC_FN,
    WIN_BASE,
    WIN_FN
};

enum custom_keycodes {
    CK_AGR = SAFE_RANGE, // à / À
    CK_EGR,              // è / È
    CK_EAC,              // é / É
    CK_IGR,              // ì / Ì
    CK_OGR,              // ò / Ò
    CK_UGR               // ù / Ù
};

/*
 * Both DIP-switch positions (MAC_BASE / WIN_BASE) share the same Linux layout
 * for now, keeping the 4-layer structure intact for VIA and future Windows use.
 */
#define LINUX_BASE_LAYER(fn_layer) LAYOUT_ansi_82( \
    KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,       KC_F12,   KC_DEL,             KC_MUTE, \
    KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,      KC_EQL,   KC_BSPC,            KC_PGUP, \
    KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,      KC_RBRC,  KC_BSLS,            KC_PGDN, \
    KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,                KC_ENT,             KC_HOME, \
    KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,                KC_RSFT,  KC_UP,             \
    KC_LCTL,  KC_LGUI,  KC_LALT,                                KC_SPC,                                 KC_RALT,  MO(fn_layer), KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT)

#define LINUX_FN_LAYER LAYOUT_ansi_82( \
    _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FLXP,  RM_VALD,  RM_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,      KC_VOLU,  _______,            _______, \
    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,      _______,  _______,            _______, \
    RM_TOGG,  RM_NEXT,  RM_VALU,  CK_EGR,   RM_SATU,  RM_SPDU,  _______,  CK_UGR,   CK_IGR,   CK_OGR,   _______,  CK_EAC,       _______,  _______,            _______, \
    _______,  CK_AGR,   RM_VALD,  RM_HUED,  RM_SATD,  RM_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,                _______,            KC_END,  \
    _______,            RM_PREV,  _______,  _______,  _______,  _______,  NK_TOGG,  _______,  _______,  _______,  _______,                _______,  _______,           \
    _______,  _______,  _______,                                _______,                                _______,  _______,      _______,  _______,  _______,  _______)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = LINUX_BASE_LAYER(MAC_FN),
    [MAC_FN]   = LINUX_FN_LAYER,
    [WIN_BASE] = LINUX_BASE_LAYER(WIN_FN),
    [WIN_FN]   = LINUX_FN_LAYER,
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [MAC_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [MAC_FN]   = { ENCODER_CCW_CW(RM_VALD, RM_VALU) },
    [WIN_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [WIN_FN]   = { ENCODER_CCW_CW(RM_VALD, RM_VALU) },
};
#endif // ENCODER_MAP_ENABLE

// clang-format on

static void send_compose_accent(uint16_t accent_kc, uint16_t letter_kc) {
    uint8_t mods     = get_mods();
    uint8_t osm      = get_oneshot_mods();
    bool    shifted  = ((mods | osm) & MOD_MASK_SHIFT) != 0;

    /* Temporarily clear modifiers so KC_GRV/KC_QUOT are never shifted into ~ or " */
    clear_mods();
    clear_oneshot_mods();
    send_keyboard_report();

    tap_code(COMPOSE_KEY);
    tap_code(accent_kc);

    /*
     * Only apply Shift when the user held Shift; host Caps Lock naturally
     * handles uppercase/inversion on letter_kc without XORing here.
     */
    if (shifted) {
        tap_code16(S(letter_kc));
    } else {
        tap_code(letter_kc);
    }

    set_mods(mods);
    send_keyboard_report();
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }

    switch (keycode) {
        case CK_AGR:
            send_compose_accent(KC_GRV, KC_A);
            return false;
        case CK_EGR:
            send_compose_accent(KC_GRV, KC_E);
            return false;
        case CK_EAC:
            send_compose_accent(KC_QUOT, KC_E);
            return false;
        case CK_IGR:
            send_compose_accent(KC_GRV, KC_I);
            return false;
        case CK_OGR:
            send_compose_accent(KC_GRV, KC_O);
            return false;
        case CK_UGR:
            send_compose_accent(KC_GRV, KC_U);
            return false;
        default:
            return true;
    }
}

#if defined(RGB_MATRIX_ENABLE) && defined(CAPS_LOCK_LED_INDEX)
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (host_keyboard_led_state().caps_lock) {
        RGB_MATRIX_INDICATOR_SET_COLOR(CAPS_LOCK_LED_INDEX, 255, 0, 0);
    } else if (!rgb_matrix_get_flags()) {
        RGB_MATRIX_INDICATOR_SET_COLOR(CAPS_LOCK_LED_INDEX, 0, 0, 0);
    }
    /* Return false to prevent v1.c from overwriting the red indicator with white */
    return false;
}
#endif
