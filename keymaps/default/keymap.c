// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include <stdint.h>
#include QMK_KEYBOARD_H

#define GSNIP   LT(0,   KC_G)

#define SCROLL_DIVISOR_H 8.0
#define SCROLL_DIVISOR_V 8.0

enum keycodes{
    CP_PLS = SAFE_RANGE,
    CP_MNS,
    FIN
};

float scroll_accumulated_h = 0;
float scroll_accumulated_v = 0;

int   cpi_upper_limit = 12000;
int   cpi_lower_limit = 100;

uint16_t current_cpi = PMW33XX_CPI;
bool scrolling = false;

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
     [0] = LAYOUT_universal(
     KC_GRV , KC_Q , KC_W , KC_E , KC_R , KC_T , KC_Y , KC_U , KC_I , KC_O , KC_P , KC_BSPC ,
     KC_LCTL , KC_A , KC_S , KC_D , KC_F , LT(0, KC_G), KC_H , KC_J , KC_K , KC_L , KC_SCLN , KC_QUOT ,
     KC_LSFT , KC_Z , KC_X , KC_C , KC_V , KC_B , KC_N , KC_M , LT(3,KC_COMM), LT(2, KC_DOT) , KC_SLSH , KC_RSFT ,
     KC_LALT,KC_LGUI,LCTL_T(KC_ESC) , KC_LGUI, LT(1,KC_TAB), LT(3, KC_SPC), LT(2,KC_ENT), _______ , _______ , KC_PSCR
   ),
    [1] = LAYOUT_universal(
    KC_TILD, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_PIPE,
    _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, _______, KC_MINS, KC_EQL,  KC_LCBR, KC_RCBR, KC_BSLS,
    _______, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______, KC_UNDS,  KC_PLUS, KC_LBRC, KC_RBRC, _______,
      _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
  ),
    [2] = LAYOUT_universal(
    _______, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_DEL,
    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_LEFT, KC_DOWN, KC_UP,  KC_RIGHT, _______, _______,
    KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______, _______, MS_BTN1, _______, MS_BTN2, MS_BTN3,
      _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
  ),
    [3] = LAYOUT_universal(
    _______, G(KC_1), G(KC_2), G(KC_3), G(KC_4), G(KC_5), G(KC_6), G(KC_7), G(KC_8), G(KC_9), G(KC_0),  _______,
    _______, _______, _______, _______, _______, _______, KC_LEFT, KC_DOWN, KC_UP,  KC_RIGHT, _______, _______,
    _______, FIN, KC_T, CP_MNS, CP_PLS, _______, _______, _______, _______, _______, _______, _______,
      QK_BOOT, _______, _______, _______, _______, _______, _______, _______, _______, QK_BOOT
  ),

};
// clang-format on
layer_state_t layer_state_set_user(layer_state_t state) {
    // Auto enable scroll mode when the highest layer is 3
    scrolling = get_highest_layer(state) == 3;

    return state;
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if(scrolling) {
        scroll_accumulated_h += (float)mouse_report.x / SCROLL_DIVISOR_H;
        scroll_accumulated_v += (float)mouse_report.y / SCROLL_DIVISOR_V;

        // Assign integer parts of accumulated scroll values to the mouse report
        mouse_report.h = (int8_t)scroll_accumulated_h;
        mouse_report.v = -(int8_t)scroll_accumulated_v;

        // Update accumulated scroll values by subtracting the integer parts
        scroll_accumulated_h -= (int8_t)scroll_accumulated_h;
        scroll_accumulated_v -= (int8_t)scroll_accumulated_v;
        mouse_report.x = 0;
        mouse_report.y = 0;
    }
    return mouse_report;
}

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
   switch (keycode) {
    case FIN:
        if( record->event.pressed){
            SEND_STRING("That's all folks!");
        }
        return false;
    case CP_PLS:
        // Increase CPI
        if( record->event.pressed) {
            current_cpi += 200;// (current_cpi + 200) % cpi_upper_limit;
            pointing_device_set_cpi(current_cpi);
        }
        return false;
    case CP_MNS:
        // Decrease CPI
        if( record->event.pressed) {
            current_cpi -= 200; //MAX(current_cpi - 200, cpi_lower_limit);
            pointing_device_set_cpi(current_cpi);
        }
        return false;
    case LT(0, KC_G): {
      // intercept hold
      // Snipe Mode - slow down pointer while held
      if (!record->tap.count && record->event.pressed){
          pointing_device_set_cpi(300);
          return false; // don't continue processing key
      }else{ // release
        pointing_device_set_cpi(current_cpi);
        return true; // continue to process
      }
      // default - allow processing of key press/tap
      return true;
    }
  }
  return true;
}
#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if(is_keyboard_master()){
        return OLED_ROTATION_270;
    }
    return rotation;
}

static void render_status(void) {
    oled_write_P(PSTR("Layer\n"), false);

    switch (get_highest_layer(layer_state)) {
        case 0:
            oled_write_P(PSTR("QWRT\n"), false);
            break;
        case 1:
            oled_write_P(PSTR("SYM\n"), false);
            break;
        case 2:
            oled_write_P(PSTR("MOUSE"), false);
            break;
        case 3:
            oled_write_P(PSTR("GUI\n"), false);
            break;
        default:
            // Or use the write_ln shortcut over adding '\n' to the end of your string
            oled_write_ln_P(PSTR("IDK\n"), false);
    }

    oled_write_P(PSTR("\n-----\n"), false);
    char s[50];
    sprintf(s, "CPI:\n%d\n", current_cpi);
    oled_write(s, false);
}

static void render_logo(void) {
    static const char PROGMEM raw_logo[] = {
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,240,126,  7,  3,  2,  2,  6,  6,  2,  2,  6,126,112,192,128,128,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,192,248, 31,  3,  0,  0,  0,  0,  0,128,192,192,224,224,240,112, 56, 28, 15, 15, 15,  7,  7, 15, 14, 14, 12, 28, 28, 56, 56, 56,112, 96,224,192,192,128,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  3,  7,254,254,254,142,  6,  3,  1,  7,  7,  3,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  3, 98,242, 26,  6,  6, 14, 30, 50,250,218,202,194,226,254,254,254,254,254,252,248,240,128,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,255,255,255,255,240,192,128,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,128,128,193,198,252,240,240,252,231,237,206,204,192,225,241,255,255,255,255,255,127, 63, 15,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    };
    oled_write_raw_P(raw_logo, sizeof(raw_logo));
}

bool oled_task_user(void) {
    // Host Keyboard Layer Status
    if (is_keyboard_master()){
        render_status();
    }else{
        //oled_write_P(PSTR("Oh hai!!\n"), false);
        render_logo();
    }
    return false;
}
#endif
