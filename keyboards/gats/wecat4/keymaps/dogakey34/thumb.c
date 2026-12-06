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
// HANGUL: a tap switches the input language. If another key is pressed while HANGUL is held,
//   it switches to English while held and restores Korean on release when started in Korean.
//   macOS (base layer 0): CapsLock 100 ms pulse with >= 220 ms gap between pulses. Pressing in Korean
//   queues an immediate switch to English; pressing in English waits for release or another key.
//   Holding alone >= 220 ms passes raw CapsLock down/up through to macOS; double-tapping within
//   350 ms forces Korean; host CapsLock LED is checked 150 ms after a pulse to recover from misfires.
//   Keys pressed while waiting for a hold-typing switch (up + 100 ms) are queued and replayed in order.
//   Windows/Linux (base layer 1): Lang1 10 ms + 10 ms; keys during the switch are queued and replayed.
// HANGUL(한/영): 톡 = 입력 언어 전환. 한글 상태에서 누른 채 다른 키를 치면 영문으로 전환해 치고 뗄 때 한글로 돌아온다.
//   맥(기본 레이어 0): CapsLock 100ms 펄스 + 펄스 사이 220ms 이상 간격. 한글 시작이면 누르는 즉시 영문 전환,
//   영문 시작이면 뗄 때·다른 키 누름까지 대기. 혼자 220ms 이상 누르면 CapsLock 원신호를 그대로 전달한다.
//   350ms 안 더블탭으로 한글 강제 맞춤, 펄스 뗌 + 150ms 호스트 CapsLock LED 확인으로 오작동을 보정한다.
//   누른 채 치기 전환 대기(뗌 + 100ms) 중 들어온 키는 대기열에 두었다가 순서대로 처리한다.
//   윈도우·리눅스(기본 레이어 1): Lang1 10ms 누름 + 10ms 쉼, 전환 중 키는 대기열에 두었다가 순서대로 처리한다.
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
//   permissive hold on, chordal hold on, flow tap off (0). Flow tap turns right-hand J Shift pressed
//   right after a right-hand vowel (e.g. Korean tense consonants) back into a letter; same-hand rolls
//   are already guarded by chordal hold. Values changed later in Vial are kept.
//   Tapping term and one-shot timeout come from config.h.
// Vial QMK Settings 기본값은 새 빌드 첫 부팅이나 EEPROM 초기화 때만 넣는다: permissive hold 켬,
//   chordal hold 켬, flow tap 끔(0). 한글 쌍자음의 오른손 J Shift 가 오른손 모음 직후에 눌려 flow tap 이
//   글자로 바꿔 버리므로 끈다(같은 손 롤은 chordal hold 가 막는다). 그 뒤 Vial 에서 바꾼 값은 그대로 둔다.
//   tapping term·원샷 시간은 config.h.
#include QMK_KEYBOARD_H
#include "wireless.h"
#include "qmk_settings.h"
#include "thumb.h"

#define THUMB_TAP_MS 220

#define HANGUL_MAC_HOLD_MS 100
#define HANGUL_MAC_GAP_MS 220
#define HANGUL_MAC_HOLD_THRESH_MS 220
#define HANGUL_MAC_SWITCH_WAIT_MS 100
#define HANGUL_MAC_LED_CHECK_MS 150
#define HANGUL_MAC_DOUBLE_TAP_MS 350
#define HANGUL_MAC_CAPS_THRESH_MS 440
#define HANGUL_MAC_CAPS_CLEAN_MS 500
#define HANGUL_WIN_HOLD_MS 10
#define HANGUL_WIN_GAP_MS 10

// Setting IDs from quantum/qmk_settings.c / quantum/qmk_settings.c 의 설정 번호
#define QSID_PERMISSIVE_HOLD 22
#define QSID_CHORDAL_HOLD 26
#define QSID_FLOW_TAP_TERM 27
// Flow tap disabled by default (chordal hold handles same-hand rolls) / flow tap 기본 비활성(같은 손 롤은 chordal hold 로 처리)
#define DEFAULT_FLOW_TAP_TERM 0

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

// ---- macOS (base layer 0) hybrid CapsLock Hangul logic / 맥 모드(기본 레이어 0) 한/영 혼합 로직 ----

enum { MAC_TX_IDLE, MAC_TX_PULSE_DOWN, MAC_TX_RAW_DOWN };
enum { HG_MAC_IDLE, HG_MAC_PENDING, HG_MAC_B, HG_MAC_C_WAIT_DOWN, HG_MAC_C_ACTIVE };

