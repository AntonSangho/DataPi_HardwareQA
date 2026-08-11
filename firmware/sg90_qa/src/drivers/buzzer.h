#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>

#define BUZZER_PIN 22

void buzzer_init(void);
void buzzer_beep(uint32_t freq_hz, uint32_t duration_ms);
void buzzer_beep_pass(void);
void buzzer_beep_fail(void);
void buzzer_beep_start(void);
void buzzer_melody_all_pass(void);
void buzzer_melody_any_fail(void);

#endif
