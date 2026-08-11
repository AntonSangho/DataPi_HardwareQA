#include "neopixel.h"
#include "hardware/pio.h"
#include "neopixel.pio.h"

#define NEOPIXEL_FREQ_HZ 800000

static PIO pio_inst = pio0;
static uint sm;

static inline uint32_t grb_u32(uint8_t r, uint8_t g, uint8_t b) {
    return ((uint32_t)g << 24) | ((uint32_t)r << 16) | ((uint32_t)b << 8);
}

void neopixel_init(void) {
    uint offset = pio_add_program(pio_inst, &neopixel_program);
    sm = pio_claim_unused_sm(pio_inst, true);
    neopixel_program_init(pio_inst, sm, offset, NEOPIXEL_PIN, NEOPIXEL_FREQ_HZ, false);
}

void neopixel_set_rgb(uint8_t r, uint8_t g, uint8_t b) {
    pio_sm_put_blocking(pio_inst, sm, grb_u32(r, g, b));
}

void neopixel_off(void) {
    neopixel_set_rgb(0, 0, 0);
}
