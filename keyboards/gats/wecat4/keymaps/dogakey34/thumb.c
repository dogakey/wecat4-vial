// SPDX-License-Identifier: GPL-2.0-or-later
// Thumb keys for the 34-key layout.
// 34키 배열의 엄지 키 처리.
//
// THUMB (left inner thumb): the number layer turns on as soon as it is pressed. Released within
// THUMB_TAP_MS with no other key, it arms a one-shot symbol layer instead.
//   vial-qmk takes permissive hold, hold on other key press and tapping term only as single global
//   values from Vial QMK Settings, and the F/J home-row Shift must not fire on another key press
//   while this key must. So it is handled here instead of with LT.
// THUMB(왼손 안쪽 엄지): 누르는 즉시 숫자 레이어. 다른 키 없이 THUMB_TAP_MS 안에 떼면 기호 레이어 원샷.
//   vial-qmk 는 permissive hold·hold on other key press·tapping term 을 Vial QMK Settings 전역값 하나로만
//   받는다. F/J 홈로우 Shift 는 다른 키 누름만으로 켜지면 안 되고 이 키는 반대라서 LT 대신 여기서 처리한다.
//
// HANGUL: a tap switches the input language. If another key is pressed and released while HANGUL is
//   held, the language is switched back on release (type a word in the other language while held).
//   A roll where HANGUL is released first still counts as a tap.
//   macOS (base layer 0): CapsLock held 100 ms, then 30 ms gap. 2SetKorean ignores CapsLock shorter
//   than 70 ms and drops a second switch sent back to back. Windows (base layer 1): Lang1 10 ms + 10 ms.
//   Keys pressed during the switch are queued and replayed in order afterwards. Waiting in place
//   instead merges press/release reports over wireless and loses the 100 ms hold.
// HANGUL(한/영): 톡 = 입력 언어 전환. 누른 채 다른 키를 눌렀다 떼면 한/영을 뗄 때 다시 전환한다(그동안 다른 언어).
//   다음 키를 누르고 한/영을 먼저 떼는 굴림은 톡으로 본다.
//   맥(기본 레이어 0): CapsLock 100ms 누름 + 30ms 쉼. 2SetKorean 은 70ms 미만 CapsLock 과 붙어 온 두 번째 전환을 버린다.
//   윈도우(기본 레이어 1): Lang1 10ms 누름 + 10ms 쉼.
//   전환 중 들어온 키는 대기열에 두었다가 순서대로 처리한다. 그 자리에서 기다리면 무선에서 보고가 붙어 100ms 누름이 사라진다.
//
// A modifier placed on the symbol layer (the HANGUL position) cancels the one-shot without typing.
//   QMK does not clear a one-shot layer on a modifier press, so it is cleared here.
// 기호 원샷 중 기호 레이어의 수식키(한/영 자리 Shift)는 아무것도 입력하지 않고 원샷을 취소한다.
//   QMK 원샷 레이어는 수식키로 풀리지 않아서 여기서 푼다.
//
// SPC_NAV: Space on tap, edit layer (4) when held past SPACE_TAP_MS. Not used in the default keymap
//   (the right thumb is plain KC_SPC); put SPC_NAV back in the keymap to use it.
// SPC_NAV: 톡 = Space, SPACE_TAP_MS 넘게 누름 = 편집 레이어(4). 기본 키맵에서는 쓰지 않는다(오른쪽 엄지 = KC_SPC).
//
// WDEL_NAV (left outer thumb): word delete on tap (Option+Backspace on macOS, Ctrl+Backspace on
//   Windows/Linux), edit layer (4) when held past WDEL_TAP_MS. Keys pressed while undecided are queued
//   and replayed after the layer turns on, or after the word delete on a tap. Tap then press again
//   within WDEL_QUICK_TAP_MS to auto-repeat. Held together with THUMB it reaches layer 5 (tri layer).
//   LT cannot take a modified keycode on the tap side, hence a custom keycode.
// WDEL_NAV(왼손 바깥 엄지): 톡 = 단어 지우기(맥 Option+Backspace, 윈도우·리눅스 Ctrl+Backspace),
//   WDEL_TAP_MS 넘게 누름 = 편집 레이어(4). 판정 중 누른 키는 대기열에 두었다가 레이어를 켠 뒤(또는 단어 지우기 뒤)
//   순서대로 처리한다. 톡 뒤 WDEL_QUICK_TAP_MS 안에 다시 누르면 반복. THUMB 와 함께 누르면 레이어 5(tri layer).
//   LT 는 탭 쪽에 수식 조합 키코드를 받지 못해 커스텀 키코드로 처리한다.
//
// Vial QMK Settings defaults written on first boot of a new build or after EEPROM reset only:
//   permissive hold on, chordal hold on, flow tap 150 ms. Values changed later in Vial are kept.
//   Tapping term and one-shot timeout come from config.h.
// Vial QMK Settings 기본값은 새 빌드 첫 부팅이나 EEPROM 초기화 때만 넣는다: permissive hold 켬,
//   chordal hold 켬, flow tap 150ms. 그 뒤 Vial 에서 바꾼 값은 그대로 둔다. tapping term·원샷 시간은 config.h.
#include QMK_KEYBOARD_H
#include "wireless.h"
#include "qmk_settings.h"
#include "thumb.h"

