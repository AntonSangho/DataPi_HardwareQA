#include "buzzer.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include "hardware/clocks.h"
#include "pico/time.h"

static uint slice;
static uint chan;

void buzzer_init(void) {
    gpio_set_function(BUZZER_PIN, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(BUZZER_PIN);
    chan = pwm_gpio_to_channel(BUZZER_PIN);
    pwm_set_enabled(slice, false);
}

void buzzer_beep(uint32_t freq_hz, uint32_t duration_ms) {
    if (freq_hz == 0) {
        sleep_ms(duration_ms);
        return;
    }

    uint32_t sys_hz = clock_get_hz(clk_sys);
    uint32_t wrap = sys_hz / freq_hz;
    while (wrap > 65535) {
        wrap /= 2;
    }

    pwm_set_clkdiv(slice, 1.0f);
    pwm_set_wrap(slice, wrap - 1);
    pwm_set_chan_level(slice, chan, wrap / 2); // 50% duty
    pwm_set_enabled(slice, true);

    sleep_ms(duration_ms);

    pwm_set_enabled(slice, false);
}

void buzzer_beep_start(void) {
    buzzer_beep(1500, 80);
}

void buzzer_beep_pass(void) {
    buzzer_beep(2000, 120);
}

void buzzer_beep_fail(void) {
    buzzer_beep(400, 300);
}

void buzzer_melody_all_pass(void) {
    buzzer_beep(1500, 100);
    sleep_ms(40);
    buzzer_beep(2000, 100);
    sleep_ms(40);
    buzzer_beep(2500, 200);
}

void buzzer_melody_any_fail(void) {
    buzzer_beep(400, 200);
    sleep_ms(60);
    buzzer_beep(400, 200);
    sleep_ms(60);
    buzzer_beep(300, 400);
}
