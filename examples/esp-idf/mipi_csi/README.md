# MIPI-CSI Camera

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Captures frames from a MIPI-CSI camera with `esp_video` and shows them on the 10.1-inch display; the display, backlight and camera are initialized by `esp_board_manager`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- An OV5647 MIPI-CSI camera module (or another sensor supported by `esp_video`)

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The camera image is shown live on the display.

## Troubleshooting

- For a sensor other than OV5647, select it under **Espressif Camera Sensors** in menuconfig and match the output format.
- This example requires ESP-IDF v5.5.6 or later.
- Delete a stale `sdkconfig` before running `idf.py bmgr` so the board defaults apply.