#define THUMB_TAP_MS 220

#define HANGUL_MAC_HOLD_MS 100
#define HANGUL_MAC_GAP_MS 30
#define HANGUL_WIN_HOLD_MS 10
#define HANGUL_WIN_GAP_MS 10

// Setting IDs from quantum/qmk_settings.c / quantum/qmk_settings.c 의 설정 번호
#define QSID_PERMISSIVE_HOLD 22
#define QSID_CHORDAL_HOLD 26
#define QSID_FLOW_TAP_TERM 27
#define DEFAULT_FLOW_TAP_TERM 150

// Hand map for chordal hold (matrix order). Thumb row keys pair with either hand.
// chordal hold 손 구분(행렬 순서). 엄지 줄은 양손 어느 쪽과도 허용.
// Row 2 has "/" left of Z, so the left hand runs to B (2,6). / 셋째 줄은 "/" 가 Z 왼쪽이라 B(2,6)까지 왼손.
// clang-format off
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = {
    {'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R'},
    {'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R'},
    {'L', 'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R'},
    {'*', '*', '*', '*', '*', '*', '*', '*', '*', '*', '*', '*'},
};
// clang-format on

// ---- Vial QMK Settings defaults / 기본값 ----

static bool qs_defaults_due;

// A new build (different BUILD_ID) makes via_init reset keymap and settings; this runs just before that check.
// 새 빌드(BUILD_ID 다름)면 via_init 이 키맵·설정을 초기화한다. 그 판정 직전에 불린다.
void via_init_kb(void) {
    if (!via_eeprom_is_valid()) qs_defaults_due = true;
}

// EE_CLR and factory reset path (after dynamic_keymap_reset). / EE_CLR·공장 초기화 경로.
void eeconfig_init_user(void) {
    qs_defaults_due = true;
}

void keyboard_post_init_user(void) {
    if (!qs_defaults_due) return;
    qs_defaults_due = false;
    uint8_t  on   = 1;
    uint16_t flow = DEFAULT_FLOW_TAP_TERM;
    qmk_settings_set(QSID_PERMISSIVE_HOLD, &on, sizeof(on));
    qmk_settings_set(QSID_CHORDAL_HOLD, &on, sizeof(on));
    qmk_settings_set(QSID_FLOW_TAP_TERM, &flow, sizeof(flow));
}

// ---- THUMB / 왼손 안쪽 엄지 ----

static bool     th_down;
static bool     th_other; // used as number layer / 누른 동안 다른 키를 눌렀다(숫자로 씀)
static uint16_t th_time;