static bool     mac_korean;           // modeled macOS input source as of last CapsLock up (false=EN, true=KR) / 마지막 CapsLock 뗌 기준 맥 입력 소스 모델
static bool     mac_caps;             // modeled macOS Caps Lock state as of last CapsLock up / 마지막 CapsLock 뗌 기준 맥 캡스락 모델
static uint8_t  mac_tx_phase;
static uint32_t mac_tx_timer;
static uint32_t mac_raw_down_time;
static bool     mac_last_up_valid;
static uint32_t mac_last_up_time;
static uint8_t  mac_pulse_q;          // normal pulse queue / 일반 펄스 큐
static uint8_t  mac_corr_pulse_q;     // LED-correction pulse queue (max 1 per sequence, not re-checked) / LED 보정 펄스 큐(시퀀스당 최대 1회, 재보정 안 함)
static bool     mac_tx_is_corr;
static bool     mac_clean_pending;    // residual CapsLock cleanup pulse pending / 잔류 캡스락 정리 펄스 대기 여부
static bool     mac_tx_is_clean;      // current pulse in flight is a cleanup pulse / 현재 송신 중인 펄스가 정리 펄스인지 여부

static uint8_t  mac_hg_mode;
static uint32_t mac_hg_press_time;
static bool     mac_hg_b_restore;
static bool     mac_hg_tap_valid;
static uint16_t mac_hg_last_tap;
static keypos_t mac_hg_keypos;

static bool     mac_wait_keys;        // delay keys until hold-typing switch finishes (up + 100 ms) / 누른 채 치기 전환 완료(뗌 + 100ms)까지 키 대기
static bool     mac_led_check_armed;
static uint32_t mac_led_check_time;
static bool     mac_led_check_was_toggle;
static bool     mac_caps_clean_armed;
static uint32_t mac_caps_clean_time;
static bool     mac_caps_intentional; // CapsLock was turned on intentionally via >= 440 ms hold / 의도한 C(440ms 이상)로 켠 캡스락 여부

static bool hangul_is_mac(void) {
    return get_highest_layer(default_layer_state) == LAYER_MAC;
}

static bool mac_desired_korean(void) {
    if (mac_hg_mode == HG_MAC_B) return false;
    if (mac_hg_mode == HG_MAC_PENDING && hg_was_korean) return false;
    return hg_is_korean;
}

static void mac_planned_state(bool *plan_k, bool *plan_c) {
    bool    k       = mac_korean;
    bool    c       = mac_caps;
    uint8_t pending = mac_pulse_q + mac_corr_pulse_q + (mac_tx_phase == MAC_TX_PULSE_DOWN ? 1 : 0);
    for (uint8_t i = 0; i < pending; i++) {
        if (c) {
            c = false;
        } else {
            k = !k;
        }
    }
    *plan_k = k;
    *plan_c = c;
}

static uint8_t mac_sync_to(bool want_korean, bool is_corr) {
    bool plan_k, plan_c;
    mac_planned_state(&plan_k, &plan_c);
    uint8_t added = 0;
    if (plan_c) {
        added++;
        plan_c = false;
    }
    if (plan_k != want_korean) {
        added++;
    }
    if (is_corr) {
        mac_corr_pulse_q += added;
    } else {
        mac_pulse_q += added;
    }
    return added;
}

static bool mac_gap_ready(void) {
    if (!mac_last_up_valid) return true;
    return timer_elapsed32(mac_last_up_time) >= HANGUL_MAC_GAP_MS;
}

static bool mac_apply_up_to_model(uint32_t held_ms, bool intentional_c) {
    if (mac_caps) {
        mac_caps = false;
        return false;
    } else if (intentional_c && held_ms >= HANGUL_MAC_CAPS_THRESH_MS) {
        mac_caps   = true;
        mac_korean = false;
        return false;
    } else {
        mac_korean = !mac_korean;
        return true;
    }
}

// 호스트 CapsLock LED 기반 보정·잔류 캡스락 정리는 무선(BLE·2.4G) 전용이다.
// 유선 USB는 패킷 뭉침이 없고 맥 USB HID LED 리포트가 펄스 직후 켜짐으로 돌아와
// 보정(+2펄스)과 정리(+1펄스)가 연쇄 발화해 4펄스 다중 전환을 일으킨다.
static bool mac_led_feedback_enabled(void) {
    return get_transport() != TRANSPORT_USB;
}

