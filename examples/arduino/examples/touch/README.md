# GT911 Touch Drawing

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Initializes the JD9365 MIPI-DSI display (`800 × 1280`) and GT911 capacitive touch controller using `ESP32_Display_Panel`, allowing multi-touch drawing directly on the screen. Press the on-board `BOOT` (`Key2`) button to clear the canvas.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board with the 10.1-inch touch panel connected

## How to Run

1. Install Arduino-ESP32 `3.3.13`, board files, and the required libraries (`ESP32_Display_Panel`, `ESP32_IO_Expander`, `esp-lib-utils`) as described in the [Arduino guide](../../../../README.md).
2. Select **Tools → Board → ESP32P4 Dev Module** and the board's serial port, with **Chip Variant** set to `postv3`, **PSRAM** set to **Enabled**, **Flash Size** set to **32MB**, and **Partition Scheme** set to `app13M_data7M_32MB` (32MB scheme).
3. Open `touch.ino`, upload it, and open the serial monitor at 115200 baud.

## Expected Result

The screen clears to black on boot. Dragging fingers across the display draws colored lines, and pressing the `BOOT` button clears the screen.

## Troubleshooting

- If compilation fails because `esp_display_panel.hpp` is missing, set up `ESP32_Display_Panel` and its dependencies according to the [Arduino guide](../../../../README.md).
- If touch does not respond, power off the board and check that the touch FPC cable (`J1`) is seated properly.
