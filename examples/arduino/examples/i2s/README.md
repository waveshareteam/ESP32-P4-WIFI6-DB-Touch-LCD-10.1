# I2S Audio Loopback

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Configures the ES8389 codec (I2C 0x10) and forwards microphone audio to the speaker at 48 kHz, 16-bit stereo.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A speaker connected to the speaker connector

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `i2s.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

Sound picked up by the microphones is played through the speaker.

## Troubleshooting

- Keep the speaker volume low to reduce acoustic feedback.