static void mac_arm_led_check(uint32_t now, bool was_toggle) {
    if (!mac_led_feedback_enabled()) return;
    if (!mac_caps) {
        mac_led_check_armed      = true;
        mac_led_check_time       = now;
        mac_led_check_was_toggle = was_toggle;
    }
}

static void mac_arm_caps_clean(uint32_t now) {
    if (!mac_led_feedback_enabled()) return;
    mac_caps_clean_armed = true;
    mac_caps_clean_time  = now;
}

static bool mac_caps_clean_should_fire(bool armed, uint32_t elapsed_ms, uint8_t tx_phase, uint8_t pulse_q, uint8_t corr_pulse_q, uint8_t q_len, bool wait_keys, bool led_check_armed, uint8_t hg_mode, bool host_caps_on, bool intentional_c) {
    if (!armed) return false;
    if (elapsed_ms < HANGUL_MAC_CAPS_CLEAN_MS) return false;
    if (tx_phase != MAC_TX_IDLE || pulse_q != 0 || corr_pulse_q != 0 || q_len != 0 || wait_keys || led_check_armed || hg_mode != HG_MAC_IDLE) {
        return false;
    }
    if (!host_caps_on) return false;
    if (intentional_c) return false;
    return true;
}

static void mac_try_cancel_redundant_pulses(void) {
    if (mac_pulse_q >= 2 && mac_corr_pulse_q == 0 && hg_q_len == 0 && !mac_wait_keys && !mac_led_check_armed && !mac_caps) {
        mac_pulse_q %= 2;
    }
}

static bool mac_switch_wait_done(void) {
    if (mac_tx_phase != MAC_TX_IDLE || mac_pulse_q > 0 || mac_corr_pulse_q > 0) return false;
    if (!mac_last_up_valid) return true;
    return timer_elapsed32(mac_last_up_time) >= HANGUL_MAC_SWITCH_WAIT_MS;
}

static bool hangul_mac_enter_b_mode(void);

static void mac_replay(void) {
    hg_replaying = true;
    while (hg_q_len && !mac_wait_keys) {
        keyevent_t e = hg_queue[hg_q_head];
        if (e.type == KEY_EVENT && e.pressed && hg_down && !hg_double_tapped) {
            bool is_hg_key = (e.key.row == mac_hg_keypos.row && e.key.col == mac_hg_keypos.col);
            if (!is_hg_key && (mac_hg_mode == HG_MAC_PENDING || mac_hg_mode == HG_MAC_C_WAIT_DOWN || mac_hg_mode == HG_MAC_C_ACTIVE)) {
                if (hangul_mac_enter_b_mode()) {
                    mac_wait_keys = true;
                    break;
                }
            }
        }
        hg_q_head = (hg_q_head + 1) % HG_QUEUE_LEN;
        hg_q_len--;
        action_exec(e);
    }
    hg_replaying = false;
}

static void mac_force_release_caps(void) {
    uint32_t now = timer_read32();
    if (mac_tx_phase == MAC_TX_PULSE_DOWN || mac_tx_phase == MAC_TX_RAW_DOWN) {
        bool     is_raw  = (mac_tx_phase == MAC_TX_RAW_DOWN);
        uint32_t held_ms = is_raw ? timer_elapsed32(mac_raw_down_time) : timer_elapsed32(mac_tx_timer);
        unregister_code(KC_CAPS);
        mac_apply_up_to_model(held_ms, is_raw);
        mac_tx_phase        = MAC_TX_IDLE;
        mac_last_up_time    = now;
        mac_last_up_valid   = true;
        mac_tx_is_corr      = false;
        mac_tx_is_clean     = false;
        mac_led_check_armed = false;
    }
    mac_pulse_q          = 0;
    mac_corr_pulse_q     = 0;
    mac_clean_pending    = false;
    mac_tx_is_clean      = false;
    mac_caps_clean_armed = false;
    mac_caps_intentional = false;
    mac_hg_mode          = HG_MAC_IDLE;
    hg_down          = false;
    mac_hg_b_restore = false;
    hg_typing        = false;
    hg_double_tapped = false;
    hg_is_korean     = mac_korean;
    if (mac_wait_keys) {
        mac_wait_keys = false;
        mac_replay();
    }
}

