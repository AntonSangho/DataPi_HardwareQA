# DataPi_HardwareQA

DataPi 보드(RP2040/Pico)로 SG90 서보모터 불량을 검사하는 pico-sdk C 펌웨어. `firmware/sg90_qa/`.
하드웨어 연결/빌드/플래시/사용법은 [README.md](./README.md) 참고. 여기는 세션 중 쌓인, README에 없는 맥락만 기록한다.

## 브랜치

- `main`: 초기 버전 (5단계 이산 각도 + 버튼 PASS/FAIL 판정 방식)
- `sg90`: 현재 작업 중인 개선 브랜치. 연속 스윕 + OLED 실시간 각도 + 한글 상태 화면.

## 현재 테스트 흐름 (sg90 브랜치, `src/main.c`)

무한 루프 3단계 상태머신, 리셋 없이 자동 반복:

1. **IDLE** — 네오픽셀 파랑, OLED에 "테스트 준비" (한글), 버튼 무한 대기
2. **SWEEP** — 버튼 누르면 즉시 시작. 네오픽셀 청록, `0°→180°→0°` 1왕복, `SWEEP_STEP_DEG`(2°) 단위로 이동하며 OLED에 각도 실시간 갱신
3. **DONE** — 네오픽셀 초록, OLED "테스트 종료", 완료 멜로디, 2초 후 STATE 1로 복귀

이전엔 0°에서 서보 캡(혼) 정렬을 위한 별도 버튼 단계(노란 네오픽셀)가 있었으나, 사용자 요청으로 제거함 — 버튼 1회로 바로 스윕 시작.

## 설계 결정 / 겪었던 문제

- **서보 발열**: 왕복을 쉬지 않고 연속 실행하면 SG90이 눈에 띄게 뜨거워짐 (이산 단계+긴 정지 방식일 땐 없던 현상). `SWEEP_END_PAUSE_MS`(180° 도달시 500ms), `SWEEP_TRIP_PAUSE_MS`(왕복 사이 1s)로 완화 확인됨. 스윕 속도/횟수를 더 올릴 땐 발열 재확인 필요.
- **USB CDC 부팅 로그 유실**: `pico_enable_stdio_usb`는 호스트가 연결되기 전에 출력하면 그냥 버림(블로킹 안 함). `reset` 직후 곧바로 `cat /dev/ttyACM0`을 열어도 초반 `printf` 몇 줄은 종종 놓친다 — 기능 문제 아님, 캡처 타이밍 이슈. 부팅 직후 로그가 꼭 필요하면 여러 번 재시도하거나 `sleep_ms` 지연을 늘리는 수밖에 없음.
- **한글 표시**: 처음엔 Python(PIL)+나눔고딕으로 고정 문구 2개를 페이지 포맷 비트맵으로 미리 구워 넣는 방식으로 시작했으나, 사용자가 `~/projects/rp2040_pico_w/src/hw/driver/hangul/` (baram의 조합형 한글 폰트 엔진, UTF-8 지원)를 포팅해달라고 해서 교체함. `src/drivers/hangul/`에 원본 그대로 복사(`han.c/.h`, `font_han.h`, `font_eng.h`) + `korean_text.c/.h` 래퍼로 우리 SSD1306 프레임버퍼에 연결. 이제 임의의 한글 문자열을 코드에서 바로 쓸 수 있음 (`korean_text_draw`, `korean_text_width`).
- **SSD1306 드라이버**: `rp2040_pico_w`의 `lcd_driver_t` 추상화 프레임워크는 이식하지 않고, `hardware_i2c`로 직접 구현한 최소 드라이버(`src/drivers/ssd1306.c`)를 새로 작성함. 초기화 커맨드 시퀀스는 그 저장소의 `ssd1306.c`를 참고해 그대로 가져옴.

## 개발 환경 요약

- `PICO_SDK_PATH=/home/anton/pico-sdk` (v2.3.0)
- openocd: `~/openocd-install/bin/openocd` (raspberrypi 포크 빌드, `DataPi_edgeimpulse`에서 구축)
- Raspberry Pi Debug Probe로 SWD 플래시, Pico 자체 USB로 stdio(CDC) — Debug Probe의 UART는 사용 안 함