static void thumb_record(keyrecord_t *record) {
    if (record->event.pressed) {
        // Pressed again while a one-shot is armed: drop it and decide again. / 원샷 대기 중 다시 누르면 새로 판정.
        if (is_oneshot_layer_active()) clear_oneshot_layer_state(ONESHOT_START);
        layer_on(LAYER_NUM);
        th_down  = true;
        th_other = false;
        th_time  = record->event.time;
    } else {
        layer_off(LAYER_NUM);
        th_down = false;
        if (!th_other && TIMER_DIFF_16(record->event.time, th_time) < THUMB_TAP_MS) {
            // Same as tapping an OSL key: applies to the next key only. / OSL 키 톡과 같음: 다음 키 하나에만 적용.
            bool mac = get_highest_layer(default_layer_state) == LAYER_MAC;
            set_oneshot_layer(mac ? LAYER_SYM : LAYER_SYM_WIN, ONESHOT_START);
            clear_oneshot_layer_state(ONESHOT_PRESSED);
        }
    }
}

// ---- HANGUL / 한/영 ----

enum { HG_IDLE, HG_PRESS, HG_GAP };

#define HG_QUEUE_LEN 16

static uint8_t  hg_phase;
static uint8_t  hg_pending; // switches left to send / 보낼 전환 횟수
static uint16_t hg_kc, hg_hold, hg_gap, hg_timer;
static bool     hg_down;   // HANGUL is down / 한/영 눌림
static bool     hg_after;  // another key pressed after HANGUL / 한/영 뒤 다른 키 누름
static bool     hg_used;   // that key released first = typed while held / 그 키를 먼저 뗌 = 누른 채 치기
static bool     hg_typing; // for lighting: skip the flash on release / 조명용: 뗄 때 번쩍임 생략
static bool hg_is_korean = false;  // assumed English at boot / 부팅 시 영문으로 가정
static bool hg_was_korean = false; // state at press / 누른 순간 상태
static bool     hg_tap_valid;        // last release was a tap / 직전 뗌이 톡
static uint16_t hg_last_tap;         // time of that tap / 그 톡 시각
static bool     hg_double_tapped;    // this press is a double tap / 이번 누름이 더블탭
static uint16_t hg_press_time;       // press time / 누른 시각
#define HANGUL_HOLD_CANCEL_MS 250    // held this long alone = cancel / 이만큼 혼자 누르면 전환 취소

static keyevent_t hg_queue[HG_QUEUE_LEN];
static uint8_t    hg_q_head, hg_q_len;
static bool       hg_replaying;

bool hangul_held(void) {
    return hg_down;
}

static bool hangul_busy(void) {
    return hg_phase != HG_IDLE || hg_pending;
}

static void hangul_step(void) {
    switch (hg_phase) {
        case HG_IDLE: {
            if (!hg_pending) return;
            hg_pending--;
            bool mac = get_highest_layer(default_layer_state) == LAYER_MAC;
            hg_kc    = mac ? KC_CAPS : KC_LNG1;
            hg_hold  = mac ? HANGUL_MAC_HOLD_MS : HANGUL_WIN_HOLD_MS;
            hg_gap   = mac ? HANGUL_MAC_GAP_MS : HANGUL_WIN_GAP_MS;
            register_code(hg_kc);
            hg_timer = timer_read();
            hg_phase = HG_PRESS;
            break;
        }
        case HG_PRESS:
            if (timer_elapsed(hg_timer) < hg_hold) return;
            unregister_code(hg_kc);
            hg_timer = timer_read();
            hg_phase = HG_GAP;
            break;
        case HG_GAP:
            if (timer_elapsed(hg_timer) < hg_gap) return;
            hg_phase = HG_IDLE;
            break;
    }
}

// Only used when the queue overflows: finish the switch in place, waiting for each wireless report
// so the host still sees the full hold. / 대기열이 넘칠 때만: 그 자리에서 전환을 끝낸다(무선은 보고마다 전송 완료를 기다림).
// 누름 시간이 호스트에 그대로 보이게 한다.
static void hangul_finish_now(void) {
    while (hangul_busy()) {
        hangul_step();
        if (get_transport() != TRANSPORT_USB) wireless_wait_md_free();
        wait_ms(1);
    }
}

static void hangul_replay(void) {
    hg_replaying = true;
    while (hg_q_len && !hangul_busy()) {
        keyevent_t e = hg_queue[hg_q_head];
        hg_q_head    = (hg_q_head + 1) % HG_QUEUE_LEN;
        hg_q_len--;
        action_exec(e);
    }
    hg_replaying = false;
}

