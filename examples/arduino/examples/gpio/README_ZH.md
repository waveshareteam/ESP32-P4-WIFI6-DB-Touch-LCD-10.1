# GPIO 控制台

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过基于 Arduino-ESP32 `Console` 库的串口命令配置、写入和读取 GPIO。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `gpio.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

以换行结尾输入 `help` 会列出命令；`gpio mode 2 out`、`gpio write 2 0`、`gpio read 2` 可操作引脚。

## 常见问题

- 写引脚前先配置模式，避免操作板载外设占用的引脚。
