# RS232 Echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Echoes every byte received on the RS232 port back to the sender, using UART2 at 115200 baud (TX GPIO28, RX GPIO29); the port is set up by `esp_board_manager` from the `uart_232` peripheral.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- An RS232 serial adapter connected to the RS232 terminal

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

Characters typed in the terminal connected to the RS232 adapter are echoed back to the same terminal.

## Troubleshooting

- The echo appears on the RS232 terminal, not in the USB serial monitor used for flashing.
- This example requires ESP-IDF v5.5.6 or later.
- Delete a stale `sdkconfig` before running `idf.py bmgr` so the board defaults apply.
