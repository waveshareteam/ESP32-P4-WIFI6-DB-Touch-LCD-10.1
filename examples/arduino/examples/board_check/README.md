# Board Check

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Prints the Arduino-ESP32 Core version, ESP-IDF target and version, chip model and silicon revision, SoC features, CPU information, flash size, PSRAM status and internal heap statistics at startup.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `board_check.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

The serial monitor shows the startup diagnostics, then prints an `alive` line every five seconds with the current free internal heap and PSRAM.

## Troubleshooting

None yet.
