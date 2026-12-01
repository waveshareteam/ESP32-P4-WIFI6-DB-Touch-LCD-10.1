# SD 卡（SDMMC）

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 4 线 SDMMC 挂载 microSD 卡，打印卡信息，然后写入、重命名并读回一个测试文件。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一张 microSD 卡

## 怎么运行

```bash
idf.py set-target esp32p4 build flash monitor
```

## 预期现象

串口监视器打印卡的名称、类型和容量，然后打印从测试文件读回的内容。

## 常见问题

- 默认不格式化；在 menuconfig 中启用 `EXAMPLE_FORMAT_IF_MOUNT_FAILED` 或 `EXAMPLE_FORMAT_SD_CARD` 会清除卡上数据。
