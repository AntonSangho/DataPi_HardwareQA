add_executable(sg90_qa
    main.c
    drivers/servo_pwm.c
    drivers/button.c
    drivers/neopixel.c
    drivers/buzzer.c
    drivers/ssd1306.c
    drivers/angle_display.c
    drivers/status_display.c
    drivers/korean_text.c
    drivers/hangul/han.c
)

pico_generate_pio_header(sg90_qa ${CMAKE_CURRENT_LIST_DIR}/drivers/neopixel.pio)

target_include_directories(sg90_qa PRIVATE ${CMAKE_CURRENT_LIST_DIR}/drivers)

target_link_libraries(sg90_qa
    pico_stdlib
    hardware_pwm
    hardware_pio
    hardware_gpio
    hardware_i2c
)

pico_enable_stdio_usb(sg90_qa 1)
pico_enable_stdio_uart(sg90_qa 0)

pico_add_extra_outputs(sg90_qa)
