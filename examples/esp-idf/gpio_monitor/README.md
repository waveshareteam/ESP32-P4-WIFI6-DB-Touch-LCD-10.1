# GPIO Monitor

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Shows the live level of the expansion-header GPIOs in an LVGL grid on the 10.1-inch display, with the display, touch and backlight initialized by `esp_board_manager`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The display shows one card per monitored GPIO, and each card follows the pin level in real time.

## Troubleshooting

- The pins start in input mode; check that a pin is not used by the LCD, touch, camera or another peripheral before switching it to output.
- This example requires ESP-IDF v5.5.6 or later.
- Delete a stale `sdkconfig` before running `idf.py bmgr` so the board defaults apply.
