# RS485 Bridge

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Bridges the USB serial monitor and the onboard half-duplex RS485 transceiver; the RS485 side uses 9600 8N1 (TX GPIO27, RX GPIO26, direction GPIO34).

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- An RS485 device or USB-to-RS485 adapter connected to the A/B terminals

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `rs485.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

Text typed in the serial monitor appears on the RS485 device, and data from the device appears in the monitor.

## Troubleshooting

None yet.
