// SPDX-License-Identifier: GPL-2.0-or-later
// Status lighting: while a layer, Ctrl/Cmd or Shift is held, only the keys usable in that state stay lit.
// 상태 강조: 레이어·Ctrl/Cmd·Shift 를 누르고 있는 동안 그 상태에서 쓸 수 있는 키만 켜고 나머지는 끈다.
//   Layer 2 (numbers) / 숫자            : yellow 노랑 (255,200,0)
//   Layer 3, 6 (symbols) / 기호         : apricot 살구 (255,170,90)
//   Layer 4 (edit) / 편집               : red 빨강 (255,0,0)
//   Layer 5 (F keys, system) / F키·시스템 : deep orange 진한 주황 (255,60,0)
//   HANGUL key, idle / 한/영 평상시       : grey 회색 (40,40,40), that key only, drawn over the effect
//   HANGUL key, held / 한/영 누르는 동안   : white 흰색, that key only, everything else off
//   Modifier colors follow the key, not the OS / 수식 색은 OS 가 아니라 키 이름으로 정한다:
//     Cmd (150,150,170) / Win (0,100,255) / Ctrl (0,220,170)
//   Main modifier (macOS Cmd, Windows/Linux Ctrl) / 주 수식
//     macOS Cmd    : A C V X Z S F N T W R P Q H M , ` Space Tab ← →
//     Windows Ctrl : macOS Ctrl and Cmd lists combined / 맥 Ctrl·Cmd 목록을 합친 것
//   Second modifier (macOS Ctrl, Windows/Linux Win) / 보조 수식
//     macOS Ctrl   : tmux, shell, line editing / tmux·셸·줄 편집 A B C D E F G H K L N O P R S T U V W X Y Z ← → ↑ Tab
//     Windows Win  : E F P R Tab , .
//   Alt (macOS Option): green 초록 (0,255,0)
//     macOS Option : ← → word move, Backspace word delete / 단어 이동·단어 지우기
//     Windows Alt  : Tab switch window, F4 close, ← → back/forward / 창 전환·닫기·뒤로·앞으로
//   Shift: keys whose output changes with Shift / Shift 로 결과가 바뀌는 키, pink 분홍 (255,0,116)
//   Caps Lock on (host LED) / 호스트 Caps Lock 켜짐: KC_CAPS key white 흰색 (200,200,200), kept over other states
//   Layer keys (THUMB [3,5], WDEL_NAV [3,4]) show the color of the layer they opened.
//     With no layer open, WDEL_NAV is dim red (8,0,0) and white while pressed.
//   레이어 진입 키는 연 레이어의 색으로 켠다. 레이어가 없으면 단어 지우기 키는 가장 약한 빨강, 누르는 동안 흰색.
// Priority / 우선순위: layer > HANGUL held > main modifier > second modifier > Alt > Shift.
// The current keymap is read every frame, so keys moved in Vial need no reflash.
// 매 프레임 현재 키맵(Vial 편집 포함)을 읽어 판정하므로 키를 옮겨도 다시 구울 필요가 없다.
// Highlight colors scale with the current RGB brightness (V). / 강조색은 현재 밝기(V)에 비례한다.
// Battery and connection indicators (wireless_glue.c) draw after this and always win.
// 배터리·연결 표시(wireless_glue.c)는 이 뒤에 그려 항상 우선한다.
#include QMK_KEYBOARD_H
#include "wireless.h"
#include "thumb.h"

static void highlight(uint8_t led_min, uint8_t led_max);

enum { HL_NONE, HL_LAYER, HL_HANGUL, HL_MAIN, HL_SUB, HL_ALT, HL_SHIFT };

// Blink half period of the current mode key (on and off each), 2 per second / 현재 모드 키 깜박임 반주기, 초당 2회
#define MODE_BLINK_HALF_MS 250

