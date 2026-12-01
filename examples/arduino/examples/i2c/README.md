# I2C Scanner

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Scans the I2C bus (SDA GPIO7, SCL GPIO8) every five seconds and prints the detected 7-bit addresses.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `i2c.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

The serial monitor lists the onboard device addresses, such as 0x10 (ES8389) and 0x51 (PCF85063A).

## Troubleshooting

None yet.
