// SPDX-License-Identifier: GPL-2.0-or-later
// Lily58 Pro R2G, 135 x 240 portrait. No key remapping or EEPROM writes.
#include "quantum.h"
#include "util.h"
#include "key_guide.h"
#include "../display_lcd.h"

enum { GUIDE_WIDTH = 135, GUIDE_HEIGHT = 240 };
enum { BASE_PAGE = 0, NAV_PAGE = 1, FN_PAGE = 2, LOCK_PAGE = 3 };

typedef struct {
    uint8_t h, s, v;
} ink_t;

static const ink_t black  = {0, 0, 0};
static const ink_t white  = {0, 0, 244};
static const ink_t aqua   = {129, 210, 237};
static const ink_t alert  = {5, 220, 255};
static const ink_t panel  = {144, 146, 56};
static const ink_t muted  = {140, 56, 170};

static void box(int x, int y, int w, int h, ink_t c) {
    qp_rect(surface, x, y, x + w - 1, y + h - 1, c.h, c.s, c.v, true);
}

static void label(int x, int y, int w, painter_font_handle_t font, const char *text, ink_t fg, ink_t bg) {
    int width = qp_textwidth(font, text);
    if (width <= 0 || width > w) {
        text  = "?";
        width = qp_textwidth(font, text);
        if (width <= 0 || width > w) {
            return;
        }
    }
    qp_drawtext_recolor(surface, x + (w - width) / 2, y, font, text, fg.h, fg.s, fg.v, bg.h, bg.s, bg.v);
}

static void layer_title(const char *name) {
    box(4, 59, 15, 2, aqua);
    box(116, 59, 15, 2, aqua);
    label(20, 51, 95, pixellari_18, name, aqua, black);
}

// Keep Caps Lock in the same place while the layer guide changes below it.
static void indicator(int x, int y, int width, const char *text, ink_t fg, ink_t bg) {
    const int height = 41;
    box(x, y, width, height, bg);
    label(x, y + (height - pixellari_24->line_height) / 2, width, pixellari_24, text, fg, bg);
}

static void draw_caps(bool caps) {
    indicator(4, 4, 127, caps ? "CAPS ON" : "CAPS OFF", caps ? black : white, caps ? alert : panel);
}

static void modifier(int x, int y, const char *name, bool held) {
    indicator(x, y, 61, name, held ? black : muted, held ? aqua : panel);
}

static void draw_modifiers(uint8_t mods) {
    modifier(4,   52, "Ctrl",  mods & MOD_MASK_CTRL);
    modifier(70,  52, "Shift", mods & MOD_MASK_SHIFT);
    modifier(4,  100, "Alt",   mods & MOD_MASK_ALT);
    modifier(70, 100, "Win",   mods & MOD_MASK_GUI);
}

// Physical matrix only. Latch taps between frames without retaining text or keycodes.
_Static_assert(MATRIX_ROWS == 10 && MATRIX_COLS == 6, "Expected Lily58 R2G matrix");
static matrix_row_t seen[MATRIX_ROWS];

void housekeeping_task_user(void) {
    if (!is_keyboard_master()) {
        return;
    }
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        seen[row] |= matrix_get_row(row);
    }
}

// Column zero is the innermost switch on the left and outermost on the right.
// Use offsets from the outside edge so both halves share the same geometry.
static void draw_mini_key(uint8_t row, uint8_t col, uint8_t intensity) {
    static const uint8_t stagger[] = {6, 5, 2, 0, 2, 3};
    static const uint8_t extra_x[] = {54, 25, 33, 42, 54, 54};
    static const uint8_t extra_y[] = {180, 215, 215, 216, 216, 198};
    const bool right = row >= 5;
    const uint8_t index = right ? col : 5 - col;
    const uint8_t local_row = row % 5;
    const bool extra = local_row == 4;
    const bool encoder = extra && index == 0;
    const int x_offset = extra ? extra_x[index] : 4 + (index * 84 + 5) / 10;
    const int x = right ? GUIDE_WIDTH - 7 - x_offset : x_offset;
    const int y = extra ? extra_y[index] : 165 + local_row * 12 + stagger[index];
    const int h = encoder ? 7 : 10;
    const int corner = encoder ? 2 : 1;
    const ink_t outline = {144, 100, 110};
    ink_t colour = intensity ? aqua : outline;
    if (intensity) {
        colour.v = 42 + 39 * intensity;
    }
    box(x + corner, y, 7 - 2 * corner, h, colour);
    box(x, y + corner, 7, h - 2 * corner, colour);
    if (!intensity) {
        box(x + 1, y + 1, 5, h - 2, panel);
    }
}

static void draw_mini_keyboard(bool force) {
    static uint8_t glow[MATRIX_ROWS][MATRIX_COLS];
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        const matrix_row_t active = seen[row] | matrix_get_row(row);
        seen[row] = 0;
        for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
            const uint8_t previous = glow[row][col];
            // Five 30 ms frames of afterglow. Clear old trails on a page change.
            const uint8_t next = (active & (1u << col)) ? 5 : (!force && previous ? previous - 1 : 0);
            if (force || next != previous) {
                draw_mini_key(row, col, next);
                glow[row][col] = next;
            }
        }
    }
}

// These are physical QWERTY positions in the R2G matrix, not positions in
// the file's LAYOUT() argument list. Read the assigned key when entering a page.
typedef struct {
    const char *legend;
    uint8_t row, col;
} guide_key_t;

