# 固件

[English](README.md) | [简体中文](README_ZH.md)

在 ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板上实测过、可直接烧录的固件。每个文件都是从 `0x0` 烧录的合并镜像，文件名中的日期（或上游版本号）即版本。旧版本保留在这里，新版本排在前面。

| 文件 | 用途 |
| --- | --- |
| `ESP32-P4-WIFI6-DB-Touch-LCD-10.1_FactoryOnly_20261201.bin` | 出厂固件（ESP-Brookesia），从 `0x0` 烧录的合并镜像 |

用 esptool 烧录出厂固件：

```bash
python -m pip install esptool
esptool.py --chip esp32p4 --port <PORT> erase_flash
esptool.py --chip esp32p4 --port <PORT> write_flash 0x0 ESP32-P4-WIFI6-DB-Touch-LCD-10.1_FactoryOnly_20261201.bin
```

出厂固件源码在 [`examples/factory`](../examples/factory/README_ZH.md) 目录。[`ESP32-C5`](ESP32-C5/) 目录仅作 ESP32-C5-MINI-1 协处理器固件备份（出厂已预烧录，一般无需重新烧录），基于官方 [esp-hosted-mcu](https://github.com/espressif/esp-hosted-mcu) 仓库构建。
