// SPDX-License-Identifier: GPL-2.0-or-later
// RWL58 status page: runs on the half without USB, using QMK's synced state.
#include "quantum.h"
#include "dashboard.h"
#include "../display_lcd.h"
#include <printf.h>
#include <string.h>

typedef struct {
    uint8_t h, s, v;
} dashboard_colour_t;

static const dashboard_colour_t black = {0, 0, 0};
static const dashboard_colour_t white = {0, 0, 244};
static const dashboard_colour_t aqua  = {129, 210, 237};
static const dashboard_colour_t panel = {144, 146, 56};
static const dashboard_colour_t muted = {140, 56, 180};
static const dashboard_colour_t shade = {129, 221, 65};

static void fill_box(int x, int y, int w, int h, dashboard_colour_t c) {
    qp_rect(surface, x, y, x + w - 1, y + h - 1, c.h, c.s, c.v, true);
}

static void centred(int cx, int cy, painter_font_handle_t font, const char *str, dashboard_colour_t fg, dashboard_colour_t bg) {
    qp_drawtext_recolor(surface, cx - qp_textwidth(font, str) / 2, cy - font->line_height / 2,
                        font, str, fg.h, fg.s, fg.v, bg.h, bg.s, bg.v);
}

// Pixellari24 QFF digits, rows 1..17, padded to 14 pixels (bit 0 on left).
// Three fixed-width slots fit even 255 WPM. No runtime font scaling buffer.
static const uint16_t digits[10][17] = {
    {0x3f8, 0x7fc, 0xffe, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xe0e, 0xffe, 0x7fc, 0x3f8}, // 0: open centre, no slash
    {0x1c0, 0x1c0, 0x1f0, 0x1f8, 0x1f8, 0x1f8, 0x1f8, 0x1c0, 0x1c0, 0x1c0, 0x1c0, 0x1c0, 0x1c0, 0x1c0, 0xff8, 0xff8, 0xff8}, // 1
    {0x3f0, 0x3f0, 0xffc, 0xffc, 0xf3c, 0xf00, 0xf00, 0xf00, 0xf80, 0x7c0, 0x3e0, 0x1f0, 0x1f8, 0x1fc, 0xffc, 0xffc, 0xffc}, // 2
    {0x3f0, 0x3f0, 0xffc, 0xffc, 0xf3c, 0xf00, 0xf80, 0xf80, 0x380, 0x780, 0xf80, 0xf00, 0xf18, 0xf3c, 0xffc, 0x7f8, 0x3f0}, // 3
    {0x300, 0x780, 0x7c0, 0x7e0, 0x7f0, 0x7f8, 0x7fc, 0x7be, 0x79e, 0xffe, 0xffe, 0xffe, 0xffc, 0x780, 0x780, 0x780, 0x780}, // 4
    {0x7f8, 0xffc, 0xffc, 0x7fc, 0x03c, 0x03c, 0x3fc, 0x3fc, 0xffc, 0xff8, 0xf00, 0xf00, 0xf18, 0xf3c, 0xffc, 0x7f8, 0x3f0}, // 5
    {0x3f0, 0x3f0, 0xffc, 0xffc, 0xf3c, 0x03c, 0x3fc, 0x3fc, 0xffc, 0xffc, 0xf3c, 0xf3c, 0xf3c, 0xf3c, 0xffc, 0x7f8, 0x3f0}, // 6
    {0xffc, 0xffe, 0xffe, 0xffc, 0xe00, 0xf80, 0xfc0, 0x7c0, 0x1f0, 0x1f0, 0x0f0, 0x0f0, 0x0f0, 0x0f0, 0x0f0, 0x0f0, 0x0f0}, // 7
    {0x3f0, 0x3f0, 0xffc, 0xffc, 0xf3c, 0xf3c, 0x7f8, 0x3f0, 0xffc, 0xffc, 0xf3c, 0xf3c, 0xf3c, 0xf3c, 0xffc, 0x7f8, 0x3f0}, // 8
    {0x3f0, 0x3f0, 0xffc, 0xffc, 0xf3c, 0xf3c, 0xffc, 0xffc, 0xff0, 0xff0, 0xf00, 0xf00, 0xf18, 0xf3c, 0xffc, 0x7f8, 0x3f0}, // 9
};

enum {
    DIGIT_SCALE = 2,
    DIGIT_TOP = 57,
    DIGIT_WIDTH = 14 * DIGIT_SCALE,
    DIGIT_HEIGHT = 17 * DIGIT_SCALE,
};

