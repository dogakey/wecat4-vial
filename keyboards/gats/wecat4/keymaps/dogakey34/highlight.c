// SPDX-License-Identifier: GPL-2.0-or-later
// Status lighting: while a layer, Ctrl/Cmd or Shift is held, only the keys usable in that state stay lit.
// 상태 강조: 레이어·Ctrl/Cmd·Shift 를 누르고 있는 동안 그 상태에서 쓸 수 있는 키만 켜고 나머지는 끈다.
//   Layer 2 (numbers) / 숫자            : deep yellow 진노랑 (255,150,0)
//   Layer 3, 6 (symbols) / 기호         : apricot 살구 (255,170,90)
//   Layer 4 (edit) / 편집               : red 빨강 (255,0,0)
//   Layer 5 (F keys, system) / F키·시스템 : deep orange 진한 주황 (255,60,0)
//   HANGUL key, idle / 한/영 평상시       : grey 회색 (40,40,40), that key only, drawn over the effect
//   HANGUL key, held / 한/영 누르는 동안   : white 흰색, that key only, everything else off
//   Modifier colors follow the key, not the OS / 수식 색은 OS 가 아니라 키 이름으로 정한다:
//     Cmd (150,150,170) / Win (0,100,255) / Ctrl (0,220,170)
//   Main modifier (macOS Cmd, Windows/Linux Ctrl) / 주 수식
//     macOS Cmd    : A C V X Z S F N T W R P Q H M , ` Space Tab ← → Enter
//     Windows Ctrl : macOS Ctrl and Cmd lists combined / 맥 Ctrl·Cmd 목록을 합친 것
//   Second modifier (macOS Ctrl, Windows/Linux Win) / 보조 수식
//     macOS Ctrl   : tmux, shell, line editing / tmux·셸·줄 편집 A B C D E F G H K L N O P R S T U V W X Y Z ← → ↑ Tab Enter
//     Windows Win  : E F P R Tab , .
//   Alt (macOS Option): green 초록 (0,255,0)
//     macOS Option : ← → word move, Backspace word delete, Enter / 단어 이동·단어 지우기·Enter
//     Windows Alt  : Tab switch window, F4 close, ← → back/forward, Enter / 창 전환·닫기·뒤로·앞으로·Enter
//   Shift: keys whose output changes with Shift + Enter / Shift 로 결과가 바뀌는 키·Enter, pink 분홍 (255,0,116)
//   Modifier combo (2+ of Ctrl/Gui/Alt/Shift) / 수식키 겹침(2개 이상): lime green 연두 (200,255,0) — intersection of held modifier lists / 누른 수식키 목록의 교집합만 점등
//   Caps Lock on (host LED) / 호스트 Caps Lock 켜짐: KC_CAPS and HANGUL keys white 흰색 (200,200,200), min brightness 128, kept over other states
//   Layer keys (THUMB [3,5], WDEL_NAV [3,4]) show the color of the layer they opened.
//     With no layer open, WDEL_NAV is dim red (8,0,0) and white while pressed.
//   레이어 진입 키는 연 레이어의 색으로 켠다. 레이어가 없으면 단어 지우기 키는 가장 약한 빨강, 누르는 동안 흰색.
// Priority / 우선순위: layer > HANGUL held > modifier combo > single modifier.
// The current keymap is read every frame, so keys moved in Vial need no reflash.
// 매 프레임 현재 키맵(Vial 편집 포함)을 읽어 판정하므로 키를 옮겨도 다시 구울 필요가 없다.
// Highlight colors scale with the current RGB brightness (V). / 강조색은 현재 밝기(V)에 비례한다.
// Battery and connection indicators (wireless_glue.c) draw after this and always win.
// 배터리·연결 표시(wireless_glue.c)는 이 뒤에 그려 항상 우선한다.
#include QMK_KEYBOARD_H
#include <string.h>
#include <lib/lib8tion/lib8tion.h>
#include "ws2812.h"
#include "wireless.h"
#include "thumb.h"

static void highlight(uint8_t led_min, uint8_t led_max);

enum { HL_NONE, HL_LAYER, HL_HANGUL, HL_COMBO, HL_MAIN, HL_SUB, HL_ALT, HL_SHIFT };

