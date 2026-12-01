# PCF85063A RTC

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Tests the PCF85063A RTC (I2C 0x51, INT GPIO20): time and date access, offset and RAM registers, alarm, timer and software reset, then prints the time every second.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

```bash
idf.py set-target esp32p4 build flash monitor
```

## Expected Result

The serial monitor reports each test step, then prints the current RTC time once per second.

## Troubleshooting

- The alarm and timer tests wait for the GPIO20 interrupt, so the log pauses for a few seconds during those steps.
