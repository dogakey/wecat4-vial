// Copyright 2026 dogakey
// SPDX-License-Identifier: GPL-2.0-or-later
//
// WECAT4 34-key keymap (3 rows of 10 + 4 thumbs). Keys outside the 34 keep their stock places.
// 위캣4 34키 키맵(3줄 30키 + 엄지 4키). 34키 밖의 키는 원래 자리를 유지한다.
//   0 macOS base / 1 Windows base: same keys, only HANGUL and the L/Enter mods differ.
//     0 맥 기본 / 1 윈도우 기본: 키는 같고 한/영 방식과 L·Enter 수식만 다르다.
//   2 numbers (hold THUMB) / 숫자(THUMB 누름)
//   3 symbols one-shot on macOS, 6 on Windows (tap THUMB) / 기호 원샷(THUMB 톡): 맥 3, 윈도우 6
//   4 edit and navigation (hold WDEL_NAV) / 편집·이동(단어 지우기 키 누름)
//   5 F keys, media, lighting, wireless (THUMB + WDEL_NAV together) / F키·미디어·조명·무선(두 엄지 함께)
// RGB_M_* are rgblight mode keys and may do nothing under RGB Matrix; replace them in Vial if needed.
// RGB_M_* 는 rgblight 모드 키라 RGB Matrix 에서는 동작하지 않을 수 있다. 필요하면 Vial 에서 바꾼다.
// QK_KB_0/1/2/5/7/8/11 = BT1/BT2/BT3/2.4G/BAT/CHRG/RAINBOW (wireless_glue.c), HANGUL/THUMB/WDEL_NAV = thumb.c.

#include QMK_KEYBOARD_H
#include "thumb.h"

