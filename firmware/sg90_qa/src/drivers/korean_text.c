#include <stdbool.h>
#include "korean_text.h"
#include "ssd1306.h"
#include "hangul/han.h"

#define GLYPH_HEIGHT 16
#define HANGUL_WIDTH 16
#define ASCII_WIDTH  8

void korean_text_draw(int x, int y, const char *utf8_str) {
    han_font_t f;
    const char *p = utf8_str;
    int cursor = x;

    while (true) {
        uint16_t type = hanFontLoad((char *)p, &f);
        if (type == PHAN_END_CODE || type == PHAN_NULL_CODE) {
            break;
        }

        if (type == PHAN_HANGUL_CODE) {
            ssd1306_draw_glyph(cursor, y, f.FontBuffer, HANGUL_WIDTH, GLYPH_HEIGHT, 2);
            cursor += HANGUL_WIDTH;
        } else if (type == PHAN_ENG_CODE) {
            ssd1306_draw_glyph(cursor, y, f.FontBuffer, ASCII_WIDTH, GLYPH_HEIGHT, 1);
            cursor += ASCII_WIDTH;
        }

        p += f.Size_Char;
    }
}

int korean_text_width(const char *utf8_str) {
    han_font_t f;
    const char *p = utf8_str;
    int width = 0;

    while (true) {
        uint16_t type = hanFontLoad((char *)p, &f);
        if (type == PHAN_END_CODE || type == PHAN_NULL_CODE) {
            break;
        }

        if (type == PHAN_HANGUL_CODE) {
            width += HANGUL_WIDTH;
        } else if (type == PHAN_ENG_CODE) {
            width += ASCII_WIDTH;
        }

        p += f.Size_Char;
    }

    return width;
}