typedef enum { MOD_KIND_CTRL, MOD_KIND_GUI, MOD_KIND_ALT, MOD_KIND_SHIFT } mod_kind_t;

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
        case KC_LEFT: case KC_RGHT: case KC_ENT:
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
        case KC_GRV: case KC_SPC: case KC_TAB: case KC_LEFT: case KC_RGHT: case KC_ENT:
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
        case KC_UP: case KC_TAB: case KC_ENT:
            return true;
        default:
            return false;
    }
}

static bool is_shiftable(uint16_t kc) {
    return (kc >= KC_A && kc <= KC_0) || (kc >= KC_MINS && kc <= KC_SLSH) || kc == KC_NUBS || kc == KC_ENT;
}

static uint8_t mod_kind_count(uint8_t mods) {
    return ((mods & MOD_MASK_CTRL) != 0)
         + ((mods & MOD_MASK_GUI) != 0)
         + ((mods & MOD_MASK_ALT) != 0)
         + ((mods & MOD_MASK_SHIFT) != 0);
}

// Per-modifier highlight predicate (shared by single and combo states) / 수식키 종류별 점등 목록 판정(단독·겹침 공용)
static bool is_mod_key(mod_kind_t kind, uint16_t kc, bool win) {
    switch (kind) {
        case MOD_KIND_CTRL:
            return win ? (is_ctrl_key(kc) || is_cmd_key(kc)) : is_ctrl_key(kc);
        case MOD_KIND_GUI:
            return win ? is_win_gui_key(kc) : is_cmd_key(kc);
        case MOD_KIND_ALT:
            return is_alt_key(kc, win);
        case MOD_KIND_SHIFT:
            return is_shiftable(kc);
        default:
            return false;
    }
}

// Highlight predicate for held modifiers: single list when one modifier, intersection when 2+.
// 눌린 수식키 조합에 대한 점등 여부: 단독이면 해당 목록, 2개 이상이면 누른 수식키 목록의 교집합.
static bool is_mods_key(uint8_t mods, uint16_t kc, bool win) {
    bool ctrl  = (mods & MOD_MASK_CTRL) != 0;
    bool gui   = (mods & MOD_MASK_GUI) != 0;
    bool alt   = (mods & MOD_MASK_ALT) != 0;
    bool shift = (mods & MOD_MASK_SHIFT) != 0;
    if (!ctrl && !gui && !alt && !shift) return false;
    return (!ctrl  || is_mod_key(MOD_KIND_CTRL, kc, win))
        && (!gui   || is_mod_key(MOD_KIND_GUI, kc, win))
        && (!alt   || is_mod_key(MOD_KIND_ALT, kc, win))
        && (!shift || is_mod_key(MOD_KIND_SHIFT, kc, win));
}

// Resolve highlight state (priority: layers 2-6 > HANGUL held > 2+ modifiers (HL_COMBO) > single modifier).
// 강조 상태 결정(우선순위: 레이어 2~6 > 한/영 누름 > 수식키 2개 이상(HL_COMBO) > 수식키 단독).
static uint8_t resolve_highlight_state(uint8_t layer, bool hangul_down, uint8_t mods, bool win) {
    if (layer >= LAYER_NUM) return HL_LAYER;
    if (hangul_down) return HL_HANGUL;
    if (mod_kind_count(mods) >= 2) return HL_COMBO;
    uint8_t mainm = win ? MOD_MASK_CTRL : MOD_MASK_GUI;
    uint8_t subm  = win ? MOD_MASK_GUI : MOD_MASK_CTRL;
    if (mods & mainm) return HL_MAIN;
    if (mods & subm) return HL_SUB;
    if (mods & MOD_MASK_ALT) return HL_ALT;
    if (mods & MOD_MASK_SHIFT) return HL_SHIFT;
    return HL_NONE;
}

// The language switch flash was removed; kept empty for thumb.c. / 언어 전환 번쩍임은 뺐다. thumb.c 호출용 빈 함수.
void highlight_flash(void) {}

void highlight_record(uint16_t keycode, keyrecord_t *record) {
    (void)keycode;
    (void)record;
}

// Brightness up step: ~+25% proportional, min +1, max 255 / 밝기 올림 키: 약 +25% 비율 단계, 최소 +1, 최대 255
static uint8_t step_val_up(uint8_t val) {
    uint16_t a = (uint16_t)val + 1;
    uint16_t b = (uint16_t)val * 5 / 4;
    uint16_t r = a > b ? a : b;
    return r > 255 ? 255 : (uint8_t)r;
}

