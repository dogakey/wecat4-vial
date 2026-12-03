VIA_ENABLE     = yes
VIAL_ENABLE    = yes
VIALRGB_ENABLE = yes
DEBOUNCE_TYPE  = sym_eager_pk
TAP_DANCE_ENABLE    = yes
COMBO_ENABLE        = yes
KEY_OVERRIDE_ENABLE = yes
CAPS_WORD_ENABLE    = yes

# Vendor wireless module; wireless_glue.c keeps it out of sleep while on USB.
# 제조사 무선 모듈 연동. USB 연결 중 절전 억제는 wireless_glue.c 에서 한다.
include keyboards/gats/wecat4/wireless/wireless.mk
SRC += wireless_glue.c highlight.c thumb.c
LDFLAGS += -Wl,--wrap=ws2812_flush

