#include QMK_KEYBOARD_H
#include "quantum.h"

enum layers {
    _BASE,
    _FN,    // tap FN to lock on, tap FN again to go back to base
};

// Soft reset only fires if the key is held for a full second, so a stray
// Esc while FN is locked on won't restart the keyboard.
enum custom_keycodes {
    SOFT_RST = SAFE_RANGE,
};
#define SOFT_RST_HOLD_MS 1000

// Swedish characters (UNICODEMAP). UP(lower, upper) picks the upper one when Shift is held.
enum unicode_names {
    AA_LOWER, AA_UPPER,   // å Å
    AE_LOWER, AE_UPPER,   // ä Ä
    OE_LOWER, OE_UPPER,   // ö Ö
};

const uint32_t PROGMEM unicode_map[] = {
    [AA_LOWER] = 0x00E5, [AA_UPPER] = 0x00C5,
    [AE_LOWER] = 0x00E4, [AE_UPPER] = 0x00C4,
    [OE_LOWER] = 0x00F6, [OE_UPPER] = 0x00D6,
};

#define SE_AA UP(AA_LOWER, AA_UPPER)
#define SE_AE UP(AE_LOWER, AE_UPPER)
#define SE_OE UP(OE_LOWER, OE_UPPER)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        // LEFT HALF
        // GP16 - Function row (4 keys: col 3,4,5,6)
        KC_F2,   KC_F5,   KC_F10,  KC_F11,
        // GP17 - Number row (7 keys: col 0,1,2,3,4,5,6)
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_HOME,
        // GP18 - QWERTY top (7 keys: col 0,1,2,3,4,5,6)
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_END,
        // GP19 - Home row (8 keys: col 0,1,2,3,4,5,6,7)
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_EQL,  KC_LGUI,
        // GP20 - Bottom row (8 keys: col 0,1,2,3,4,5,7,8)
        KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_LALT, KC_RGHT,
        // GP21 - Thumb cluster (4 keys: col 2,3,7,8)
        KC_LBRC, KC_RBRC, KC_ENT,  KC_LEFT,

        // RIGHT HALF
        // GP16 - Function row (4 keys: col 3,4,5,6)
        KC_F12,  SE_AA,   SE_AE,   SE_OE,
        // GP17 - Number row (7 keys: col 0,1,2,3,4,5,6)
        KC_VOLU, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_DEL,
        // GP18 - QWERTY top (7 keys: col 0,1,2,3,4,5,6)
        KC_VOLD, KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
        // GP19 - Home row (8 keys: col 0,1,2,3,4,5,6,7)
        KC_RALT, KC_MINS, KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_BSLS,
        // GP20 - Bottom row (8 keys: col 0,1,2,3,4,5,7,8)  -- Enter here (was Shift)
        TG(_FN), KC_ENT,  KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RCTL,
        // GP21 - Thumb cluster (4 keys: col 2,3,7,8)       -- Shift here (was Enter)
        KC_RSFT, KC_SPC,  KC_QUOT, KC_GRV
    ),

    // FN layer (locked on/off with the FN key).
    [_FN] = LAYOUT(
        // LEFT HALF
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        // FN + hold Esc 1 s = soft reset (restarts the keyboard firmware)
        // number row: 1-5 = F1-F5, Home = F6
        SOFT_RST, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,

        // RIGHT HALF
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        // number row: Vol+ = F7, 6-0 = F8-F12
        KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_TRNS,
        // Y = Ins, U = Home, I = Up, O = End
        KC_TRNS, KC_INS,  KC_HOME, KC_UP,   KC_END,  KC_TRNS, KC_TRNS,
        // H = PgUp, J/K/L = Left/Down/Right
        KC_PSCR, KC_TRNS, KC_PGUP, KC_LEFT, KC_DOWN, KC_RGHT, KC_TRNS, KC_TRNS,
        // N = PgDn
        KC_TRNS, KC_PGUP, KC_PGDN, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_PGDN, KC_TRNS, KC_TRNS, KC_TRNS
    )
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t soft_rst_timer;
    if (keycode == SOFT_RST) {
        if (record->event.pressed) {
            soft_rst_timer = timer_read();
        } else if (timer_elapsed(soft_rst_timer) >= SOFT_RST_HOLD_MS) {
            soft_reset_keyboard();
        }
        return false;
    }
    return true;
}
