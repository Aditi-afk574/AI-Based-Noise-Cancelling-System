# AI-Based Noise Cancelling System

A college PBL prototype implementing an adaptive DSP-based noise-cancellation workflow on Raspberry Pi Pico 2.

## Project workflow

PDM/Microphone input -> Signal sampling -> Adaptive LMS filtering -> Anti-noise generation -> PWM audio output

## Repository structure

```text
ai-based-noise-cancelling-system/
├── CMakeLists.txt
├── pico_sdk_import.cmake
├── README.md
├── LICENSE
├── .gitignore
├── include/
│   ├── adaptive_filter.h
│   └── audio_io.h
└── src/
    ├── main.c
    ├── adaptive_filter.c
    └── audio_io.c
```

## Features

- Real-time microphone sampling
- LMS adaptive filter
- Anti-noise signal generation
- Push-button enable/disable control
- LED status indication
- Raspberry Pi Pico SDK and CMake project structure

## Hardware

- Raspberry Pi Pico 2
- Microphone module
- Breadboard
- Jumper wires
- Tactile push button
- Audio output stage / amplifier / speaker

## Pin mapping in this prototype

| Function | GPIO |
|---|---:|
| Analog microphone input | GPIO 26 / ADC0 |
| Push button | GPIO 14 |
| PWM audio output | GPIO 15 |
| Status LED | GPIO 25 |

## Important implementation note

The submitted PBL paper mentions a PDM MEMS microphone. The code in this repository uses the Pico ADC path as a simplified prototype interface. If the final hardware uses a true PDM microphone, `audio_io.c` must be replaced with a PIO/I2S/PDM capture driver appropriate for the selected microphone.

Similarly, the adaptive LMS block is the lightweight real-time DSP component. A separate ML inference model can be added later if a trained model and deployment format are available.

## Build

1. Install the Raspberry Pi Pico SDK.
2. Set `PICO_SDK_PATH`.
3. Configure and build:

```bash
mkdir build
cd build
cmake ..
make
```

The build produces a `.uf2` firmware file. Put the Pico 2 into BOOTSEL mode and copy the generated `.uf2` file to the mounted device.

## Demo explanation

1. The microphone captures ambient sound.
2. The microcontroller samples the signal.
3. The LMS adaptive filter estimates the noise component.
4. The estimated signal is inverted to create anti-noise.
5. The anti-noise signal is sent to the output stage.
6. The push button enables or disables the processing loop.

## Limitations

This is an educational prototype, not a production ANC implementation. High-quality active noise cancellation normally requires carefully designed reference/error microphone paths, speaker/acoustic-path modeling, low-latency synchronized sampling, and algorithms such as FxLMS.

## Team

- Aditi Tandon
- Nitish Raj
- Sayak Mukherjee

MIT World Peace University, Pune
