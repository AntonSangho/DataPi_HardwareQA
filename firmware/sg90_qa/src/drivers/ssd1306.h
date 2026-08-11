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
void ssd1306_update(void);

#endif