static void hangul_record(keyrecord_t *record) {
    if (record->event.pressed) {
        hg_down          = true;
        hg_after         = false;
        hg_used          = false;
        hg_typing        = false;
        hg_double_tapped = false;
        // Pressed again within 350 ms of a tap: double tap resets to Korean. / 톡 뒤 350ms 안에 다시 누르면 더블탭: 한글로 초기화.
        if (hg_tap_valid && timer_elapsed(hg_last_tap) <= 350) {
            hg_tap_valid     = false;
            hg_double_tapped = true;
            hg_is_korean     = true;
            hg_pending++;
            hangul_step();
            return;
        }
        hg_press_time = timer_read();
        hg_tap_valid  = false;
        hg_was_korean = hg_is_korean;
        if (hg_was_korean) {
            hg_pending++;      // toggle to English on press only when Korean / 한글일 때만 누를 때 영문으로
            hangul_step();
        }
    } else {
        hg_down = false;
        bool hg_cancelled = false;
        if (hg_double_tapped) {
            hg_double_tapped = false;
            hg_typing        = false;
            highlight_flash();
            return;
        }
        if (hg_used) {
            // Typed while held: restore Korean if we started in Korean. / 누른 채 치기: 한글로 시작했으면 되돌림.
            if (hg_was_korean) {
                hg_pending++;
                hangul_step();
                hg_is_korean = true;
            } else {
                hg_is_korean = false;
            }
            hg_tap_valid = false;
        } else if (!hg_after && timer_elapsed(hg_press_time) >= HANGUL_HOLD_CANCEL_MS) {
            // Long press with no other key: undo the switch sent on press. / 길게 혼자 누름: 누를 때 보낸 전환을 되돌림.
            if (hg_was_korean) {
                hg_pending++;
                hangul_step();
            }
            hg_is_korean = hg_was_korean;
            hg_tap_valid = false;
            hg_cancelled = true;
        } else {
            // Tap: flip the state. / 톡: 상태 반전.
            if (hg_was_korean) {
                hg_is_korean = false;       // already toggled on press / 누를 때 이미 바뀜
            } else {
                hg_pending++;               // started in English: switch to Korean on release / 영문 시작이면 뗄 때 한글로
                hangul_step();
                hg_is_korean = true;
            }
            hg_tap_valid = true;
            hg_last_tap  = timer_read();
        }
        // Tap: green flash on release. Typed while held: restore lighting at once. / 톡이면 번쩍임, 누른 채 쳤으면 바로 원래 조명.
        if (!hg_typing && !hg_cancelled) highlight_flash();
        hg_typing = false;
    }
}

// ---- SPC_NAV / 오른쪽 Space(기본 키맵에서는 안 씀) ----

#define SPACE_TAP_MS 200
#define SPACE_QUICK_TAP_MS SPACE_TAP_MS
#define SPC_QUEUE_LEN 16

static bool       spc_down;
static bool       spc_held;
static bool       spc_repeating;
static uint16_t   spc_time;
static uint16_t   spc_tap_time;
static bool       spc_can_quick_tap;

static keyevent_t spc_queue[SPC_QUEUE_LEN];
static uint8_t    spc_q_head, spc_q_len;
static bool       spc_replaying;

static void spc_step(void) {
    if (spc_down && !spc_held && !spc_repeating && timer_elapsed(spc_time) >= SPACE_TAP_MS) {
        spc_held = true;
        layer_on(LAYER_NAV);
        spc_replaying = true;
        while (spc_q_len) {
            keyevent_t e = spc_queue[spc_q_head];
            spc_q_head   = (spc_q_head + 1) % SPC_QUEUE_LEN;
            spc_q_len--;
            action_exec(e);
        }
        spc_replaying = false;
    }
}

static void spc_replay_tapped(uint16_t tap_time) {
    spc_tap_time      = tap_time;
    spc_can_quick_tap = true;
    spc_replaying     = true;
    tap_code(KC_SPC);
    while (spc_q_len) {
        keyevent_t e = spc_queue[spc_q_head];
        spc_q_head   = (spc_q_head + 1) % SPC_QUEUE_LEN;
        spc_q_len--;
        action_exec(e);
    }
    spc_replaying = false;
}

