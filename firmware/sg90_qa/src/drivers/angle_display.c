#include "angle_display.h"
#include "ssd1306.h"

// Standard 7-segment lookup: bit0=a(top) bit1=b(upper-right) bit2=c(lower-right)
// bit3=d(bottom) bit4=e(lower-left) bit5=f(upper-left) bit6=g(middle)
static const uint8_t digit_segments[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F,
};

#define DIGIT_W 32
#define DIGIT_H 56
#define SEG_T   6
#define DIGIT_GAP 8
#define NUM_DIGITS 3

static bool oled_present = false;

static void draw_digit(int x0, int y0, uint8_t digit) {
    if (digit > 9) return;
    uint8_t seg = digit_segments[digit];
    int half = DIGIT_H / 2;
    int vseg_h = half - SEG_T - SEG_T / 2;

    if (seg & 0x01) ssd1306_fill_rect(x0 + SEG_T, y0, DIGIT_W - 2 * SEG_T, SEG_T, true);                        // a
    if (seg & 0x02) ssd1306_fill_rect(x0 + DIGIT_W - SEG_T, y0 + SEG_T, SEG_T, vseg_h, true);                   // b
    if (seg & 0x04) ssd1306_fill_rect(x0 + DIGIT_W - SEG_T, y0 + half + SEG_T / 2, SEG_T, vseg_h, true);        // c
    if (seg & 0x08) ssd1306_fill_rect(x0 + SEG_T, y0 + DIGIT_H - SEG_T, DIGIT_W - 2 * SEG_T, SEG_T, true);      // d
    if (seg & 0x10) ssd1306_fill_rect(x0, y0 + half + SEG_T / 2, SEG_T, vseg_h, true);                          // e
    if (seg & 0x20) ssd1306_fill_rect(x0, y0 + SEG_T, SEG_T, vseg_h, true);                                     // f
    if (seg & 0x40) ssd1306_fill_rect(x0 + SEG_T, y0 + half - SEG_T / 2, DIGIT_W - 2 * SEG_T, SEG_T, true);     // g
}

bool angle_display_init(void) {
    oled_present = ssd1306_init();
    return oled_present;
}

void angle_display_show(uint16_t angle_deg) {
    if (!oled_present) return;
    if (angle_deg > 999) angle_deg = 999;

    uint8_t d[NUM_DIGITS];
    d[0] = (angle_deg / 100) % 10;
    d[1] = (angle_deg / 10) % 10;
    d[2] = angle_deg % 10;

    int total_w = NUM_DIGITS * DIGIT_W + (NUM_DIGITS - 1) * DIGIT_GAP;
    int x0 = (OLED_WIDTH - total_w) / 2;
    int y0 = (OLED_HEIGHT - DIGIT_H) / 2;

    ssd1306_clear();
    for (int i = 0; i < NUM_DIGITS; i++) {
        draw_digit(x0 + i * (DIGIT_W + DIGIT_GAP), y0, d[i]);
    }
    ssd1306_update();
}
