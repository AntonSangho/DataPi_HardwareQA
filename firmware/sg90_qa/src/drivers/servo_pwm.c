#include "servo_pwm.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"

// SG90: 50Hz period, pulse width 500us(0 deg) ~ 2400us(180 deg)
#define SERVO_PWM_CLKDIV 125.0f   // 125MHz / 125 = 1MHz -> 1 tick = 1us
#define SERVO_PERIOD_US  20000    // 20ms
#define SERVO_PULSE_MIN_US 500
#define SERVO_PULSE_MAX_US 2400

static uint slice;
static uint chan;

void servo_init(void) {
    gpio_set_function(SERVO_SIGNAL_PIN, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(SERVO_SIGNAL_PIN);
    chan = pwm_gpio_to_channel(SERVO_SIGNAL_PIN);

    pwm_set_clkdiv(slice, SERVO_PWM_CLKDIV);
    pwm_set_wrap(slice, SERVO_PERIOD_US - 1);
    pwm_set_chan_level(slice, chan, SERVO_PULSE_MIN_US);
    pwm_set_enabled(slice, true);
}

void servo_set_angle(uint16_t angle_deg) {
    if (angle_deg > 180) {
        angle_deg = 180;
    }
    uint32_t pulse_us = SERVO_PULSE_MIN_US +
        ((uint32_t)(SERVO_PULSE_MAX_US - SERVO_PULSE_MIN_US) * angle_deg) / 180;
    pwm_set_chan_level(slice, chan, pulse_us);
}
