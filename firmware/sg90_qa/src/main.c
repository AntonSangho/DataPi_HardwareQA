#include <stdio.h>
#include "pico/stdlib.h"

#include "drivers/servo_pwm.h"
#include "drivers/button.h"
#include "drivers/neopixel.h"
#include "drivers/buzzer.h"
#include "drivers/angle_display.h"

#define SWEEP_MIN_DEG      0
#define SWEEP_MAX_DEG      180
#define SWEEP_STEP_DEG     2
#define SWEEP_STEP_DELAY_MS 20
#define SWEEP_ROUND_TRIPS  2
#define SWEEP_END_PAUSE_MS   500  // rest at each endpoint so the motor isn't driven nonstop
#define SWEEP_TRIP_PAUSE_MS  1000 // longer rest between round trips

// Neopixel colors per state
#define COLOR_IDLE_R  0
#define COLOR_IDLE_G  0
#define COLOR_IDLE_B  40   // waiting for the first button press

#define COLOR_ALIGN_R 40
#define COLOR_ALIGN_G 40
#define COLOR_ALIGN_B 0    // at 0 deg, waiting for horn to be attached + 2nd press

#define COLOR_SWEEP_R 0
#define COLOR_SWEEP_G 40
#define COLOR_SWEEP_B 40   // sweeping

#define COLOR_DONE_R  0
#define COLOR_DONE_G  60
#define COLOR_DONE_B  0    // finished

static void sweep_to(uint16_t from_deg, uint16_t to_deg) {
    if (to_deg >= from_deg) {
        for (uint16_t a = from_deg; a <= to_deg; a += SWEEP_STEP_DEG) {
            servo_set_angle(a);
            angle_display_show(a);
            sleep_ms(SWEEP_STEP_DELAY_MS);
        }
        servo_set_angle(to_deg);
        angle_display_show(to_deg);
    } else {
        for (int16_t a = from_deg; a >= (int16_t)to_deg; a -= SWEEP_STEP_DEG) {
            servo_set_angle((uint16_t)a);
            angle_display_show((uint16_t)a);
            sleep_ms(SWEEP_STEP_DELAY_MS);
        }
        servo_set_angle(to_deg);
        angle_display_show(to_deg);
    }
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

    // STATE 1: idle, wait for the first button press to begin
    printf("Press the button to begin.\n");
    neopixel_set_rgb(COLOR_IDLE_R, COLOR_IDLE_G, COLOR_IDLE_B);
    button_wait_for_press(0); // wait indefinitely

    // STATE 2: move to 0 deg and wait for the horn/cap to be attached
    printf("Moving to 0 deg...\n");
    servo_set_angle(SWEEP_MIN_DEG);
    angle_display_show(SWEEP_MIN_DEG);
    neopixel_set_rgb(COLOR_ALIGN_R, COLOR_ALIGN_G, COLOR_ALIGN_B);
    buzzer_beep_start();

    printf("Attach the servo cap/horn now while the servo is held at 0 deg.\n");
    printf("Press the button again when ready to start the sweep test.\n");
    button_wait_for_press(0); // wait indefinitely

    // STATE 3: sweep 0 -> 180 -> 0, repeated SWEEP_ROUND_TRIPS times,
    // with the angle updated live on the OLED as it moves.
    printf("Starting sweep test: %d deg <-> %d deg, %d round trip(s).\n",
           SWEEP_MIN_DEG, SWEEP_MAX_DEG, SWEEP_ROUND_TRIPS);
    neopixel_set_rgb(COLOR_SWEEP_R, COLOR_SWEEP_G, COLOR_SWEEP_B);

    uint16_t current = SWEEP_MIN_DEG;
    for (int trip = 0; trip < SWEEP_ROUND_TRIPS; trip++) {
        printf("Round trip %d/%d: %d -> %d\n", trip + 1, SWEEP_ROUND_TRIPS, SWEEP_MIN_DEG, SWEEP_MAX_DEG);
        sweep_to(current, SWEEP_MAX_DEG);
        current = SWEEP_MAX_DEG;
        sleep_ms(SWEEP_END_PAUSE_MS); // rest at 180 deg

        printf("Round trip %d/%d: %d -> %d\n", trip + 1, SWEEP_ROUND_TRIPS, SWEEP_MAX_DEG, SWEEP_MIN_DEG);
        sweep_to(current, SWEEP_MIN_DEG);
        current = SWEEP_MIN_DEG;

        if (trip < SWEEP_ROUND_TRIPS - 1) {
            sleep_ms(SWEEP_TRIP_PAUSE_MS); // longer rest between round trips
        }
    }

    // STATE 4: done
    printf("Sweep test complete.\n");
    neopixel_set_rgb(COLOR_DONE_R, COLOR_DONE_G, COLOR_DONE_B);
    buzzer_melody_all_pass();

    while (true) {
        tight_loop_contents();
    }
}
