QUANTUM_PAINTER_DRIVERS += st7789_spi
QUANTUM_PAINTER_DRIVERS += surface

SRC += keyboards/mechboards/common/split_matrix_add_enc.c

ifeq ($(strip $(KEYMAP)),vial)
    OPT_DEFS += -DRWL58_KEY_GUIDE_ENABLE
    SRC += keyboards/mechboards/common/rob_display/key_guide.c
    SRC += keyboards/mechboards/common/rob_display/dashboard.c
endif

RAW_ENABLE = yes