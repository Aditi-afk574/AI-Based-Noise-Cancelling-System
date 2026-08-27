# Copy this file from the official Raspberry Pi Pico SDK project setup
# or set PICO_SDK_PATH in your environment before building.
if (NOT PICO_SDK_PATH)
    set(PICO_SDK_PATH $ENV{PICO_SDK_PATH})
endif()

if (NOT PICO_SDK_PATH)
    message(FATAL_ERROR "PICO_SDK_PATH is not set. Download the Raspberry Pi Pico SDK and set PICO_SDK_PATH.")
endif()

include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)