static void hangul_mac_step(void) {
    // Release any held CapsLock immediately when leaving macOS layer or losing wireless link.
    // 맥 레이어 이탈·무선 연결 끊김 시 매달린 CapsLock 눌림을 즉시 해제한다.
    if (!hangul_is_mac()) {
        if (mac_tx_phase != MAC_TX_IDLE || mac_hg_mode != HG_MAC_IDLE) {
            mac_force_release_caps();
        }
        return;
    }
    if (get_transport() != TRANSPORT_USB && *md_getp_state() != MD_STATE_CONNECTED) {
        if (mac_tx_phase != MAC_TX_IDLE || mac_hg_mode != HG_MAC_IDLE) {
            mac_force_release_caps();
        }
        return;
    }

    uint32_t now = timer_read32();

    // 1. Clear last_up_valid once both the 220 ms gap and LED check are done. / 220ms 간격·LED 확인 모두 지난 뒤 last_up_valid 해제.
    if (mac_last_up_valid && mac_tx_phase == MAC_TX_IDLE && timer_elapsed32(mac_last_up_time) >= HANGUL_MAC_GAP_MS && !mac_led_check_armed) {
        mac_last_up_valid = false;
    }

    // 2. Host CapsLock LED feedback check at pulse up + 150 ms (max 1 per sequence). / 펄스 뗌 + 150ms 호스트 CapsLock LED 피드백 보정(시퀀스당 최대 1회).
    if (mac_led_check_armed && mac_tx_phase == MAC_TX_IDLE && timer_elapsed32(mac_led_check_time) >= HANGUL_MAC_LED_CHECK_MS) {
        mac_led_check_armed = false;
        if (mac_led_feedback_enabled() && !mac_caps && host_keyboard_led_state().caps_lock) {
            if (mac_led_check_was_toggle) {
                mac_korean = !mac_korean;
            }
            mac_caps = true;
            mac_sync_to(mac_desired_korean(), true);
        }
    }

    // 3. Enter raw CapsLock pass-through after holding alone >= 220 ms. / 다른 키 없이 220ms 이상 누르면 CapsLock 원신호 전달 진입.
    if (mac_hg_mode == HG_MAC_PENDING && timer_elapsed32(mac_hg_press_time) >= HANGUL_MAC_HOLD_THRESH_MS) {
        mac_hg_mode = HG_MAC_C_WAIT_DOWN;
    }

    // 4. Cancel redundant pulse pairs when safe. / 안전한 경우에만 대기 중인 펄스 쌍 상쇄.
    mac_try_cancel_redundant_pulses();

    // 4.5. Clean up residual CapsLock 500 ms after the last Han/Eng activity (max 1 per burst).
    // 마지막 한/영 활동 후 500ms 경과 시 잔류 캡스락 정리(묶음당 최대 1회).
    if (mac_caps_clean_armed && timer_elapsed32(mac_caps_clean_time) >= HANGUL_MAC_CAPS_CLEAN_MS && mac_tx_phase == MAC_TX_IDLE && mac_pulse_q == 0 && mac_corr_pulse_q == 0 && hg_q_len == 0 && !mac_wait_keys && !mac_led_check_armed && mac_hg_mode == HG_MAC_IDLE) {
        bool fire = mac_led_feedback_enabled() && mac_caps_clean_should_fire(mac_caps_clean_armed, timer_elapsed32(mac_caps_clean_time), mac_tx_phase, mac_pulse_q, mac_corr_pulse_q, hg_q_len, mac_wait_keys, mac_led_check_armed, mac_hg_mode, host_keyboard_led_state().caps_lock, mac_caps_intentional);
        mac_caps_clean_armed = false;
        if (fire) {
            mac_caps = true;
            mac_corr_pulse_q++;
            mac_clean_pending = true;
        }
    }

    // 5. CapsLock transmitter (guarantees every up-to-down gap >= 220 ms). / CapsLock 송신기(모든 뗌→누름 간격 220ms 이상 보장).
    if (mac_tx_phase == MAC_TX_PULSE_DOWN) {
        if (timer_elapsed32(mac_tx_timer) >= HANGUL_MAC_HOLD_MS) {
            bool was_corr  = mac_tx_is_corr;
            bool was_clean = mac_tx_is_clean;
            unregister_code(KC_CAPS);
            bool toggled;
            if (was_clean) {
                mac_caps = false;
                toggled  = false;
            } else {
                toggled = mac_apply_up_to_model(HANGUL_MAC_HOLD_MS, false);
            }
            mac_tx_phase      = MAC_TX_IDLE;
            mac_last_up_time  = now;
            mac_last_up_valid = true;
            mac_tx_is_corr    = false;
            mac_tx_is_clean   = false;
            if (!was_corr && !was_clean) {
                mac_arm_led_check(now, toggled);
            }
            if (!was_clean) {
                mac_arm_caps_clean(now);
            }
        }
    } else if (mac_tx_phase == MAC_TX_IDLE) {
        if (mac_corr_pulse_q > 0 || mac_pulse_q > 0) {
            if (mac_gap_ready()) {
                if (mac_corr_pulse_q > 0) {
                    mac_corr_pulse_q--;
                    mac_tx_is_corr = true;
                    if (mac_clean_pending) {
                        mac_clean_pending = false;
                        mac_tx_is_clean   = true;
                    } else {
                        mac_tx_is_clean = false;
                    }
                } else {
                    mac_pulse_q--;
                    mac_tx_is_corr  = false;
                    mac_tx_is_clean = false;
                }
                register_code(KC_CAPS);
                mac_tx_phase = MAC_TX_PULSE_DOWN;
                mac_tx_timer = now;
            }
        } else if (mac_hg_mode == HG_MAC_C_WAIT_DOWN) {
            if (mac_gap_ready()) {
                register_code(KC_CAPS);
                mac_tx_phase      = MAC_TX_RAW_DOWN;
                mac_raw_down_time = now;
                mac_hg_mode       = HG_MAC_C_ACTIVE;
            }
        }
    }

    // 6. Replay queued keys once hold-typing switch wait (up + 100 ms) is done. / 누른 채 치기 전환 대기(뗌 + 100ms) 완료 시 지연 키 순서대로 재생.
    if (mac_wait_keys && mac_switch_wait_done()) {
        mac_wait_keys = false;
        mac_replay();
    }
}

