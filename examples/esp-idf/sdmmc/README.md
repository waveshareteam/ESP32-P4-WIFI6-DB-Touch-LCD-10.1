# SD Card (SDMMC)

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mounts a microSD card over 4-bit SDMMC, prints the card information, then writes, renames and reads back a test file.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A microSD card

## How to Run

```bash
idf.py set-target esp32p4 build flash monitor
```

## Expected Result

The serial monitor prints the card name, type and capacity, then the line read back from the test file.

## Troubleshooting

- Formatting is disabled by default; enabling `EXAMPLE_FORMAT_IF_MOUNT_FAILED` or `EXAMPLE_FORMAT_SD_CARD` in menuconfig erases the card.

