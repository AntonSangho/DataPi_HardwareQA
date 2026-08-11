#ifndef NEOPIXEL_H
#define NEOPIXEL_H

#include <stdint.h>

#define NEOPIXEL_PIN 21

void neopixel_init(void);
void neopixel_set_rgb(uint8_t r, uint8_t g, uint8_t b);
void neopixel_off(void);

#endif
