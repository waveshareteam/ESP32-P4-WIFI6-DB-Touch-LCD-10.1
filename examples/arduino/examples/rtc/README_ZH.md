# PCF85063A 实时时钟

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 PCF85063A 实时时钟（I2C 0x51），每秒打印一次时间；保存的时间无效时用编译时间初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `rtc.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

串口监视器每秒打印一次当前时间。

## 常见问题

- 需要强制初始化时把 `rtc_set_time_on_boot` 设为 `true`，用完后改回 `false`。
