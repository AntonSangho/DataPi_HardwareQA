#ifndef SERVO_PWM_H
#define SERVO_PWM_H

#include <stdint.h>

#define SERVO_SIGNAL_PIN 2

void servo_init(void);
void servo_set_angle(uint16_t angle_deg);

#endif
