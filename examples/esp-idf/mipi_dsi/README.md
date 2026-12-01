# MIPI-DSI Color Bar

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Initializes the 10.1-inch 800 × 1280 JD9365 panel over 2-lane MIPI-DSI and shows a hardware-generated vertical color bar pattern; the panel and backlight are initialized by `esp_board_manager`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The backlight turns on and the screen shows vertical color bars; the log prints `Display jd9365: 800x1280, 16 bpp`.

## Troubleshooting

- This example requires ESP-IDF v5.5.6 or later.
- Delete a stale `sdkconfig` before running `idf.py bmgr` so the board defaults apply.
