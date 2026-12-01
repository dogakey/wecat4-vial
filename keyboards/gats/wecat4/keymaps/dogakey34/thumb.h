// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include QMK_KEYBOARD_H

// Custom keycodes in vial.json order (QK_KB_n). 0~11 are handled in wireless_glue.c.
// vial.json customKeycodes 순서(QK_KB_n). 0~11 은 wireless_glue.c 가 처리한다.
#define HANGUL QK_KB_12   // tap: switch language, hold and type: other language / 톡 전환, 누른 채 치면 그동안 다른 언어
#define THUMB QK_KB_13    // tap: symbol one-shot, hold: numbers / 톡 기호 원샷, 누름 숫자
#define SPC_NAV QK_KB_14  // tap: Space, hold: edit layer (unused in the default keymap) / 톡 Space, 누름 편집(기본 키맵에서 안 씀)
#define WDEL_NAV QK_KB_15 // tap: delete word, hold 220 ms: edit layer / 톡 단어 지우기, 220ms 누름 편집

#define LAYER_MAC 0
#define LAYER_WIN 1
#define LAYER_NUM 2
#define LAYER_SYM 3
#define LAYER_NAV 4
#define LAYER_FN 5
#define LAYER_SYM_WIN 6

// HANGUL is held and another key was pressed (typing in the other language)
// 한/영을 누른 채 다른 키를 치는 중
bool hangul_held(void);

// highlight.c
void highlight_record(uint16_t keycode, keyrecord_t *record);
void highlight_flash(void);
