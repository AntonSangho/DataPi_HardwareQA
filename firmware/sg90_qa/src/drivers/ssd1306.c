#include "ssd1306.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"

#define OLED_PAGES (OLED_HEIGHT / 8)

static uint8_t framebuf[OLED_WIDTH * OLED_PAGES];

static bool oled_write_cmd(uint8_t cmd) {
    uint8_t buf[2] = {0x00, cmd};
    int ret = i2c_write_blocking(OLED_I2C_PORT, OLED_I2C_ADDR, buf, 2, false);
    return ret == 2;
}

bool ssd1306_init(void) {
    i2c_init(OLED_I2C_PORT, 400 * 1000);
    gpio_set_function(OLED_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(OLED_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(OLED_SDA_PIN);
    gpio_pull_up(OLED_SCL_PIN);

    uint8_t probe;
    if (i2c_read_blocking(OLED_I2C_PORT, OLED_I2C_ADDR, &probe, 1, false) < 0) {
        return false;
    }

    static const uint8_t init_cmds[] = {
        0xAE,       // display off
        0x20, 0x00, // memory addressing mode: horizontal
        0xB0,       // page start address
        0xC8,       // COM output scan direction
        0x00,       // low column address
        0x10,       // high column address
        0x40,       // start line address
        0x81, 0xFF, // contrast
        0xA1,       // segment re-map
        0xA6,       // normal display
        0xA8, OLED_HEIGHT - 1, // multiplex ratio
        0xA4,       // output follows RAM
        0xD3, 0x00, // display offset
        0xD5, 0x80, // clock divide
        0xD9, 0x22, // pre-charge period
        0xDA, 0x12, // com pins hw config
        0xDB, 0x20, // vcomh
        0x8D, 0x14, // charge pump enable
        0xAF,       // display on
    };
    for (unsigned i = 0; i < sizeof(init_cmds); i++) {
        oled_write_cmd(init_cmds[i]);
    }

    ssd1306_clear();
    ssd1306_update();
    return true;
}

void ssd1306_clear(void) {
    for (unsigned i = 0; i < sizeof(framebuf); i++) {
        framebuf[i] = 0;
    }
}

void ssd1306_fill_rect(int x, int y, int w, int h, bool on) {
    for (int yy = y; yy < y + h; yy++) {
        if (yy < 0 || yy >= OLED_HEIGHT) continue;
        int page = yy / 8;
        uint8_t mask = 1 << (yy % 8);
        for (int xx = x; xx < x + w; xx++) {
            if (xx < 0 || xx >= OLED_WIDTH) continue;
            uint8_t *cell = &framebuf[page * OLED_WIDTH + xx];
            if (on) {
                *cell |= mask;
            } else {
                *cell &= ~mask;
            }
        }
    }
}

void ssd1306_draw_full_bitmap(const uint8_t *data) {
    for (unsigned i = 0; i < sizeof(framebuf); i++) {
        framebuf[i] = data[i];
    }
}

void ssd1306_draw_glyph(int x, int y, const uint8_t *rows, int width, int height, int bytes_per_row) {
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            uint8_t byte = rows[row * bytes_per_row + (col / 8)];
            bool on = (byte >> (7 - (col % 8))) & 0x01;
            if (on) {
                ssd1306_fill_rect(x + col, y + row, 1, 1, true);
            }
        }
    }
}

void ssd1306_update(void) {
    for (int page = 0; page < OLED_PAGES; page++) {
        oled_write_cmd(0xB0 + page);
        oled_write_cmd(0x00);
        oled_write_cmd(0x10);

        uint8_t buf[OLED_WIDTH + 1];
        buf[0] = 0x40;
        for (int x = 0; x < OLED_WIDTH; x++) {
            buf[x + 1] = framebuf[page * OLED_WIDTH + x];
        }
        i2c_write_blocking(OLED_I2C_PORT, OLED_I2C_ADDR, buf, OLED_WIDTH + 1, false);
    }
}