static void paint_digit(int left, uint8_t digit) {
    for (int y = 0; y < 17; ++y) {
        const uint16_t bits = digits[digit][y];
        for (int x = 0; x < 14;) {
            if (!(bits & (1u << x))) {
                ++x;
                continue;
            }
            int start = x;
            while (x < 14 && (bits & (1u << x))) {
                ++x;
            }
            fill_box(left + DIGIT_SCALE * start, DIGIT_TOP + DIGIT_SCALE * y,
                     DIGIT_SCALE * (x - start), DIGIT_SCALE, white);
        }
    }
}

static void paint_speed(uint8_t value) {
    // Clear only the numeral area, in RAM. The panel never sees the blank step.
    const int count = value >= 100 ? 3 : (value >= 10 ? 2 : 1);
    int x = (135 - count * DIGIT_WIDTH) / 2;
    fill_box((135 - 3 * DIGIT_WIDTH) / 2, DIGIT_TOP, 3 * DIGIT_WIDTH, DIGIT_HEIGHT, black);
    if (value >= 100) {
        paint_digit(x, value / 100);
        x += DIGIT_WIDTH;
    }
    if (value >= 10) {
        paint_digit(x, value / 10 % 10);
        x += DIGIT_WIDTH;
    }
    paint_digit(x, value % 10);
}

enum { CHART_WIDTH = 127, CHART_HEIGHT = 51, BASELINE = 172, SAMPLE_MS = 200 };
static uint8_t heights[CHART_WIDTH];

// Shift left in place. Only columns whose visible shape changes need repainting.
static bool advance_chart(uint8_t speed) {
    const uint8_t next = speed >= 150 ? CHART_HEIGHT : (speed * CHART_HEIGHT + 149) / 150;
    bool changed = false;
    for (int i = 0; i < CHART_WIDTH; ++i) {
        const uint8_t old = heights[i];
        const uint8_t h   = i + 1 < CHART_WIDTH ? heights[i + 1] : next;
        // Join each column to its right neighbour, even on abrupt stops.
        const uint8_t right = i + 2 < CHART_WIDTH ? heights[i + 2] : next;
        const uint8_t old_top = i + 1 < CHART_WIDTH && h > old ? h : old;
        const uint8_t top     = h > right ? h : right;
        if (old == h && h == right) {
            continue;
        }
        heights[i] = h;
        changed = true;
        if (old_top > top) {
            fill_box(4 + i, BASELINE - old_top, 1, old_top - top, black);
        }
        if (top) {
            const int low = h < right ? h : right;
            const int fill = low > 2 ? low - 2 : 0;
            fill_box(4 + i, BASELINE - top, 1, top - fill, aqua);
            if (fill) {
                fill_box(4 + i, BASELINE - fill, 1, fill, shade);
            }
        }
    }
    return changed;
}

bool rwl58_draw_dashboard(bool force) {
    static uint8_t  previous_layer, previous_speed, peak;
    static uint32_t last_sample;
    if (!surface || !pixellari_18 || !pixellari_24) {
        return false;
    }
    const uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    const uint8_t speed = get_current_wpm();
    bool changed = force;
    if (force) {
        fill_box(0, 0, 135, 240, black);
        centred(67, 106, pixellari_18, "WPM", aqua, black);
        fill_box(4, BASELINE, CHART_WIDTH, 1, aqua);
        memset(heights, 0, sizeof(heights));
        fill_box(4, 181, 127, 55, panel);
        centred(67, 195, pixellari_18, "Peak WPM", muted, panel);
    }

    if (force || layer != previous_layer) {
        for (int i = 0; i < 4; ++i) {
            if (!force && i != layer && i != previous_layer) {
                continue;
            }
            const int x = 4 + 32 * i;
            const char label[] = {'1' + i, 0};
            dashboard_colour_t bg = i == layer ? aqua : panel;
            fill_box(x, 4, 31, 41, bg);
            centred(x + 15, 24, pixellari_24, label, i == layer ? black : white, bg);
        }
        previous_layer = layer;
        changed = true;
    }
    if (force || speed != previous_speed) {
        paint_speed(speed);
        previous_speed = speed;
        changed = true;
    }
    if (force || speed > peak) {
        if (speed > peak) {
            peak = speed;
        }
        char number[4];
        snprintf(number, sizeof(number), "%u", (unsigned)peak);
        fill_box(4, 206, 127, 27, panel);
        centred(67, 219, pixellari_24, number, white, panel);
        changed = true;
    }
    const uint32_t now = timer_read32();
    if (force || now - last_sample >= SAMPLE_MS) {
        last_sample = now;
        changed |= advance_chart(speed);
    }
    return changed;
}
