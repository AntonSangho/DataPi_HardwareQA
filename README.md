# DataPi_HardwareQA

DataPi 보드(RP2040/Pico)로 SG90 서보모터의 개별 불량을 검사하는 pico-sdk 기반 C 펌웨어입니다.

SG90은 위치 피드백(엔코더)이 없는 오픈루프 서보라 완전 자동 판정은 불가능합니다.
대신 **PWM으로 정해진 각도 시퀀스를 자동 이동시키고, 화면(OLED)에 표시된 각도를 보고
사람이 버튼으로 PASS/FAIL을 입력하는 반자동 QA 방식**을 사용합니다.

## 하드웨어 연결

| 핀 | 용도 |
|---|---|
| GP2 | SG90 신호선 (PWM) |
| 5V / GND | SG90 전원 |
| GP4 (SDA) / GP5 (SCL) | SSD1306 OLED 128x64, I2C 주소 `0x3C` (현재 각도 표시) |
| GP20 | 버튼 — 짧게 누르면 PASS, 길게(1초 이상) 누르면 FAIL, 내부 풀업 |
| GP21 | 네오픽셀 WS2812B — 진행/PASS/FAIL 색상 표시 |
| GP22 | 부저 — 단계별 비프음, 최종 결과 멜로디 |

I2C0(GP4/GP5)는 DataPi 보드에 이미 연결된 OLED를 그대로 사용합니다.

## 개발 환경

- `PICO_SDK_PATH=/home/anton/pico-sdk` (v2.3.0)
- 툴체인: `arm-none-eabi-gcc` (`sudo apt install cmake gcc-arm-none-eabi libnewlib-arm-none-eabi build-essential libstdc++-arm-none-eabi-newlib`)
- 플래시/디버그: Raspberry Pi Debug Probe + openocd (`~/openocd-install/bin/openocd`, raspberrypi/openocd 포크로 빌드된 버전)

## 빌드

```bash
cd firmware/sg90_qa
cmake -S . -B build
cmake --build build -j$(nproc)
```

결과물: `build/src/sg90_qa.elf`, `build/src/sg90_qa.uf2`

## 플래시 (Debug Probe + openocd)

Pico와 Debug Probe를 SWD로 연결한 상태에서:

```bash
~/openocd-install/bin/openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg \
  -c "adapter speed 5000" \
  -c "program build/src/sg90_qa.elf verify reset exit"
```

리셋만 하고 싶을 때 (다시 테스트 시퀀스 처음부터 시작):

```bash
~/openocd-install/bin/openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg \
  -c "adapter speed 5000" -c "init; reset run; shutdown"
```

## 시리얼 로그 확인

Pico 자체 USB가 stdio(CDC)로 동작합니다. Debug Probe는 SWD 전용이므로 UART는 사용하지 않습니다.

```bash
cat /dev/ttyACM0
# 또는
screen /dev/ttyACM0 115200
```

## 사용 순서

1. 서보를 GP2/5V/GND에 연결하고 보드를 리셋합니다.
2. 부팅하면 서보가 **0°로 이동**해 그대로 대기하고, OLED에 `000`이 표시됩니다.
3. 이때 **서보 혼(각도 확인용 아답터)을 0° 위치에 맞춰 장착**합니다.
4. 준비되면 GP20 버튼을 짧게 눌러 정렬을 확인합니다 (타임아웃 없이 무한 대기).
5. 테스트 시퀀스가 시작됩니다: `0° → 90° → 180° → 90° → 0°` 총 5단계.
6. 각 단계마다:
   - 서보가 목표 각도로 이동하고 OLED에 큰 숫자로 각도가 표시됩니다.
   - 육안으로 서보 위치를 확인한 뒤 버튼을 누릅니다.
     - **짧게 누르면 PASS**
     - **길게(1초 이상) 누르면 FAIL**
     - 5초 안에 응답이 없으면 자동으로 FAIL 처리됩니다.
   - 네오픽셀(녹색=PASS, 빨강=FAIL)과 부저로 즉시 결과를 알려줍니다.
7. 5단계가 모두 끝나면 최종 결과가 표시됩니다.
   - 전부 PASS면 네오픽셀 녹색 + 상승 멜로디
   - 하나라도 FAIL이면 네오픽셀 빨강 + 경고음
   - 시리얼 로그에 `RESULT: ALL PASS (n/n)` 또는 `RESULT: FAIL (n/n steps failed)` 요약이 출력됩니다.

## 코드 구조

```
firmware/sg90_qa/
├── CMakeLists.txt
├── pico_sdk_import.cmake
└── src/
    ├── CMakeLists.txt
    ├── main.c                    # 정렬 단계 + 테스트 시퀀스 상태머신
    └── drivers/
        ├── servo_pwm.c/.h        # GP2 PWM, 각도(0~180) -> 펄스폭 변환
        ├── button.c/.h           # GP20 디바운스, 짧게/길게 눌림 판정, 타임아웃/무한대기
        ├── neopixel.c/.h + .pio  # GP21 WS2812 (PIO)
        ├── buzzer.c/.h           # GP22 PWM 비프음/멜로디
        ├── ssd1306.c/.h          # GP4/GP5 I2C, SSD1306 128x64 프레임버퍼
        └── angle_display.c/.h    # OLED에 7세그먼트 스타일 각도 숫자 렌더링
```