// Home-row mods: A Ctrl, S Alt, D Gui, F Shift / J Shift, K Gui, L Alt, Enter Ctrl; Z, / and M are Shift.
// Same-hand rolls stay letters (chordal hold), and a key right after typing stays a letter (flow tap).
// 홈로우 수식: A Ctrl·S Alt·D Gui·F Shift / J Shift·K Gui·L Alt·Enter Ctrl, Z·/·M 은 Shift.
// 같은 손끼리 겹치면 글자(chordal hold), 타자 직후 바로 누르면 글자(flow tap).
// On Windows L is LAlt: a lone RAlt toggles Korean in the Windows Korean IME.
// 윈도우 레이어의 L 은 LAlt. RAlt 단독은 윈도우 한국어 입력기에서 한/영 전환으로 먹는다.
#define A_CTL  MT(MOD_LCTL, KC_A)
#define S_ALT  MT(MOD_LALT, KC_S)
#define D_GUI  MT(MOD_LGUI, KC_D)
#define F_SFT  MT(MOD_LSFT, KC_F)
#define J_SFT  MT(MOD_RSFT, KC_J)
#define K_GUI  MT(MOD_RGUI, KC_K)
#define L_RALT MT(MOD_RALT, KC_L)
#define L_LALT MT(MOD_LALT, KC_L)
#define ENT_CTL MT(MOD_RCTL, KC_ENT)
// Linux kr104 maps right Ctrl to Hanja, so the Windows/Linux layer uses left Ctrl on Enter.
// 리눅스 kr104 자판은 오른쪽 Ctrl 을 한자 키로 잡아서 윈도우·리눅스 레이어 Enter 는 왼쪽 Ctrl.
#define ENT_LCTL MT(MOD_LCTL, KC_ENT)
#define Z_SFT  MT(MOD_LSFT, KC_Z)
#define SLSH_SFT MT(MOD_RSFT, KC_SLSH)
#define M_SFT  MT(MOD_RSFT, KC_M)
// WDEL_NAV (QK_KB_15) is defined in thumb.h. SPC_NAV is kept in thumb.c but unused here.
// WDEL_NAV(QK_KB_15)는 thumb.h 에 있다. SPC_NAV 는 thumb.c 에 남아 있으나 여기서는 쓰지 않는다.

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [LAYER_MAC] = LAYOUT(
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_BSPC,
        KC_CAPS, A_CTL, S_ALT, D_GUI, F_SFT, KC_G, KC_H, J_SFT, K_GUI, L_RALT, ENT_CTL,
        KC_LSFT, SLSH_SFT, Z_SFT, KC_X, KC_C, KC_V, KC_B, KC_N, M_SFT, KC_COMM, KC_DOT, KC_RSFT,
        KC_LCTL, KC_LGUI, KC_LALT, WDEL_NAV, THUMB, KC_SPC, HANGUL, KC_APP, KC_RCTL
    ),
    [LAYER_WIN] = LAYOUT(
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_BSPC,
        KC_CAPS, A_CTL, S_ALT, D_GUI, F_SFT, KC_G, KC_H, J_SFT, K_GUI, L_LALT, ENT_LCTL,
        KC_LSFT, SLSH_SFT, Z_SFT, KC_X, KC_C, KC_V, KC_B, KC_N, M_SFT, KC_COMM, KC_DOT, KC_RSFT,
        KC_LCTL, KC_LGUI, KC_LALT, WDEL_NAV, THUMB, KC_SPC, HANGUL, KC_APP, KC_RCTL
    ),
    [LAYER_NUM] = LAYOUT(
        KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINS,
        KC_ESC, KC_LSFT, KC_LALT, KC_LGUI, KC_LCTL, KC_GRV, KC_MINS, KC_EQL, KC_LBRC, KC_RBRC, KC_BSLS,
        KC_LSFT, KC_SLSH, S(KC_9), S(KC_0), S(KC_MINS), S(KC_EQL), S(KC_SCLN), KC_SCLN, KC_QUOT, KC_COMM, KC_DOT, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [LAYER_SYM] = LAYOUT(
        S(KC_GRV), S(KC_1), S(KC_2), S(KC_3), S(KC_4), S(KC_5), S(KC_6), S(KC_7), S(KC_8), S(KC_9), S(KC_0), S(KC_MINS),
        _______, S(KC_SLSH), S(KC_SCLN), S(KC_QUOT), KC_QUOT, S(KC_GRV), S(KC_MINS), S(KC_EQL), S(KC_LBRC), S(KC_RBRC), S(KC_BSLS),
        _______, S(KC_SLSH), _______, _______, _______, _______, _______, S(KC_SCLN), S(KC_QUOT), S(KC_COMM), S(KC_DOT), _______,
        _______, _______, _______, _______, _______, _______, KC_LSFT /* cancel one-shot / 원샷 취소 */, _______, _______
    ),
    [LAYER_NAV] = LAYOUT(
        _______, KC_ESC, KC_NO, KC_UP, KC_NO, KC_NO, KC_HOME, KC_PGUP, KC_NO, KC_NO, KC_NO, _______,
        _______, KC_TAB, KC_LEFT, KC_DOWN, KC_RGHT, KC_NO, KC_END, KC_PGDN, KC_NO, KC_NO, KC_NO,
        _______, KC_NO, S(KC_TAB), KC_NO, KC_NO, KC_NO, KC_NO, KC_BSPC, KC_DEL, KC_LEFT, KC_RGHT, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [LAYER_FN] = LAYOUT(
        KC_NO, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_NO,
        QK_KB_7 /* BAT */, QK_KB_0 /* BT1 */, QK_KB_1 /* BT2 */, QK_KB_2 /* BT3 */, QK_KB_5 /* 2.4G */, KC_F11, KC_F12, KC_MPLY, KC_VOLD, KC_VOLU, KC_CAPS,
        KC_NO, UG_NEXT, QK_BOOT, UG_TOGG, UG_VALD, UG_VALU, PDF(LAYER_MAC), PDF(LAYER_WIN), KC_MUTE, KC_MPRV, KC_MNXT, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, _______, _______, KC_NO, KC_NO, KC_NO
    ),
    [LAYER_SYM_WIN] = LAYOUT(
        _______, S(KC_1), S(KC_2), S(KC_3), S(KC_4), S(KC_5), S(KC_6), S(KC_7), S(KC_8), S(KC_9), S(KC_0), _______,
        _______, _______, _______, _______, _______, S(KC_GRV), S(KC_MINS), S(KC_EQL), S(KC_LBRC), S(KC_RBRC), S(KC_BSLS),
        _______, S(KC_SLSH), C(KC_Z), C(KC_X), C(KC_C), C(KC_V), C(KC_Y), S(KC_SCLN), S(KC_QUOT), S(KC_COMM), S(KC_DOT), _______,
        _______, _______, _______, KC_LSFT, _______, _______, _______, _______, _______ /* cancel one-shot / 원샷 취소 */
    ),
    [7] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______
    )
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, LAYER_NUM, LAYER_NAV, LAYER_FN);
}
