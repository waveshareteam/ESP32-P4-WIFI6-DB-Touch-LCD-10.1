# I2C Tools

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Provides a serial console with `i2cconfig`, `i2cdetect`, `i2cget`, `i2cset` and `i2cdump` commands for testing I2C devices.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board

## How to Run

```bash
idf.py set-target esp32p4 build flash monitor
```

## Expected Result

After `i2cconfig --sda=7 --scl=8`, `i2cdetect` lists the onboard ES8389 and PCF85063A addresses.

## Troubleshooting

- Run `i2cconfig` before any other command; the bus is not configured at startup.

