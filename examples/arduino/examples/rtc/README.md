# PCF85063A RTC

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Reads the PCF85063A RTC (I2C 0x51) and prints the time every second, initializing it from the compile time when the stored time is invalid.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `rtc.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

The serial monitor prints the current time once per second.

## Troubleshooting

- Set `rtc_set_time_on_boot` to `true` to force initialization, then set it back to `false`.