// Brightness down step: ~-20% proportional, min -1, floor 1 (use RGB toggle to turn off)
// 밝기 내림 키: 약 -20% 비율 단계, 최소 -1, 최저 1(끄기는 조명 토글 사용)
static uint8_t step_val_down(uint8_t val) {
    uint8_t a = val > 0 ? (uint8_t)(val - 1) : 0;
    uint8_t b = (uint8_t)((uint16_t)val * 4 / 5);
    uint8_t r = a < b ? a : b;
    return r < 1 ? 1 : r;
}

// Intercept brightness keycodes (UG_VALU/UG_VALD, RM_VALU/RM_VALD) for proportional steps, saving to EEPROM.
// 밝기 키코드(UG_VALU/UG_VALD, RM_VALU/RM_VALD)를 가로채 비율 단계로 처리한다(EEPROM 저장).
bool highlight_val_record(uint16_t keycode, keyrecord_t *record) {
    bool up;
    switch (keycode) {
        case QK_UNDERGLOW_VALUE_UP:
        case QK_RGB_MATRIX_VALUE_UP:
            up = true;
            break;
        case QK_UNDERGLOW_VALUE_DOWN:
        case QK_RGB_MATRIX_VALUE_DOWN:
            up = false;
            break;
        default:
            return true;
    }
    if (record->event.pressed) {
        if (get_mods() & MOD_MASK_SHIFT) up = !up;
        hsv_t   hsv = rgb_matrix_get_hsv();
        uint8_t nv  = up ? step_val_up(hsv.v) : step_val_down(hsv.v);
        rgb_matrix_sethsv(hsv.h, hsv.s, nv);
    }
    return false;
}

// Current limit for all 47 LEDs on the board: within 80% of (USB max current - non-LED draw).
// 전류 상한(한 보드 전체 47개 LED 합계): (USB 최대 전류 - LED 외 소비분)의 80% 이내.
#ifndef USB_MAX_POWER_CONSUMPTION
#    define USB_BUDGET_MA 500U
#else
#    define USB_BUDGET_MA ((uint32_t)USB_MAX_POWER_CONSUMPTION)
#endif
#define NON_LED_MA      100U
#define LED_MARGIN_PCT  80U
#define MA_PER_CH255    12U
#define POWER_SUM_LIMIT ((USB_BUDGET_MA - NON_LED_MA) * LED_MARGIN_PCT / 100U * 255U / MA_PER_CH255)

static uint32_t frame_rgb_sum(const ws2812_led_t *leds, uint8_t count) {
    uint32_t sum = 0;
    for (uint8_t i = 0; i < count; i++) {
        sum += (uint32_t)leds[i].r + leds[i].g + leds[i].b;
    }
    return sum;
}

// If total R+G+B of the final frame exceeds POWER_SUM_LIMIT, scale the whole frame down uniformly.
// 최종 프레임의 R+G+B 합이 POWER_SUM_LIMIT을 넘으면 전체를 같은 비율로 낮춘다.
static bool apply_power_limit(ws2812_led_t *leds, uint8_t count) {
    uint32_t sum = frame_rgb_sum(leds, count);
    if (sum <= POWER_SUM_LIMIT) return false;
    for (uint8_t i = 0; i < count; i++) {
        leds[i].r = (uint8_t)((uint32_t)leds[i].r * POWER_SUM_LIMIT / sum);
        leds[i].g = (uint8_t)((uint32_t)leds[i].g * POWER_SUM_LIMIT / sum);
        leds[i].b = (uint8_t)((uint32_t)leds[i].b * POWER_SUM_LIMIT / sum);
    }
    return true;
}

extern ws2812_led_t ws2812_leds[RGB_MATRIX_LED_COUNT];
extern void         __real_ws2812_flush(void);

// Apply current limit once right before LED output; restore buffer afterward to avoid cumulative dimming.
// LED 출력 직전 단 한 곳에서 전류 상한 적용(전송 후 원본 버퍼 복원으로 부분 갱신 효과 누적 축소 방지).
void __wrap_ws2812_flush(void) {
    ws2812_led_t saved[RGB_MATRIX_LED_COUNT];
    bool         scaled = false;
    if (frame_rgb_sum(ws2812_leds, RGB_MATRIX_LED_COUNT) > POWER_SUM_LIMIT) {
        memcpy(saved, ws2812_leds, sizeof(saved));
        apply_power_limit(ws2812_leds, RGB_MATRIX_LED_COUNT);
        scaled = true;
    }
    __real_ws2812_flush();
    if (scaled) {
        memcpy(ws2812_leds, saved, sizeof(saved));
    }
}

