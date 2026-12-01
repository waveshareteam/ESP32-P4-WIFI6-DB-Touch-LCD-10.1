# MIPI-CSI Camera

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Captures OV5647 camera frames with `ESP_Video` and shows them on the 800 × 1280 JD9365 display through the sketch's local DSI driver.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- An OV5647 MIPI-CSI camera module

## How to Run

1. Install Arduino-ESP32 in the version listed in the repository README and the board files as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `mipi_csi.ino`, upload it and open the serial monitor at 115200 baud.

## Expected Result

The camera image is shown live on the display.

## Troubleshooting

- Probe failures for other sensor types may be logged before the OV5647 is detected.
