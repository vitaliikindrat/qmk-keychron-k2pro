// Keychron K2 Pro (ANSI) — Linux + Mac base layers, and the NAV layer from the
// Keyball44 / Cornix ZMK maps.
// SPDX-License-Identifier: GPL-2.0-or-later
//
// The slide switch on the side picks the base layer, as on stock firmware:
//   Win/Android → LINUX,  Mac/iOS → MAC.
// Caps Lock: tap = Esc, hold = NAV. NAV is the same on both; on the Mac, MACNAV sits on
// top of it and re-emits the few chords that differ there.
// The Fn layers are Keychron's own (F-row, Bluetooth hosts, backlight, battery).

#include QMK_KEYBOARD_H

// Layers 0 and 2 are fixed: the board sets the default layer to one of them from the switch.
enum layers { MAC, MAC_FN, LINUX, LINUX_FN, NAV, MACNAV };

enum custom_keycodes {
    HX_ZZ = SAFE_RANGE, // helix "zz": centre the view on the cursor
};

#define NAV_ESC LT(NAV, KC_ESC)

// The two backlight variants of the board have different light keys
#ifdef RGB_MATRIX_ENABLE
#    define L_TOG RGB_TOG
#    define L_MOD RGB_MOD
#    define L_RMOD RGB_RMOD
#    define L_VAI RGB_VAI
#    define L_VAD RGB_VAD
#    define L_HUI RGB_HUI
#    define L_HUD RGB_HUD
#    define L_SAI RGB_SAI
#    define L_SAD RGB_SAD
#    define L_SPI RGB_SPI
#    define L_SPD RGB_SPD
#else
#    define L_TOG BL_TOGG
#    define L_MOD BL_STEP
#    define L_RMOD _______
#    define L_VAI BL_UP
#    define L_VAD BL_DOWN
#    define L_HUI _______
#    define L_HUD _______
#    define L_SAI _______
#    define L_SAD _______
#    define L_SPI _______
#    define L_SPD _______
#endif

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[MAC] = LAYOUT_ansi_84(
     KC_ESC,   KC_BRID,  KC_BRIU,  KC_MCTL,  KC_LPAD,  L_VAD,    L_VAI,    KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_SNAP,  KC_DEL,   L_MOD,
     KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,            KC_PGUP,
     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,            KC_PGDN,
     NAV_ESC,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,             KC_HOME,
     KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,  KC_UP,    KC_END,
     KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD,MO(MAC_FN),KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT),

[MAC_FN] = LAYOUT_ansi_84(
     _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   _______,  _______,  L_TOG,
     _______,  BT_HST1,  BT_HST2,  BT_HST3,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     L_TOG,    L_MOD,    L_VAI,    L_HUI,    L_SAI,    L_SPI,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     KC_CAPS,  L_RMOD,   L_VAD,    L_HUD,    L_SAD,    L_SPD,    _______,  _______,  _______,  _______,  _______,  _______,            _______,            _______,
     _______,            _______,  _______,  _______,  _______,  BAT_LVL,  NK_TOGG,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
     _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),

[LINUX] = LAYOUT_ansi_84(
     KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_PSCR,  KC_DEL,   L_MOD,
     KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,            KC_PGUP,
     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,            KC_PGDN,
     NAV_ESC,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,             KC_HOME,
     KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,  KC_UP,    KC_END,
     KC_LCTL,  KC_LGUI,  KC_LALT,                                KC_SPC,                                 KC_RALT,MO(LINUX_FN),KC_RCTL, KC_LEFT,  KC_DOWN,  KC_RGHT),

[LINUX_FN] = LAYOUT_ansi_84(
     _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  L_VAD,    L_VAI,    KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  _______,  L_TOG,
     _______,  BT_HST1,  BT_HST2,  BT_HST3,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     L_TOG,    L_MOD,    L_VAI,    L_HUI,    L_SAI,    L_SPI,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     KC_CAPS,  L_RMOD,   L_VAD,    L_HUD,    L_SAD,    L_SPD,    _______,  _______,  _______,  _______,  _______,  _______,            _______,            _______,
     _______,            _______,  _______,  _______,  _______,  BAT_LVL,  NK_TOGG,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
     _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),

/* NAV — hold Caps Lock. Helix + navigation, same keys as on the Keyball44 / Cornix.
     `    ws1  ws2  ws3  ws4  ws5   .    .    .    .    .    .    .   del
     .    .    .    .    .    .    S-Y  C-u  A-i  A-o  A-p  A-n   .    .
    (NAV) S-A  A-s  C-d   .   S-G   ←    ↓    ↑    →   A-;   .        .
     .         zz   S-X  tgC  tgV   .   Home PgDn PgUp End   .        .
   ws = Super+n. A-s = split selection into cursors, C-d / C-u = half page down / up,
   tgC / tgV = terminal copy / paste (Ctrl+Shift+C / V). "." = the key's usual self. */
[NAV] = LAYOUT_ansi_84(
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
     KC_GRV,   G(KC_1),  G(KC_2),  G(KC_3),  G(KC_4),  G(KC_5),  _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_DEL,             _______,
     _______,  _______,  _______,  _______,  _______,  _______,  S(KC_Y),  C(KC_U),  A(KC_I),  A(KC_O),  A(KC_P),  A(KC_N),  _______,  _______,            _______,
     _______,  S(KC_A),  A(KC_S),  C(KC_D),  _______,  S(KC_G),  KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT,  A(KC_SCLN),_______,           _______,            _______,
     _______,            HX_ZZ,    S(KC_X),  C(S(KC_C)),C(S(KC_V)),_______,KC_HOME,  KC_PGDN,  KC_PGUP,  KC_END,   _______,            _______,  _______,  _______,
     _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),

/* MACNAV — on automatically while NAV is held and the switch is on Mac.
   1-5 = Ctrl+n (macOS "switch to desktop n"), copy / paste = Cmd+C / V. */
[MACNAV] = LAYOUT_ansi_84(
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
     _______,  C(KC_1),  C(KC_2),  C(KC_3),  C(KC_4),  C(KC_5),  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
     _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,            _______,
     _______,            _______,  _______,  G(KC_C),  G(KC_V),  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
     _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______),
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    bool mac_nav = layer_state_cmp(state, NAV) && get_highest_layer(default_layer_state) == MAC;
    return mac_nav ? state | ((layer_state_t)1 << MACNAV) : state & ~((layer_state_t)1 << MACNAV);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == HX_ZZ) {
        if (record->event.pressed) {
            tap_code(KC_Z);
            tap_code(KC_Z);
        }
        return false;
    }
    return true;
}
