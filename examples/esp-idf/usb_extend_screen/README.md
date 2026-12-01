# USB Extended Screen

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Turns the board into a USB secondary display for Windows, with touch input and audio; the display is initialized by `esp_board_manager`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A Windows PC with the driver from [windows_driver](windows_driver/README.md)
- A speaker (optional)

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

After connecting the high-speed USB port to the PC, Windows detects a new display and shows the extended desktop on the board.

## Troubleshooting

- This example requires ESP-IDF v5.5.6 or later.
