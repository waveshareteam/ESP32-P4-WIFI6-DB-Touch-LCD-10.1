# LVGL Benchmark Demo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Drives the JD9365 MIPI-DSI display (`800 × 1280`) and GT911 capacitive touch controller with `ESP32_Display_Panel` and `LVGL v8.4`, running the official LVGL `lv_demo_benchmark()` suite.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board with the 10.1-inch touch panel connected

## How to Run

1. Install Arduino-ESP32 `3.3.13`, board support, and the required libraries (`ESP32_Display_Panel`, `ESP32_IO_Expander`, `esp-lib-utils`, `lvgl`) as described in the [Arduino guide](../../../../README.md), then copy `lv_conf.h` from this directory into your Arduino `libraries` folder next to `lvgl`.
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `lvgl_demo.ino`, upload it, and open the serial monitor at 115200 baud.

## Expected Result

The display runs through the LVGL benchmark scenes and outputs the FPS summary on both the screen and the serial monitor when finished.

## Troubleshooting

- If compilation fails because `lv_conf.h` is missing, verify that `lv_conf.h` from this directory is copied into your Arduino `libraries` folder next to `lvgl` and `#define LV_USE_DEMO_BENCHMARK 1` is enabled in `lv_conf.h`.
