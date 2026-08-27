# AI-Based Noise Cancelling System

## About the Project

This project is based on the idea of reducing unwanted background noise using real-time audio processing. The system uses a Raspberry Pi Pico 2 to process the sound captured by a microphone and generate an anti-noise signal using adaptive filtering.

The main aim of this project is to understand how concepts like Digital Signal Processing (DSP), adaptive filtering, and embedded programming can be used together in a noise cancellation system.

## How It Works

The basic working of the system is:

Microphone Input → Audio Processing → Adaptive Filtering → Anti-Noise Generation → Audio Output

The microphone captures the surrounding sound, which is then processed by the Raspberry Pi Pico 2. The system uses an LMS-based adaptive filter to process the incoming signal and generate an inverted output signal.

A push button is also included to turn the noise cancellation process ON or OFF.

## Features

- Real-time audio signal processing
- LMS-based adaptive filtering
- Anti-noise signal generation
- Push-button control
- LED status indication
- Developed using C programming
- Built using the Raspberry Pi Pico SDK

## Hardware Used

- Raspberry Pi Pico 2
- Microphone module
- Breadboard
- Jumper wires
- Tactile push button
- Audio output stage

## Technologies Used

- C Programming
- Raspberry Pi Pico SDK
- Digital Signal Processing (DSP)
- Adaptive Filtering
- LMS Algorithm
- CMake
- Visual Studio Code

## Project Structure

AI-Based-Noise-Cancelling-System/
│
├── src/
│   ├── main.c
│   ├── adaptive_filter.c
│   └── audio_io.c
│
├── include/
│   ├── adaptive_filter.h
│   └── audio_io.h
│
├── demo/
│   └── project_demo.mp4
│
├── CMakeLists.txt
├── pico_sdk_import.cmake
├── README.md
├── requirements.md
├── LICENSE
└── .gitignore
