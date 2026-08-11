#ifndef KOREAN_TEXT_H
#define KOREAN_TEXT_H

// Draws a UTF-8 string (Korean syllables + ASCII) onto the OLED framebuffer
// using the ported hangul/ 16x16 font engine. Does not call ssd1306_update()
// - caller flushes once after drawing everything it needs for the frame.
void korean_text_draw(int x, int y, const char *utf8_str);

// Pixel width the string would occupy if drawn (16px per Hangul syllable,
// 8px per ASCII char) - useful for centering.
int korean_text_width(const char *utf8_str);

#endif
