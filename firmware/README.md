# Firmware

[English](README.md) | [简体中文](README_ZH.md)

Ready-to-flash firmware tested on the ESP32-P4-WIFI6-DB-Touch-LCD-10.1 board. Each file is a merged image flashed at `0x0`; the date (or upstream version) in the file name is its version. Older versions are kept; the newest is listed first.

| File | Purpose |
| --- | --- |
| `ESP32-P4-WIFI6-DB-Touch-LCD-10.1_FactoryOnly_20261201.bin` | Factory firmware (ESP-Brookesia), merged image flashed at `0x0` |

Flash the factory firmware with esptool:

```bash
python -m pip install esptool
esptool.py --chip esp32p4 --port <PORT> erase_flash
esptool.py --chip esp32p4 --port <PORT> write_flash 0x0 ESP32-P4-WIFI6-DB-Touch-LCD-10.1_FactoryOnly_20261201.bin
```

The factory firmware source is in [`examples/factory`](../examples/factory/). The [`ESP32-C5`](ESP32-C5/) directory holds a backup of the ESP32-C5-MINI-1 coprocessor firmware (pre-flashed at the factory; reflashing is normally not required), built from the official [esp-hosted-mcu](https://github.com/espressif/esp-hosted-mcu) repository.
