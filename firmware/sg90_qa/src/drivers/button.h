#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

#define BUTTON_PIN 20

typedef enum {
    BUTTON_RESULT_TIMEOUT = 0,
    BUTTON_RESULT_SHORT_PRESS,  // PASS
    BUTTON_RESULT_LONG_PRESS,   // FAIL
} button_result_t;

void button_init(void);

// Blocks until the button is pressed and released, or timeout_ms elapses.
// Pass timeout_ms = 0 to wait indefinitely (no timeout).
button_result_t button_wait_for_press(uint32_t timeout_ms);

#endif