// Tap-hold and modified keycodes are judged by their tap keycode. / 탭홀드·수식 조합 키는 탭 쪽 키코드로 판정.
static uint16_t basic_kc(uint16_t kc) {
    if (IS_QK_MOD_TAP(kc)) return QK_MOD_TAP_GET_TAP_KEYCODE(kc);
    if (IS_QK_LAYER_TAP(kc)) return QK_LAYER_TAP_GET_TAP_KEYCODE(kc);
    if (IS_QK_MODS(kc)) return QK_MODS_GET_BASIC_KEYCODE(kc);
    if (kc == WDEL_NAV) return KC_BSPC; // word delete tap-hold: tap side is Option/Ctrl+Backspace / 탭 쪽은 Option/Ctrl+Backspace
    return kc;
}

static bool is_alt_key(uint16_t kc, bool win) {
    switch (kc) {
        case KC_LEFT: case KC_RGHT:
            return true;
        case KC_BSPC:
            return !win;
        case KC_TAB: case KC_F4:
            return win;
        default:
            return false;
    }
}

// Windows/Linux Win: E F P R Tab , .
static bool is_win_gui_key(uint16_t kc) {
    switch (kc) {
        case KC_E: case KC_F: case KC_P: case KC_R: case KC_TAB: case KC_COMM: case KC_DOT:
            return true;
        default:
            return false;
    }
}

// Cmd (Gui): common macOS shortcuts / 맥 공통 단축키
static bool is_cmd_key(uint16_t kc) {
    switch (kc) {
        case KC_A: case KC_C: case KC_V: case KC_X: case KC_Z: case KC_S: case KC_F: case KC_N:
        case KC_T: case KC_W: case KC_R: case KC_P: case KC_Q: case KC_H: case KC_M: case KC_COMM:
        case KC_GRV: case KC_SPC: case KC_TAB: case KC_LEFT: case KC_RGHT:
            return true;
        default:
            return false;
    }
}

// Ctrl on macOS: tmux (B prefix, D detach/EOF, S session), shell (C stop, Z suspend, L clear, R history),
// line editing (A/E start/end, U/K/W delete, P/N previous/next), system (←→ desktops, ↑ Mission Control,
// Tab tab switch), Emacs-style keys (B/F, H, O, T, V, Y, G, X).
// 맥 Ctrl: tmux·셸·줄 편집·시스템·Emacs 식 편집 단축키.
static bool is_ctrl_key(uint16_t kc) {
    switch (kc) {
        case KC_A: case KC_B: case KC_C: case KC_D: case KC_E: case KC_F: case KC_G: case KC_H:
        case KC_K: case KC_L: case KC_N: case KC_O: case KC_P: case KC_R: case KC_S: case KC_T:
        case KC_U: case KC_V: case KC_W: case KC_X: case KC_Y: case KC_Z: case KC_LEFT: case KC_RGHT:
        case KC_UP: case KC_TAB:
            return true;
        default:
            return false;
    }
}

static bool is_shiftable(uint16_t kc) {
    return (kc >= KC_A && kc <= KC_0) || (kc >= KC_MINS && kc <= KC_SLSH) || kc == KC_NUBS;
}

// The language switch flash was removed; kept empty for thumb.c. / 언어 전환 번쩍임은 뺐다. thumb.c 호출용 빈 함수.
void highlight_flash(void) {}

void highlight_record(uint16_t keycode, keyrecord_t *record) {
    (void)keycode;
    (void)record;
}

// Scale one fixed color channel by the current brightness. / 고정 색 한 채널을 현재 밝기 비율로 줄인다.
static uint8_t dim(uint8_t c, uint8_t v) {
    return (uint16_t)c * v / 255;
}

// Layer keys (row, col): THUMB = [3,5] (tap symbol one-shot, hold number L2),
// WDEL_NAV = [3,4] (tap word delete, hold edit L4). Both together = L5.
// 레이어 진입 키: THUMB [3,5](톡 기호 원샷, 누름 숫자 L2), WDEL_NAV [3,4](톡 단어 지우기, 누름 편집 L4). 함께 누르면 L5.
#define ENTRY_TH_ROW 3
#define ENTRY_TH_COL 5
#define ENTRY_WDEL_ROW 3
#define ENTRY_WDEL_COL 4
#define IDLE_KEY_R 8     // WDEL_NAV idle: dimmest red, scaled, at least 1 / 단어 지우기 키 평상시 가장 약한 빨강
#define IDLE_PRESS_W 200 // WDEL_NAV pressed: white, scaled / 누르는 동안 흰색

