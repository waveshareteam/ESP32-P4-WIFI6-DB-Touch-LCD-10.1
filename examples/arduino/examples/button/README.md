# BOOT Button

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Reads the on-board BOOT button (`Key2`, `BOOT_PIN` = GPIO35, active LOW) with software debouncing and prints press, short-press, long-press (>= 1000 ms), and release events over Serial.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `button.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

Pressing or holding the on-board `Key2` (BOOT) button prints short-press, long-press, and release events in the serial monitor.

## Troubleshooting

None.