static void space_record(keyrecord_t *record) {
    if (record->event.pressed) {
        if (spc_can_quick_tap && timer_elapsed(spc_tap_time) < SPACE_QUICK_TAP_MS) {
            spc_down          = true;
            spc_repeating     = true;
            spc_held          = false;
            spc_can_quick_tap = false;
            register_code(KC_SPC);
            return;
        }
        spc_down          = true;
        spc_held          = false;
        spc_repeating     = false;
        spc_can_quick_tap = false;
        spc_time          = record->event.time;
        spc_q_head        = 0;
        spc_q_len         = 0;
    } else {
        if (spc_repeating) {
            unregister_code(KC_SPC);
            spc_repeating = false;
        } else if (spc_held) {
            layer_off(LAYER_NAV);
            spc_held = false;
        } else {
            spc_replay_tapped(record->event.time);
        }
        spc_down = false;
    }
}

// ---- WDEL_NAV / 왼손 바깥 엄지 ----

#define WDEL_TAP_MS 220
#define WDEL_QUICK_TAP_MS 200
#define WDEL_QUEUE_LEN 16
#define WDEL_ROW 3
#define WDEL_COL 4

static bool       wd_down;
static bool       wd_held;
static bool       wd_repeating;
static bool       wd_spent; // queue overflowed and already sent as tap / 대기열이 넘쳐 이미 톡으로 처리함
static bool       wd_can_quick_tap;
static uint16_t   wd_time;
static uint16_t   wd_tap_time;
static uint16_t   wd_kc; // keycode registered while repeating / 반복 중 등록한 키코드

static keyevent_t wd_queue[WDEL_QUEUE_LEN];
static uint8_t    wd_q_head, wd_q_len;
static bool       wd_replaying;

static uint16_t wdel_keycode(void) {
    return get_highest_layer(default_layer_state) == LAYER_MAC ? LALT(KC_BSPC) : LCTL(KC_BSPC);
}

static void wd_flush_queue(void) {
    wd_replaying = true;
    while (wd_q_len) {
        keyevent_t e = wd_queue[wd_q_head];
        wd_q_head    = (wd_q_head + 1) % WDEL_QUEUE_LEN;
        wd_q_len--;
        action_exec(e);
    }
    wd_replaying = false;
}

static void wd_step(void) {
    if (wd_down && !wd_held && !wd_repeating && !wd_spent && timer_elapsed(wd_time) >= WDEL_TAP_MS) {
        wd_held = true;
        layer_on(LAYER_NAV);
        wd_flush_queue();
    }
}

static void wd_tap(uint16_t tap_time) {
    wd_tap_time      = tap_time;
    wd_can_quick_tap = true;
    tap_code16(wdel_keycode());
    wd_flush_queue();
}

static void wdel_record(keyrecord_t *record) {
    if (record->event.pressed) {
        // THUMB held while this key pressed: THUMB was used as a layer, not a tap. / THUMB 를 레이어로 씀(뗄 때 기호 원샷 아님).
        if (th_down) th_other = true;
        if (wd_can_quick_tap && TIMER_DIFF_16(record->event.time, wd_tap_time) < WDEL_QUICK_TAP_MS) {
            wd_down          = true;
            wd_repeating     = true;
            wd_held          = false;
            wd_spent         = false;
            wd_can_quick_tap = false;
            wd_kc            = wdel_keycode();
            register_code16(wd_kc);
            return;
        }
        wd_down          = true;
        wd_held          = false;
        wd_repeating     = false;
        wd_spent         = false;
        wd_can_quick_tap = false;
        wd_time          = record->event.time;
        wd_q_head        = 0;
        wd_q_len         = 0;
    } else {
        if (wd_repeating) {
            unregister_code16(wd_kc);
            wd_repeating = false;
        } else if (wd_held) {
            layer_off(LAYER_NAV);
            wd_held = false;
        } else if (wd_spent) {
            wd_spent = false;
        } else {
            wd_tap(record->event.time);
        }
        wd_down = false;
    }
}

void matrix_scan_user(void) {
    hangul_step();
    if (!hangul_busy() && hg_q_len) hangul_replay();
    spc_step();
    wd_step();
}