// Layer highlight colors before brightness scaling / 레이어 강조 색(밝기 적용 전)
static void layer_rgb(uint8_t layer, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (layer == LAYER_NUM) {
        *r = 255, *g = 200, *b = 0; // numbers: yellow / 숫자: 노랑
    } else if (layer == LAYER_SYM || layer == LAYER_SYM_WIN) {
        *r = 255, *g = 170, *b = 90; // symbols: apricot / 기호: 살구
    } else if (layer == LAYER_NAV) {
        *r = 255, *g = 0, *b = 0; // edit: red / 편집: 빨강
    } else {
        *r = 255, *g = 60, *b = 0; // F keys, system: deep orange / F키·시스템: 진한 주황
    }
}

// Draw a layer key. Returns true if drawn (wins over status lighting).
// With no layer open, WDEL_NAV is dim red, white while pressed.
// 진입 키를 그렸으면 true(상태 강조보다 우선). 레이어가 없으면 단어 지우기 키는 약한 빨강, 누르는 동안 흰색.
static bool draw_entry_key(uint8_t i, uint8_t row, uint8_t col, uint8_t layer, uint8_t v) {
    bool th = row == ENTRY_TH_ROW && col == ENTRY_TH_COL;
    bool wd = row == ENTRY_WDEL_ROW && col == ENTRY_WDEL_COL;
    if (!th && !wd) return false;
    if (layer >= LAYER_NUM) {
        bool on = layer == LAYER_NUM || layer == LAYER_SYM || layer == LAYER_SYM_WIN ? th
                  : layer == LAYER_NAV                                              ? wd
                                                                                    : true;
        if (on) {
            uint8_t r, g, b;
            layer_rgb(layer, &r, &g, &b);
            rgb_matrix_set_color(i, dim(r, v), dim(g, v), dim(b, v));
            return true;
        }
        // On the number layer only WDEL_NAV keeps its idle look. / 숫자 레이어에서는 단어 지우기 키만 평상시 표시 유지.
        if (!(wd && layer == LAYER_NUM)) return false;
    }
    if (!wd) return false;
    if (matrix_is_on(row, col)) {
        uint8_t w = dim(IDLE_PRESS_W, v);
        rgb_matrix_set_color(i, w, w, w);
    } else {
        uint8_t red = dim(IDLE_KEY_R, v);
        if (red == 0) red = 1;
        rgb_matrix_set_color(i, red, 0, 0);
    }
    return true;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    highlight(led_min, led_max);
    return true;
}

