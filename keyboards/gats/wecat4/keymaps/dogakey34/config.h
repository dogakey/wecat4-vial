// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Vial keyboard UID / Vial 키보드 UID
#define VIAL_KEYBOARD_UID {0xFD, 0x30, 0x32, 0xA4, 0xDC, 0x75, 0x92, 0x80}

// Unlock combo / 잠금 해제: Tab(0,0) + Backspace(0,11)
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 11 }

// 8 layers like the stock firmware / 원래 펌웨어와 같은 8레이어
#define DYNAMIC_KEYMAP_LAYER_COUNT 8

// Tap-hold for home-row mods. vial-qmk uses one global value from Vial QMK Settings.
// Thumb keys are timed separately in thumb.c (220 ms).
// 홈로우 수식 탭/홀드. vial-qmk 는 Vial QMK Settings 전역값 하나를 쓴다. 엄지 키는 thumb.c 에서 따로 220ms.
#define TAPPING_TERM 220
// Symbol one-shot effectively waits for the next key / 기호 원샷은 다음 키를 칠 때까지 기다린다
#define ONESHOT_TIMEOUT 60000

// Eager debounce (sym_eager_pk): registers on press, ignores contact changes for 40 ms after.
// 누르는 즉시 입력하고 40ms 동안 같은 키의 접점 변화를 무시한다.
#define DEBOUNCE 40

// Wireless module UART3 / 무선 모듈 UART3
#define UART_DRIVER SD3
#define UART_TX_PIN C10
#define UART_RX_PIN C11
#define UART_TX_PAL_MODE 7
#define UART_RX_PAL_MODE 7

// Bluetooth names / 블루투스 이름
#define BT1_NAME "WECAT4 BT1"
#define BT2_NAME "WECAT4 BT2"
#define BT3_NAME "WECAT4 BT3"
#define BT4_NAME "WECAT4 BT4"
#define BT5_NAME "WECAT4 BT5"

// 2.4G dongle strings, same as stock / 원래 펌웨어와 같은 2.4G 동글 문자열
#define DONGLE_MANUFACTURER "Hangsheng"
#define DONGLE_PRODUCT "TH40 PRO-2.4G  Dongle"
#define MD_XX_ENABLE true

// Keys per wireless report, same as the vendor setting / 무선 보고 키 수(제조사 설정과 같음)
#define WLS_KEYBOARD_REPORT_KEYS 5
// 1 byte: last connected device / 마지막 연결 장치 1바이트
#define EECONFIG_KB_DATA_SIZE 1

// Power saving: backlight off after 5 min idle, sleep after 30 min (wireless)
// 절전: 5분 미사용 백라이트 끔, 30분 미사용 수면(무선)
// Idle backlight timeout; wired mode refreshes activity in wireless_glue.c so it stays on.
// 입력 없음 소등. 유선은 wireless_glue.c 가 활동 시각을 갱신해 적용되지 않는다.
#define RGB_MATRIX_TIMEOUT 300000
#define RGB_MATRIX_SLEEP
#define LPWR_TIMEOUT 1800000