static const guide_key_t nav_top[]    = {{"Q", 1, 4}, {"W", 1, 3}, {"E", 1, 2}};
static const guide_key_t nav_bottom[] = {{"A", 2, 4}, {"S", 2, 3}, {"D", 2, 2}};
static const guide_key_t arrows[]     = {{"I", 6, 3}, {"J", 7, 4}, {"K", 7, 3}, {"L", 7, 2}};
static const guide_key_t fn_samples[] = {{"Esc", 0, 5}, {"5", 0, 0}, {"Bksp", 5, 0}};
static const guide_key_t symbols[]    = {{"N", 8, 5}, {"M", 8, 4}, {",", 8, 3}, {".", 8, 2}, {"/", 8, 1}};

static uint16_t assigned_key(uint8_t layer, uint8_t row, uint8_t col) {
    return keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
}

static const char *short_name(uint16_t kc) {
    static const char *const fn[] = {"F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12"};
    if (kc >= KC_F1 && kc <= KC_F12) {
        return fn[kc - KC_F1];
    }
    switch (kc) {
        case KC_INS:  return "Ins";
        case KC_HOME: return "Home";
        case KC_PGUP: return "PgUp";
        case KC_DEL:  return "Del";
        case KC_END:  return "End";
        case KC_PGDN: return "PgDn";
        case KC_CAPS: return "Caps Lock";
        case KC_MINS: return "-";
        case KC_EQL:  return "=";
        case KC_LBRC: return "[";
        case KC_RBRC: return "]";
        case QK_MACRO_0: return "M0";
        case KC_TRNS: return "...";
        case KC_NO:   return "";
        default:      return "?";
    }
}

// Pixellari has no Unicode arrows. Draw three strokes in the key's column.
static void arrow(int x, int y, uint16_t kc) {
    int dx = (kc == KC_RGHT) - (kc == KC_LEFT);
    int dy = (kc == KC_DOWN) - (kc == KC_UP);
    int tx = x + dx * 6;
    int ty = y + dy * 6;
    qp_line(surface, x - dx * 6, y - dy * 6, tx, ty, white.h, white.s, white.v);
    for (int side = -1; side <= 1; side += 2) {
        qp_line(surface, tx, ty, x + dx + side * dy * 5, y + dy + side * dx * 5, white.h, white.s, white.v);
    }
}

static int column_edge(uint8_t page, int count, int column) {
    // Give Home and PgUp a little extra room on the two navigation rows.
    if (page == NAV_PAGE && count == 3) {
        static const uint8_t edges[] = {0, 37, 86, GUIDE_WIDTH};
        return edges[column];
    }
    return column * GUIDE_WIDTH / count;
}

static void guide_row(uint8_t page, int y, const guide_key_t *keys, int count) {
    for (int i = 0; i < count; ++i) {
        int x = column_edge(page, count, i);
        int w = column_edge(page, count, i + 1) - x;
        uint16_t kc = assigned_key(page, keys[i].row, keys[i].col);
        box(x + 2, y, w - 4, 23, panel);
        label(x + 2, y + 2, w - 4, pixellari_18, keys[i].legend, aqua, panel);
        if (kc == KC_UP || kc == KC_DOWN || kc == KC_LEFT || kc == KC_RGHT) {
            arrow(x + w / 2, y + 36, kc);
        } else if (kc != KC_NO) {
            label(x, y + 27, w, pixellari_18, short_name(kc), white, black);
        }
    }
}

static void draw_page(uint8_t page) {
    switch (page) {
        case BASE_PAGE:
            box(4, 152, 127, 1, panel);
            break;
        case NAV_PAGE:
            layer_title("NAV");
            guide_row(page,  75, nav_top,    ARRAY_SIZE(nav_top));
            guide_row(page, 131, nav_bottom, ARRAY_SIZE(nav_bottom));
            guide_row(page, 187, arrows,     ARRAY_SIZE(arrows));
            break;
        case FN_PAGE:
            layer_title("F-KEYS");
            guide_row(page,  75, fn_samples, ARRAY_SIZE(fn_samples));
            guide_row(page, 131, symbols,    ARRAY_SIZE(symbols));
            guide_row(page, 187, arrows,     ARRAY_SIZE(arrows));
            break;
        case LOCK_PAGE: {
            layer_title("LOCKS");
            uint16_t kc = assigned_key(page, 2, 5);
            box(4, 91, 127, 39, panel);
            label(4, 98, 127, pixellari_24, "Left Shift", aqua, panel);
            arrow(67, 149, KC_DOWN);
            label(0, 166, GUIDE_WIDTH, pixellari_24, kc == KC_NO ? "Unbound" : short_name(kc), white, black);
            if (kc == KC_CAPS) {
                label(0, 208, GUIDE_WIDTH, pixellari_18, "Tap to toggle", muted, black);
            }
            break;
        }
        default:
            label(0, 133, GUIDE_WIDTH, pixellari_18, "Custom layer", white, black);
            break;
    }
}

void rwl58_draw_key_guide(bool force) {
    static bool    ready, last_caps;
    static uint8_t last_page, last_mods;
    if (!surface || !pixellari_18 || !pixellari_24) {
        return;
    }

    uint8_t page   = get_highest_layer(layer_state | default_layer_state);
    bool    caps   = host_keyboard_led_state().caps_lock;
    uint8_t mods   = get_mods();
    bool    redraw = force || !ready || page != last_page;
    if (redraw) {
        box(0, 0, GUIDE_WIDTH, GUIDE_HEIGHT, black);
        draw_page(page);
    }
    if (redraw || caps != last_caps) {
        draw_caps(caps);
    }
    if (page == BASE_PAGE && (redraw || mods != last_mods)) {
        draw_modifiers(mods);
    }

    if (page == BASE_PAGE) {
        draw_mini_keyboard(redraw);
    } else {
        // Layer guides own this space. Do not replay their keys on return.
        for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
            seen[row] = 0;
        }
    }

    ready     = true;
    last_page = page;
    last_caps = caps;
    last_mods = mods;
}
