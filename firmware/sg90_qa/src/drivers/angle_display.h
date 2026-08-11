#ifndef ANGLE_DISPLAY_H
#define ANGLE_DISPLAY_H

#include <stdint.h>
#include <stdbool.h>

// Returns false if the OLED is not installed (I2C probe failed) - caller
// should keep running without the display in that case.
bool angle_display_init(void);

// Shows a 0-180 angle as large 3-digit 7-segment digits (zero-padded).
void angle_display_show(uint16_t angle_deg);

#endif
