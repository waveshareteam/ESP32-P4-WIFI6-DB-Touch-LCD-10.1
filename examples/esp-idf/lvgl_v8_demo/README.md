# LVGL v8 Benchmark

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Initializes the display, touch, and backlight configured for the selected board through `esp_board_manager`, then runs the LVGL v8 benchmark demo with `esp_lvgl_adapter`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The board display shows the LVGL v8 benchmark scenes and the serial monitor logs `LVGL benchmark started`.

## Troubleshooting

None yet.
