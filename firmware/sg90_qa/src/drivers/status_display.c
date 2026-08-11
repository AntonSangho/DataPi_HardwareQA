#include "status_display.h"
#include "ssd1306.h"
#include "korean_text.h"

#define GLYPH_HEIGHT 16

static void show_centered(const char *utf8_str) {
    int w = korean_text_width(utf8_str);
    int x = (OLED_WIDTH - w) / 2;
    int y = (OLED_HEIGHT - GLYPH_HEIGHT) / 2;

    ssd1306_clear();
    korean_text_draw(x, y, utf8_str);
    ssd1306_update();
}

void status_display_show_ready(void) {
    show_centered("테스트 준비");
}

void status_display_show_done(void) {
    show_centered("테스트 종료");
}
