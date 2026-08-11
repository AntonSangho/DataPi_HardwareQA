#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>
#include <stdbool.h>

#define OLED_I2C_PORT i2c0
#define OLED_SDA_PIN  4
#define OLED_SCL_PIN  5
#define OLED_I2C_ADDR 0x3C

#define OLED_WIDTH  128
#define OLED_HEIGHT 64

// Returns false if the display did not ACK on the bus (not installed).
bool ssd1306_init(void);

void ssd1306_clear(void);
void ssd1306_fill_rect(int x, int y, int w, int h, bool on);

// Replaces the whole framebuffer with a pre-packed full-screen bitmap
// (OLED_WIDTH * (OLED_HEIGHT/8) bytes, page-addressed, matching the
// on-wire SSD1306 format - see tools/gen_status_bitmaps.py).
void ssd1306_draw_full_bitmap(const uint8_t *data);

// Blits a row-major, MSB-first raster glyph (e.g. the 16x16 Hangul / 8x16
// ASCII font tables in drivers/hangul) at (x, y). bytes_per_row is the
// number of bytes needed to cover the glyph's pixel width (2 for a 16px
// wide glyph, 1 for 8px wide).
void ssd1306_draw_glyph(int x, int y, const uint8_t *rows, int width, int height, int bytes_per_row);

void ssd1306_update(void);

#endif