static void hangul_mac_finish_wait_now(void) {
    while (mac_wait_keys) {
        hangul_mac_step();
        if (get_transport() != TRANSPORT_USB) wireless_wait_md_free();
        wait_ms(1);
    }
}

static bool hangul_mac_enter_b_mode(void) {
    uint32_t now           = timer_read32();
    bool     was_c_active  = false;
    bool     just_switched = false;
    if (mac_hg_mode == HG_MAC_C_ACTIVE && mac_tx_phase == MAC_TX_RAW_DOWN) {
        was_c_active     = true;
        uint32_t held_ms = timer_elapsed32(mac_raw_down_time);
        unregister_code(KC_CAPS);
        bool toggled      = mac_apply_up_to_model(held_ms, true);
        mac_tx_phase      = MAC_TX_IDLE;
        mac_last_up_time  = now;
        mac_last_up_valid = true;
        mac_arm_caps_clean(now);
        if (toggled) {
            just_switched = true;
        }
    }

    mac_hg_mode      = HG_MAC_B;
    mac_hg_b_restore = hg_was_korean;
    hg_typing        = true;

    if (!hg_was_korean && !was_c_active) {
        return false;
    }

    uint8_t added = mac_sync_to(false, false);
    if (added > 0) {
        hangul_mac_step();
        return true;
    }
    if (just_switched || !mac_switch_wait_done()) {
        return true;
    }
    return false;
}

