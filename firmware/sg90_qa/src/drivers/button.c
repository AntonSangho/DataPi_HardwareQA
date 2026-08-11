#include "button.h"
#include "hardware/gpio.h"
#include "pico/time.h"

#define DEBOUNCE_MS 30
#define LONG_PRESS_MS 1000

void button_init(void) {
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);
}

static bool button_pressed(void) {
    return !gpio_get(BUTTON_PIN); // active low
}

button_result_t button_wait_for_press(uint32_t timeout_ms) {
    bool has_deadline = timeout_ms != 0;
    absolute_time_t deadline = has_deadline ? make_timeout_time_ms(timeout_ms) : at_the_end_of_time;

    // wait for press
    while (!button_pressed()) {
        if (has_deadline && time_reached(deadline)) {
            return BUTTON_RESULT_TIMEOUT;
        }
        sleep_ms(10);
    }
    sleep_ms(DEBOUNCE_MS);

    absolute_time_t press_start = get_absolute_time();

    // wait for release
    while (button_pressed()) {
        sleep_ms(10);
    }
    sleep_ms(DEBOUNCE_MS);

    int64_t held_ms = absolute_time_diff_us(press_start, get_absolute_time()) / 1000;

    if (held_ms >= LONG_PRESS_MS) {
        return BUTTON_RESULT_LONG_PRESS;
    }
    return BUTTON_RESULT_SHORT_PRESS;
}
