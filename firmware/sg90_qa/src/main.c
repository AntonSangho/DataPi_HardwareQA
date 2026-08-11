#include <stdio.h>
#include "pico/stdlib.h"

#include "drivers/servo_pwm.h"
#include "drivers/button.h"
#include "drivers/neopixel.h"
#include "drivers/buzzer.h"
#include "drivers/angle_display.h"

#define STEP_SETTLE_MS   1500  // time to let the servo settle before asking for a verdict
#define BUTTON_TIMEOUT_MS 5000

static const uint16_t test_angles[] = {0, 90, 180, 90, 0};
#define NUM_STEPS (sizeof(test_angles) / sizeof(test_angles[0]))

static bool run_step(int step_index, uint16_t angle) {
    printf("STEP %d/%d: moving to %u deg\n", step_index + 1, (int)NUM_STEPS, angle);

    neopixel_set_rgb(0, 0, 40);
    buzzer_beep_start();

    servo_set_angle(angle);
    angle_display_show(angle);
    sleep_ms(STEP_SETTLE_MS);

    button_result_t result = button_wait_for_press(BUTTON_TIMEOUT_MS);

    bool pass;
    const char *reason;
    switch (result) {
        case BUTTON_RESULT_SHORT_PRESS:
            pass = true;
            reason = "user confirmed";
            break;
        case BUTTON_RESULT_LONG_PRESS:
            pass = false;
            reason = "user rejected";
            break;
        case BUTTON_RESULT_TIMEOUT:
        default:
            pass = false;
            reason = "no response (timeout)";
            break;
    }

    if (pass) {
        neopixel_set_rgb(0, 40, 0);
        buzzer_beep_pass();
        printf("[PASS] angle=%u deg (%s)\n", angle, reason);
    } else {
        neopixel_set_rgb(40, 0, 0);
        buzzer_beep_fail();
        printf("[FAIL] angle=%u deg (%s)\n", angle, reason);
    }

    sleep_ms(500);
    return pass;
}

int main(void) {
    stdio_init_all();

    servo_init();
    button_init();
    neopixel_init();
    buzzer_init();
    bool oled_ok = angle_display_init();

    // wait for USB serial host to attach so early log lines aren't lost
    sleep_ms(2000);

    printf("\n==== SG90 QA firmware start ====\n");
    if (!oled_ok) {
        printf("WARNING: SSD1306 OLED not detected (0x3C) - angle will not be shown on screen\n");
    }

    printf("Moving to 0 deg for horn alignment...\n");
    servo_set_angle(0);
    angle_display_show(0);
    neopixel_set_rgb(40, 40, 0);

    printf("Attach the servo horn/adapter now while the servo is held at 0 deg.\n");
    printf("Press the button (short press) when the horn is aligned to start the test.\n");
    button_wait_for_press(0); // wait indefinitely for calibration confirm

    printf("Alignment confirmed. Starting test sequence.\n");
    neopixel_off();

    int fail_count = 0;
    for (int i = 0; i < (int)NUM_STEPS; i++) {
        if (!run_step(i, test_angles[i])) {
            fail_count++;
        }
    }

    printf("====================================================\n");
    if (fail_count == 0) {
        printf("RESULT: ALL PASS (%d/%d steps)\n", (int)NUM_STEPS, (int)NUM_STEPS);
        neopixel_set_rgb(0, 60, 0);
        buzzer_melody_all_pass();
    } else {
        printf("RESULT: FAIL (%d/%d steps failed)\n", fail_count, (int)NUM_STEPS);
        neopixel_set_rgb(60, 0, 0);
        buzzer_melody_any_fail();
    }
    printf("====================================================\n");

    while (true) {
        tight_loop_contents();
    }
}