// Scale one fixed color channel by the current brightness (ceiling: 0 if c==0 or v==0, else >= 1).
// 고정 색 한 채널을 현재 밝기 비율로 줄인다(올림: c=0 또는 v=0이면 0, 그 외 최소 1).
static uint8_t dim(uint8_t c, uint8_t v) {
    return (uint8_t)(((uint16_t)c * v + 254U) / 255U);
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
#define CAPS_MIN_VAL 128 // Minimum brightness for Caps Lock indicator keys (KC_CAPS, HANGUL; mid-range of 0..255) / 캡스락 표시 키(KC_CAPS·한/영) 최소 밝기(0~255 중간값)

// Layer highlight colors before brightness scaling / 레이어 강조 색(밝기 적용 전)
static void layer_rgb(uint8_t layer, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (layer == LAYER_NUM) {
        *r = 255, *g = 150, *b = 0; // numbers: deep yellow / 숫자: 진노랑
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
        rgb_matrix_set_color(i, red, 0, 0);
    }
    return true;
}

extern rgb_t rgb_matrix_hsv_to_rgb(hsv_t hsv);

// Reverse Cycle Left/Right rainbow flow to right-to-left (x + time) in macOS mode.
// Windows/Linux mode (LAYER_WIN) keeps the stock left-to-right effect (x - time).
// Non-directional effects, status highlights, wireless indicators, and current limiting are unchanged.
// 맥 모드에서 Cycle Left/Right 효과의 흐름을 우→좌(x + time)로 반전한다.
// 리눅스/윈도우 모드(LAYER_WIN)에서는 stock 효과(x - time) 결과를 그대로 둔다.
// 방향 없는 효과와 상태 강조(highlight)·무선 표시(wireless_glue)·전류 상한(__wrap_ws2812_flush)에는 손대지 않는다.
static void mac_cycle_right_left(uint8_t led_min, uint8_t led_max) {
    if (rgb_matrix_get_mode() != RGB_MATRIX_CYCLE_LEFT_RIGHT) return;
    if (get_highest_layer(default_layer_state) == LAYER_WIN) return;
    uint8_t time = scale16by8(g_rgb_timer, qadd8(rgb_matrix_config.speed / 4, 1));
    hsv_t   hsv  = rgb_matrix_config.hsv;
    for (uint8_t i = led_min; i < led_max; i++) {
        if (!HAS_ANY_FLAGS(g_led_config.flags[i], rgb_matrix_config.flags)) continue;
        hsv.h     = g_led_config.point[i].x + time;
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    mac_cycle_right_left(led_min, led_max);
    highlight(led_min, led_max);
    return true;
}

static void highlight(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);
    uint8_t mods  = get_mods();
    bool    win   = get_highest_layer(default_layer_state) == LAYER_WIN;
    bool    caps  = host_keyboard_led_state().caps_lock;
    uint8_t state = resolve_highlight_state(layer, hangul_held(), mods, win);

    uint8_t v         = rgb_matrix_get_val();
    uint8_t idle_g    = dim(40, v); // HANGUL idle grey (dim ceiling keeps >= 1 when v > 0) / 한/영 평상시 회색(dim 올림으로 v>0이면 최소 1)
    uint8_t caps_v    = dim(200, v < CAPS_MIN_VAL ? CAPS_MIN_VAL : v);

    if (state == HL_NONE) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                uint8_t i = g_led_config.matrix_co[row][col];
                if (i == NO_LED || i < led_min || i >= led_max) continue;
                keypos_t pos    = {.row = row, .col = col};
                uint16_t raw_kc = keymap_key_to_keycode(layer_switch_get_layer(pos), pos);
                if (caps && (basic_kc(raw_kc) == KC_CAPS || raw_kc == HANGUL)) {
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
        case HL_COMBO: // 2+ modifiers held: lime green / 수식키 겹침(2개 이상): 연두
            r = 200, g = 255, b = 0;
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
                } else {
                    on = is_mods_key(mods, kc, win);
                }
            }
            if (caps && (basic_kc(raw_kc) == KC_CAPS || raw_kc == HANGUL)) {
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
