# GPIO Console

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Configures, writes and reads GPIOs from serial console commands built on the Arduino-ESP32 `Console` library.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `gpio.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

Typing `help` with a newline line ending lists the commands; `gpio mode 2 out`, `gpio write 2 0` and `gpio read 2` act on the pin.

## Troubleshooting

- Configure a pin before writing it, and avoid pins used by onboard peripherals.
