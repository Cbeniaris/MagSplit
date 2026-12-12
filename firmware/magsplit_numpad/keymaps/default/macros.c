// This file is included by keymap.c (it is not compiled on its own, so do not add it to rules.mk)
//
// To add a macro:
// 1. Add a keycode to macroKeycodes below, above FC_END
// 2. Add a case for it in processMacro with the sequence of keycodes to tap
// 3. Use the keycode in any layer of keymap.c

// Delay between each tap in a sequence
#define MACRO_KEY_DELAY_MS 10

// Macro keycodes continue after the last custom keycode in keymap.c
// FC_NEW_LINE must stay first and FC_END must stay last
enum macroKeycodes {
    FC_NEW_LINE = LAYER_CYCLE + 1,
    FC_TOGGLE_CONSTRUCTION,
    FC_ADD_POINT,
    FC_ADD_RECTANGLE,
    FC_CIRCLE_CENTER,
    FC_EXT_GEOMETRY,
    FC_TRIM,
    FC_PARALELL,
    FC_PERPENDICULAR,
    FC_END
};

// Taps every keycode in the sequence, in order
static void sendSequence(const uint16_t *sequence, uint8_t length) {
    for (uint8_t i = 0; i < length; i++) {
        moduleClientTapKey(sequence[i]);
        wait_ms(MACRO_KEY_DELAY_MS);
    }
}

// Usage: SEND_SEQUENCE(KC_G, KC_L) taps g then l. Modified keycodes like LSFT(KC_A) also work
#define SEND_SEQUENCE(...) sendSequence((const uint16_t[]){__VA_ARGS__}, sizeof((const uint16_t[]){__VA_ARGS__}) / sizeof(uint16_t))

// Returns true if the keycode is a macro, so the caller does not forward it to the keyboard
static bool processMacro(uint16_t keycode, bool pressed) {
    if (keycode < FC_NEW_LINE || keycode >= FC_END) {
        return false;
    }
    // macros only run on press, the release is swallowed
    if (!pressed) {
        return true;
    }
    switch (keycode) {
        // FREE CAD
        case FC_TOGGLE_CONSTRUCTION:
            SEND_SEQUENCE(KC_G, KC_N);
            break;
        case FC_ADD_POINT:
            SEND_SEQUENCE(KC_G, KC_Y);
            break;
        case FC_NEW_LINE:
            SEND_SEQUENCE(KC_G, KC_L);
            break;
        case FC_ADD_RECTANGLE:
            SEND_SEQUENCE(KC_G, KC_R);
            break;
        case FC_CIRCLE_CENTER:
            SEND_SEQUENCE(KC_G, KC_C);
            break;
        case FC_EXT_GEOMETRY:
            SEND_SEQUENCE(KC_G, KC_X);
            break;
        case FC_TRIM:
            SEND_SEQUENCE(KC_G, KC_T);
            break;
        case FC_PARALELL:
            SEND_SEQUENCE(KC_P);
            break;
        case FC_PERPENDICULAR:
            SEND_SEQUENCE(KC_N);
            break;
        }

    return true;
}