static void highlight(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);
    uint8_t mods  = get_mods();
    bool    win   = get_highest_layer(default_layer_state) == LAYER_WIN;
    bool    caps  = host_keyboard_led_state().caps_lock;
    uint8_t mainm = win ? MOD_MASK_CTRL : MOD_MASK_GUI;
    uint8_t subm  = win ? MOD_MASK_GUI : MOD_MASK_CTRL;
    uint8_t state = layer >= LAYER_NUM       ? HL_LAYER
                    : hangul_held()          ? HL_HANGUL
                    : (mods & mainm)         ? HL_MAIN
                    : (mods & subm)          ? HL_SUB
                    : (mods & MOD_MASK_ALT)  ? HL_ALT
                    : (mods & MOD_MASK_SHIFT) ? HL_SHIFT
                                             : HL_NONE;

    uint8_t v         = rgb_matrix_get_val();
    uint8_t idle_g    = dim(40, v); // HANGUL idle grey, at least 1 / 한/영 평상시 회색
    if (idle_g == 0) idle_g = 1;
    uint8_t caps_v    = dim(200, v);

    if (state == HL_NONE) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                uint8_t i = g_led_config.matrix_co[row][col];
                if (i == NO_LED || i < led_min || i >= led_max) continue;
                keypos_t pos    = {.row = row, .col = col};
                uint16_t raw_kc = keymap_key_to_keycode(layer_switch_get_layer(pos), pos);
                if (caps && basic_kc(raw_kc) == KC_CAPS) {
                    rgb_matrix_set_color(i, caps_v, caps_v, caps_v);
                } else if (raw_kc == HANGUL) {
                    rgb_matrix_set_color(i, idle_g, idle_g, idle_g);
                } else {
                    draw_entry_key(i, row, col, layer, v);
                }
            }
        }
        return;
    }

    uint8_t r, g, b;
    switch (state) {
        case HL_LAYER:
            layer_rgb(layer, &r, &g, &b);
            break;
        case HL_HANGUL: // HANGUL held: white / 한/영 누르는 동안: 흰색
            r = 255, g = 255, b = 255;
            break;
        case HL_MAIN: // macOS Cmd = blue-grey, Windows/Linux Ctrl = teal / 맥 Cmd 회청색, 윈·리눅스 Ctrl 청록
            if (win) {
                r = 0, g = 220, b = 170;
            } else {
                r = 150, g = 150, b = 170;
            }
            break;
        case HL_SUB: // macOS Ctrl = teal, Windows/Linux Win = blue / 맥 Ctrl 청록, 윈·리눅스 Win 파랑
            if (win) {
                r = 0, g = 100, b = 255;
            } else {
                r = 0, g = 220, b = 170;
            }
            break;
        case HL_ALT: // Alt / Option: green / 초록
            r = 0, g = 255, b = 0;
            break;
        default: // Shift: pink / 분홍
            r = 255, g = 0, b = 116;
            break;
    }

    r = dim(r, v), g = dim(g, v), b = dim(b, v);

    for (uint8_t i = led_min; i < led_max; i++) rgb_matrix_set_color(i, 0, 0, 0);

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t i = g_led_config.matrix_co[row][col];
            if (i == NO_LED || i < led_min || i >= led_max) continue;
            keypos_t pos    = {.row = row, .col = col};
            uint16_t raw_kc = keymap_key_to_keycode(layer_switch_get_layer(pos), pos);
            bool     on;
            if (state == HL_LAYER) {
                uint16_t kc = keymap_key_to_keycode(layer, pos);
                on          = kc != KC_TRNS && kc != KC_NO;
                // Blink this mode's Mac/Win switch key to show the current mode. / 지금 모드의 맥/윈 전환 키를 깜박여 알린다.
                if (on && IS_QK_PERSISTENT_DEF_LAYER(kc) && QK_PERSISTENT_DEF_LAYER_GET_LAYER(kc) == get_highest_layer(default_layer_state) && (timer_read() / MODE_BLINK_HALF_MS) % 2) on = false;
            } else {
                // A transparent key falls through to the key that would actually be sent. / 투명 키는 아래 레이어의 실제 키로 본다.
                uint16_t kc = basic_kc(raw_kc);
                if (state == HL_HANGUL) {
                    on = raw_kc == HANGUL;
                } else if (state == HL_SHIFT) {
                    on = is_shiftable(kc);
                } else if (state == HL_ALT) {
                    on = is_alt_key(kc, win);
                } else if (state == HL_MAIN) {
                    on = win ? (is_ctrl_key(kc) || is_cmd_key(kc)) : is_cmd_key(kc); // Windows/Linux Ctrl uses the combined list / 윈·리눅스 Ctrl 은 합친 목록
                } else {
                    on = win ? is_win_gui_key(kc) : is_ctrl_key(kc);
                }
            }
            if (caps && basic_kc(raw_kc) == KC_CAPS) {
                rgb_matrix_set_color(i, caps_v, caps_v, caps_v);
            } else if (draw_entry_key(i, row, col, layer, v)) {
                // Layer keys win over status lighting. / 진입 키는 상태 강조보다 우선.
            } else if (on) {
                rgb_matrix_set_color(i, r, g, b);
            } else if (raw_kc == HANGUL) {
                rgb_matrix_set_color(i, idle_g, idle_g, idle_g);
            }
        }
    }
}
