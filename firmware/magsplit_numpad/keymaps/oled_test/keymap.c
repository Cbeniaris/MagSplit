// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

// OLED-only test keymap: no module link, no UART traffic, no macros, no encoder or button handling
// Retries the display init once per second while the display is off
#include QMK_KEYBOARD_H

// Delay between each OLED diagnostic print
#define OLED_DIAG_INTERVAL_MS 1000

// Single layer with every key disabled so nothing is typed into the host
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX
    )
};

#ifdef OLED_ENABLE
// Counts how many times oled_task_user has run, for the diagnostic print
static uint32_t oledTaskCalls = 0;
#endif

void keyboard_post_init_user(void) {
    // Turn on debug output so the diagnostic print reaches qmk console
    debug_enable = true;
}

void housekeeping_task_user(void) {
    static uint32_t lastDiagTime = 0;
    // print the OLED state once per interval, over USB only; the retry below is the only extra I2C traffic
    if (timer_elapsed32(lastDiagTime) >= OLED_DIAG_INTERVAL_MS) {
        lastDiagTime = timer_read32();
#ifdef OLED_ENABLE
        uprintf("OLED_ENABLE defined, oledTaskCalls=%lu, oledOn=%d\n", oledTaskCalls, is_oled_on());
        // retry the display init while it is off, and print its result and the logic levels the MCU sees on SCL (D0) and SDA (D1)
        if (!is_oled_on()) {
            bool initResult = oled_init(OLED_ROTATION_0);
            uprintf("oled_init retry=%d, D0=%d, D1=%d\n", initResult, readPin(D0), readPin(D1));
        }
#else
        uprintf("OLED_ENABLE NOT defined\n");
#endif
    }
}

#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_0;
}

bool oled_task_user(void) {
    oledTaskCalls++;
    oled_write_ln_P(PSTR("OLED test"), false);
    oled_write_ln_P(PSTR("Hello world"), false);
    return false;
}

#endif