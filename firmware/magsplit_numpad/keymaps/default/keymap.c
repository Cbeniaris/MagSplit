// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "module_client.h"

// Define encoder button pin
#define ENCODER_BUTTON_PIN B3

// Define layer names
enum layers {
    _MEDIA,
    _CAD,
    _NUM,
};

// Define custom keycodes if needed
enum custom_keycodes {
    LAYER_CYCLE = SAFE_RANGE
};

// Macro keycodes and sequences
#include "macros.c"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_MEDIA] = LAYOUT(
        KC_MUTE, KC_MPRV, KC_MNXT,
        KC_MPLY, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX,
        KC_COPY, KC_PASTE, KC_CUT
    ),

    [_NUM] = LAYOUT(
        KC_7,   KC_8,   KC_9,
        KC_4,   KC_5,  KC_6,
        KC_1,   KC_2,   KC_3,
        KC_0, KC_DOT, KC_PENT
    ),

    [_CAD] = LAYOUT(
        FC_TOGGLE_CONSTRUCTION, FC_EXT_GEOMETRY, FC_TRIM,
        FC_ADD_POINT, FC_NEW_LINE, FC_ADD_RECTANGLE,
        FC_CIRCLE_CENTER, XXXXXXX, XXXXXXX,
        KC_0, FC_PARALELL, FC_PERPENDICULAR
    )
};

// Track current layer
static uint8_t current_layer = 0;

// Keys are sent to the keyboard over the module link instead of out over USB
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (processMacro(keycode, record->event.pressed)) {
        return false;
    }
    moduleClientSendKey(keycode, record->event.pressed);
    return false;
}

// Rotary encoder - Volume control on base layer, customizable on other layers
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) {
        switch (get_highest_layer(layer_state)) {
            case _NUM:
                if (clockwise) {
                    moduleClientTapKey(KC_VOLU);
                } else {
                    moduleClientTapKey(KC_VOLD);
                }
                break;
            case _MEDIA:
                // Volume control
                if (clockwise) {
                    moduleClientTapKey(KC_VOLU);
                } else {
                    moduleClientTapKey(KC_VOLD);
                }
                break;
            case _CAD:
                // Zoom
                if (clockwise) {
                    moduleClientTapKey(MS_WHLD);
                } else {
                    moduleClientTapKey(MS_WHLU);
                }
                break;
        }
    }
    return false;
}

// Handle encoder button press to cycle layers
void encoder_button_handler(void) {
    current_layer = (current_layer + 1) % 3;
    layer_clear();
    layer_on(current_layer);
}

// Matrix scan to check encoder button
// Note: You'll need to wire the encoder button to a specific pin
// Update this pin definition to match your wiring

void matrix_scan_user(void) {
    static bool button_was_pressed = false;
    bool button_pressed = !readPin(ENCODER_BUTTON_PIN);
    
    if (button_pressed && !button_was_pressed) {
        encoder_button_handler();
    }
    button_was_pressed = button_pressed;
}

void keyboard_post_init_user(void) {
    // Set encoder button pin as input with pullup
    setPinInputHigh(ENCODER_BUTTON_PIN);
    moduleClientInit();
}

void housekeeping_task_user(void) {
    moduleClientTask();
}

#ifdef OLED_ENABLE

// Helper function to get layer name
const char* get_layer_name(uint8_t layer) {
    switch (layer) {
        case _MEDIA:
            return "Media";
        case _CAD:
            return "CAD";
        case _NUM:
            return "Numpad";
        default:
            return "Media";
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_0;  // Change to 180 if you want to flip the display
}

bool oled_task_user(void) {
    // Display layer information
    oled_write_P(PSTR("Layer: "), false);
    oled_write_ln(get_layer_name(get_highest_layer(layer_state)), false);
    
    oled_write_ln_P(PSTR(""), false);
    oled_write_ln_P(PSTR("Press encoder"), false);
    oled_write_ln_P(PSTR("to switch"), false);
    
    return false;
}

#endif