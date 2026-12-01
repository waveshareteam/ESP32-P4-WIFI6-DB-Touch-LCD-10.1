# RS485 Echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Echoes data received on the RS485 bus back to the sender in half-duplex mode, using UART1 at 115200 baud (TX GPIO27, RX GPIO26, direction GPIO34); the port is set up by `esp_board_manager` from the `uart_485` peripheral.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A USB-to-RS485 adapter connected to the A/B terminals

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The RS485 terminal receives `.` while idle, and each message sent from it is echoed back and logged as `Received N bytes`.

## Troubleshooting

- If no `.` arrives, check the A/B wiring and the termination switch.
- This example requires ESP-IDF v5.5.6 or later.
- Delete a stale `sdkconfig` before running `idf.py bmgr` so the board defaults apply.
