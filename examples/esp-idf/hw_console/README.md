# Hardware Console

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Provides a serial console with Linux-style commands for the board's I2C bus, microSD, USB stick, Wi-Fi and iperf, display and touch, camera, audio, header GPIOs, RS232, RS485 and CAN; type `help` for the full list. Any command can be repeated in the background with `watch`, and `test all` runs the checks that can be judged automatically and prints a result table. See the [command reference](docs/commands.md) for the usage of every command and the pins it uses.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- Only for the matching commands: a microSD card, a USB stick, an OV5647 camera, a speaker, RS232/RS485/CAN devices, and a Wi-Fi access point with iperf 2 on a PC

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The serial monitor prints `ESP32-P4-WIFI6-DB-Touch-LCD-10.1 hardware console` and the `waveshare>` prompt. Peripherals are initialized only when a command first uses them; for example `i2cdetect` lists the onboard I2C devices and `fbtest colorbar` shows color bars.

## Troubleshooting

- Wi-Fi commands need the ESP32-C5-MINI-1 flashed once with the `*_C5-Hosted_*.bin` firmware from [`firmware`](../../../firmware/README.md); iperf uses the iperf 2 protocol, so iperf3 is not compatible.
- `mount -t sd -o freq=40` needs a card that supports high-speed mode.
- Background commands such as `watch`, `alsaloop`, `evtest` and `v4l2-ctl --stream` keep running until stopped with `kill`.
