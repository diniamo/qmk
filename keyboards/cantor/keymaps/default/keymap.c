#include QMK_KEYBOARD_H
#include "keymap_hungarian.h"

#define REPEAT_TIMEOUT 1000

#define BASE 0
#define NAV  1
#define ACC  2
#define NUM  3
#define SYM  4
#define FN   5

// I use caps:swapescape for regular keyboards
#define KC_ESC KC_CAPS

enum custom_keycodes {
    SFT_REP = SAFE_RANGE,
    NW_KEY,
    NW_SPC
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_split_3x6_3(
        KC_TAB,   HU_B, HU_L, HU_D,    HU_C,   HU_V,     HU_QUOT,  HU_Y,    HU_O,    HU_U,    HU_J,    KC_BSPC,
        KC_ESC,   HU_N, HU_R, HU_T,    HU_S,   HU_G,     HU_P,     HU_H,    HU_A,    HU_E,    HU_I,    KC_ENT,
        OSL(ACC), HU_Q, HU_X, HU_M,    HU_W,   HU_Z,     HU_K,     HU_F,    HU_DOT,  HU_MINS, HU_COMM, KC_DEL,
                              OSL(FN), KC_SPC, MO(NAV),  OSL(SYM), SFT_REP, NW_KEY
    ),
    [NAV] = LAYOUT_split_3x6_3(
        KC_TRNS, G(HU_Q), G(KC_TAB), KC_MPRV, KC_MNXT, KC_MPLY,  KC_NO,   KC_HOME, KC_PGDN, KC_PGUP, KC_END,  KC_TRNS,
        KC_TRNS, OS_LGUI, OS_LALT,   OS_LCTL, OS_RSFT, KC_PSCR,  KC_NO,   KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_TRNS,
        KC_TRNS, KC_BRID, KC_BRIU,   KC_VOLD, KC_VOLU, KC_MUTE,  KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_TRNS,
                                     KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [ACC] = LAYOUT_split_3x6_3(
        KC_TRNS, KC_NO, KC_NO, KC_NO,   KC_NO,   KC_NO,    KC_NO,   HU_UACU, HU_ODIA, HU_UDIA, KC_NO,   KC_TRNS,
        KC_TRNS, KC_NO, KC_NO, KC_NO,   KC_NO,   KC_NO,    KC_NO,   HU_OACU, HU_AACU, HU_EACU, HU_IACU, KC_TRNS,
        KC_TRNS, KC_NO, KC_NO, KC_NO,   KC_NO,   KC_NO,    KC_NO,   KC_NO,   HU_ODAC, HU_UDAC, KC_NO,   KC_TRNS,
                               KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [NUM] = LAYOUT_split_3x6_3(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, HU_5,   HU_6,   HU_7,    HU_8,    KC_TRNS,
        KC_TRNS, OS_LGUI, OS_LALT, OS_LCTL, HU_0,    KC_TRNS, KC_TRNS, HU_1,   HU_2,   HU_3,    HU_4,    KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, HU_9,   HU_DOT, HU_MINS, HU_COMM, KC_TRNS,
                                   KC_TRNS, KC_TRNS, NW_SPC,  KC_TRNS, QK_REP, KC_TRNS
    ),
    [SYM] = LAYOUT_split_3x6_3(
        KC_TRNS, HU_GRV,  HU_LABK, HU_RABK, HU_LCBR, HU_PIPE,  HU_HASH, HU_RCBR, HU_AMPR, HU_ASTR, HU_BSLS, KC_TRNS,
        KC_TRNS, HU_DQUO, HU_LPRN, HU_RPRN, HU_SCLN, HU_PLUS,  HU_PERC, HU_EQL,  HU_COLN, HU_UNDS, HU_SLSH, KC_TRNS,
        KC_TRNS, KC_NO,   HU_QUES, HU_EXLM, HU_LBRC, HU_TILD,  HU_AT,   HU_RBRC, HU_DLR,  HU_CIRC, KC_NO,   KC_TRNS,
                                   KC_TRNS, KC_TRNS, QK_REP,   KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [FN] = LAYOUT_split_3x6_3(
        KC_TRNS, QK_BOOT, KC_NO,   KC_NO,   KC_NO,   KC_NO,    KC_NO,   KC_F5,   KC_F6,  KC_F7,  KC_F8,  KC_TRNS,
        KC_TRNS, OS_LGUI, OS_LALT, OS_LCTL, OS_RSFT, KC_NO,    KC_NO,   KC_F1,   KC_F2,  KC_F3,  KC_F4,  KC_TRNS,
        KC_TRNS, KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,    KC_NO,   KC_F9,   KC_F10, KC_F11, KC_F12, KC_TRNS,
                                   KC_TRNS, KC_TRNS, KC_TRNS,  KC_TRNS, KC_TRNS, KC_TRNS
    ),
};

static bool shift_down = false;
static bool shift_used = false;
static bool repeatable = false;
static bool repeat_down = false;
static bool repeated = false;
static uint32_t last_repeatable_time = 0;

static bool num_word_held = false;
static bool num_word_used = false;
static bool num_word_stick = false;
static bool num_word_done = false;

static bool is_repeatable(uint16_t keycode) {
    switch (keycode) {
    case KC_A ... KC_Z:
    case HU_AACU:
    case HU_EACU:
    case HU_IACU:
    case HU_OACU:
    case HU_ODIA:
    case HU_ODAC:
    case HU_UACU:
    case HU_UDIA:
    case HU_UDAC:

    case HU_AMPR:
    case HU_PIPE:
    case HU_EQL:
    case HU_COLN:
    case HU_PLUS:
    case HU_MINS:
    case HU_SLSH:
    case HU_LABK:
    case HU_RABK:
    case HU_DOT:
        return true;
    default:
        return false;
    }
}

static bool is_num_word_key(uint16_t keycode) {
    switch (keycode) {
    case KC_1 ... KC_9:
    case HU_0:

    case HU_DOT:
    case HU_COMM:
    case HU_MINS:
    case HU_PLUS:
    case HU_ASTR:
    case HU_SLSH:

    case NW_SPC:
    case KC_BSPC:
    case KC_DEL:

    case OS_LGUI:
    case OS_LALT:
    case OS_LCTL:

    case QK_REP:
        return true;

    default:
        return false;
    }
}

static inline uint8_t get_all_mods(void) {
    return get_mods() | get_oneshot_mods();
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return keycode != SFT_REP && keycode != NW_KEY;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (get_repeat_key_count() > 0) {
        switch (keycode) {
        case HU_U:
            if (record->event.pressed) {
                register_code(HU_E);
            } else {
                unregister_code(HU_E);
            }

            return false;
        default:
            return true;
        }
    }

    switch (keycode) {
    case SFT_REP:
        if (record->event.pressed) {
            bool repeat = repeatable && timer_elapsed32(last_repeatable_time) < REPEAT_TIMEOUT;
            if (repeat) {
                if (repeated) {
                    tap_code(KC_BSPC);
                    register_mods(MOD_BIT_LSHIFT);
                    shift_down = true;
                    shift_used = false;
                    repeatable = false;
                } else {
                    repeat_key_invoke(&record->event);
                    repeat_down = true;
                    repeated = true;
                    last_repeatable_time = timer_read32();
                }
            } else {
                if (get_oneshot_mods() & MOD_MASK_SHIFT) {
                    del_oneshot_mods(MOD_MASK_SHIFT);
                    caps_word_on();
                } else {
                    register_mods(MOD_BIT_LSHIFT);
                    shift_down = true;
                    shift_used = false;
                }
            }
        } else {
            if (shift_down) {
                unregister_mods(MOD_BIT_LSHIFT);
                if (!shift_used) {
                    add_oneshot_mods(MOD_BIT_LSHIFT);
                }
                shift_down = false;
            } else if (repeat_down) {
                repeat_key_invoke(&record->event);
                repeat_down = false;
            }
        }

        return false;
    case NW_KEY:
        if (record->event.pressed) {
            if (num_word_stick) {
                layer_off(NUM);
                num_word_stick = false;
            } else {
                layer_on(NUM);
                num_word_held = true;
                num_word_used = false;
            }
        } else if (num_word_held) {
            if (num_word_used) {
                layer_off(NUM);
            } else {
                num_word_stick = true;
            }

            num_word_held = false;
        }

        return false;
    case NW_SPC:
        if (record->event.pressed) {
            register_code(KC_SPC);
            num_word_used = true;
        } else {
            unregister_code(KC_SPC);
        }

        return false;
    default:
        if (record->event.pressed) {
            shift_used = true;
            if ((get_all_mods() & ~MOD_MASK_SHIFT) == 0 && is_repeatable(keycode)) {
                repeatable = true;
                repeated = false;
                last_repeatable_time = timer_read32();
            } else {
                repeatable = false;
            }

            num_word_used = true;
            if (
                num_word_stick &&
                !IS_QK_ONE_SHOT_MOD(keycode) &&
                (!is_num_word_key(keycode) || get_all_mods() != 0)
            ) {
                num_word_done = true;
            }
        }

        return true;
    }
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (num_word_done) {
        layer_off(NUM);
        num_word_stick = false;
        num_word_done = false;
    }
}

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
    case KC_A ... KC_Z:
    case HU_AACU:
    case HU_EACU:
    case HU_IACU:
    case HU_OACU:
    case HU_ODIA:
    case HU_ODAC:
    case HU_UACU:
    case HU_UDIA:
    case HU_UDAC:
        add_weak_mods(MOD_BIT_LSHIFT);

    case KC_1 ... KC_9:
    case HU_0:
    case HU_UNDS:
    case KC_BSPC:
    case KC_DEL:
        return true;

    default:
        return false;
    }
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return !IS_QK_ONE_SHOT_MOD(keycode);
}