static void hangul_mac_record(keyrecord_t *record) {
    uint32_t now = timer_read32();
    if (record->event.pressed) {
        mac_caps_intentional = false;
        hg_down              = true;
        hg_typing        = false;
        hg_double_tapped = false;
        mac_hg_keypos    = record->event.key;
        // Double-tap within 350 ms of a tap: force Korean (add 1 pulse and align tracked + model to Korean).
        // 톡 뒤 350ms 안에 다시 누르면 더블탭: 「지금 맥은 한글」 선언 -> 펄스 1개 추가 + 추적·모델 한글 강제.
        if (mac_hg_tap_valid && TIMER_DIFF_16(record->event.time, mac_hg_last_tap) <= HANGUL_MAC_DOUBLE_TAP_MS) {
            mac_hg_tap_valid = false;
            hg_double_tapped = true;
            hg_is_korean     = true;
            mac_hg_mode      = HG_MAC_IDLE;
            mac_pulse_q++;
            uint8_t pending = mac_pulse_q + mac_corr_pulse_q + (mac_tx_phase == MAC_TX_PULSE_DOWN ? 1 : 0);
            uint8_t toggles = pending - (mac_caps ? 1 : 0);
            mac_korean      = ((toggles % 2) == 0);
            hangul_mac_step();
            return;
        }
        mac_hg_press_time = now;
        mac_hg_tap_valid  = false;
        hg_was_korean     = hg_is_korean;
        mac_hg_mode       = HG_MAC_PENDING;
        if (hg_was_korean) {
            // In Korean state, enqueue 1 pulse to English immediately on press. / 한글 상태에서는 누르는 순간 즉시 영문 전환 펄스 1개.
            mac_sync_to(false, false);
            hangul_mac_step();
        }
    } else {
        hg_down = false;
        if (hg_double_tapped) {
            hg_double_tapped = false;
            hg_typing        = false;
            highlight_flash();
            return;
        }
        if (mac_hg_mode == HG_MAC_B) {
            mac_hg_mode      = HG_MAC_IDLE;
            mac_hg_tap_valid = false;
            hg_typing        = false;
            if (mac_hg_b_restore) {
                hg_is_korean = true;
                mac_sync_to(true, false);
                hangul_mac_step();
            } else {
                hg_is_korean = false;
            }
            mac_hg_b_restore = false;
        } else if (mac_hg_mode == HG_MAC_C_ACTIVE) {
            mac_hg_mode      = HG_MAC_IDLE;
            mac_hg_tap_valid = false;
            hg_typing        = false;
            if (mac_tx_phase == MAC_TX_RAW_DOWN) {
                uint32_t held_ms = timer_elapsed32(mac_raw_down_time);
                unregister_code(KC_CAPS);
                bool toggled         = mac_apply_up_to_model(held_ms, true);
                mac_caps_intentional = mac_caps;
                mac_tx_phase         = MAC_TX_IDLE;
                mac_last_up_time     = now;
                mac_last_up_valid    = true;
                mac_arm_caps_clean(now);
                hg_is_korean = mac_korean;
                if (toggled) {
                    highlight_flash();
                }
            }
        } else if (mac_hg_mode == HG_MAC_PENDING || mac_hg_mode == HG_MAC_C_WAIT_DOWN) {
            // Tap: Korean start already sent a pulse on press (0 extra); English start sends 1 pulse.
            // 톡: 한글 시작이면 누를 때 이미 펄스를 보냈으므로 추가 0, 영문 시작이면 펄스 1개.
            mac_hg_mode      = HG_MAC_IDLE;
            hg_typing        = false;
            hg_is_korean     = !hg_was_korean;
            mac_sync_to(hg_is_korean, false);
            hangul_mac_step();
            mac_hg_tap_valid = true;
            mac_hg_last_tap  = record->event.time;
            highlight_flash();
        }
    }
}

void wireless_devs_change_user(uint8_t old_devs, uint8_t new_devs, bool reset) {
    (void)old_devs;
    (void)new_devs;
    (void)reset;
    mac_force_release_caps();
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    if (get_highest_layer(state) != LAYER_MAC) {
        mac_force_release_caps();
    }
    return state;
}

static void hangul_record(keyrecord_t *record) {
    if (hangul_is_mac()) {
        hangul_mac_record(record);
        return;
    }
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
    hangul_mac_step();
    hangul_step();
    if (!hangul_busy() && !mac_wait_keys && hg_q_len) hangul_replay();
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
    if (hangul_is_mac()) {
        if (mac_wait_keys || hg_q_len) {
            if (hg_q_len == HG_QUEUE_LEN) {
                while (hg_q_len || mac_wait_keys) {
                    hangul_mac_finish_wait_now();
                    mac_replay();
                }
                return true;
            }
            hg_queue[(hg_q_head + hg_q_len) % HG_QUEUE_LEN] = record->event;
            hg_q_len++;
            return false;
        }
        bool is_hg_key = (keycode == HANGUL) || (hg_down && record->event.key.row == mac_hg_keypos.row && record->event.key.col == mac_hg_keypos.col);
        if (record->event.pressed && !is_hg_key && hg_down && !hg_double_tapped) {
            if (mac_hg_mode == HG_MAC_PENDING || mac_hg_mode == HG_MAC_C_WAIT_DOWN || mac_hg_mode == HG_MAC_C_ACTIVE) {
                if (hangul_mac_enter_b_mode()) {
                    mac_wait_keys = true;
                    hg_queue[(hg_q_head + hg_q_len) % HG_QUEUE_LEN] = record->event;
                    hg_q_len++;
                    return false;
                }
            }
        }
    } else if (hangul_busy() || hg_q_len) {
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
