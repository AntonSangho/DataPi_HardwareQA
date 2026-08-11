#ifndef STATUS_DISPLAY_H
#define STATUS_DISPLAY_H

// Full-screen Korean status screens ("테스트 준비" / "테스트 종료").
// No-op if the OLED was not detected at init.
void status_display_show_ready(void);
void status_display_show_done(void);

#endif
