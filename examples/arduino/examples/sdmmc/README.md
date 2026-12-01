# microSD Card

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mounts a microSD card over 4-bit SDMMC, prints the card and filesystem capacity, then writes and reads `/arduino_test.txt`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A microSD card

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `sdmmc.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

The serial monitor shows the card capacity and the text read back from the test file.

## Troubleshooting

- Insert the card before power-on or reset.
