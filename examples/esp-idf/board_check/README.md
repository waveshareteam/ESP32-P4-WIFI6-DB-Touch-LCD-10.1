# Board Check

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Prints the chip model and revision, flash, PSRAM and heap information over the serial port, then logs `alive` every five seconds. It is the recommended first example to confirm the toolchain, flashing and serial monitor.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

```bash
idf.py set-target esp32p4 build flash monitor
```

## Expected Result

The serial monitor shows the chip, flash and PSRAM information, followed by an `alive` log every five seconds.

## Troubleshooting

- Boards with an ESP32-P4 engineering sample earlier than rev v3.0 need `CONFIG_ESP32P4_SELECTS_REV_LESS_V3` enabled in `idf.py menuconfig` and a clean rebuild.
