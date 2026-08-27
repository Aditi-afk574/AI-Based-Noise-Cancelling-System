cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

project(ai_noise_cancelling_system C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(ai_noise_cancelling_system
    src/main.c
    src/adaptive_filter.c
    src/audio_io.c
)

target_include_directories(ai_noise_cancelling_system PRIVATE include)

target_link_libraries(ai_noise_cancelling_system
    pico_stdlib
    hardware_adc
    hardware_pwm
)

pico_enable_stdio_usb(ai_noise_cancelling_system 1)
pico_enable_stdio_uart(ai_noise_cancelling_system 0)

pico_add_extra_outputs(ai_noise_cancelling_system)