// Extra filter for the M key (row 2, col 8): its contact can drop briefly while held and type twice.
// A press within M_BOUNCE_MS of the last release is dropped with its release. Other keys are untouched.
// M 키(행 2, 열 8) 접점이 누른 채 잠깐 끊겼다 붙어 두 번 입력되는 경우가 있다.
// 뗀 뒤 M_BOUNCE_MS 안의 다시 눌림과 그 뗌을 버린다. 다른 키는 건드리지 않는다.
#define M_KEY_ROW 2
#define M_KEY_COL 8
#define M_BOUNCE_MS 60
static bool     m_seen_up, m_swallow_up;
static uint16_t m_up_time;

static bool m_bounce_filter(keyrecord_t *record) {
    if (record->event.key.row != M_KEY_ROW || record->event.key.col != M_KEY_COL) return true;
    if (record->event.pressed) {
        if (m_seen_up && TIMER_DIFF_16(record->event.time, m_up_time) < M_BOUNCE_MS) {
            m_swallow_up = true;
            return false;
        }
        m_swallow_up = false;
    } else {
        if (m_swallow_up) {
            m_swallow_up = false;
            return false;
        }
        m_up_time = record->event.time;
        m_seen_up = true;
    }
    return true;
}

// Must run before tap-hold and combo handling so queued events replay with their original order and time.
// 탭/홀드·콤보 판정보다 먼저 받아야 대기열의 순서와 시각이 그대로 다시 처리된다.
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (hg_replaying || spc_replaying || wd_replaying || record->event.type != KEY_EVENT) return true;
    if (!m_bounce_filter(record)) return false;

    // Queue keys while HANGUL is switching. / 한/영 전환 중 키 대기.
    if (hangul_busy() || hg_q_len) {
        if (hg_q_len == HG_QUEUE_LEN) {
            while (hg_q_len || hangul_busy()) {
                hangul_finish_now();
                hangul_replay();
            }
            return true;
        }
        hg_queue[(hg_q_head + hg_q_len) % HG_QUEUE_LEN] = record->event;
        hg_q_len++;
        return false;
    }

    // Queue keys while SPC_NAV is undecided. / Space 판정 중 키 대기.
    if (spc_down && !spc_held && !spc_repeating) {
        if (keycode == SPC_NAV || (record->event.key.row == 3 && record->event.key.col == 7)) {
            return true;
        }
        if (spc_q_len == SPC_QUEUE_LEN) {
            spc_replay_tapped(record->event.time);
            return true;
        }
        spc_queue[(spc_q_head + spc_q_len) % SPC_QUEUE_LEN] = record->event;
        spc_q_len++;
        return false;
    }

    // Queue keys while WDEL_NAV is undecided. / 단어 지우기 키 판정 중 키 대기.
    if (wd_down && !wd_held && !wd_repeating && !wd_spent) {
        if (keycode == WDEL_NAV || (record->event.key.row == WDEL_ROW && record->event.key.col == WDEL_COL)) {
            return true;
        }
        if (wd_q_len == WDEL_QUEUE_LEN) {
            wd_spent = true;
            wd_tap(record->event.time);
            return true;
        }
        wd_queue[(wd_q_head + wd_q_len) % WDEL_QUEUE_LEN] = record->event;
        wd_q_len++;
        return false;
    }

    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    highlight_record(keycode, record);
    if (keycode == HANGUL) {
        hangul_record(record);
        return false;
    }
    if (keycode == THUMB) {
        thumb_record(record);
        return false;
    }
    if (keycode == SPC_NAV) {
        space_record(record);
        return false;
    }
    if (keycode == WDEL_NAV) {
        wdel_record(record);
        return false;
    }
    if (record->event.pressed) {
        if (th_down) th_other = true;
        if (hg_down) hg_after = hg_typing = true;
        uint8_t osl = get_oneshot_layer();
        if (IS_MODIFIER_KEYCODE(keycode) && is_oneshot_layer_active() && (osl == LAYER_SYM || osl == LAYER_SYM_WIN) && keymap_key_to_keycode(osl, record->event.key) == keycode) {
            clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
        }
    } else if (hg_down && hg_after) {
        hg_used = true;
    }
    return true;
}
