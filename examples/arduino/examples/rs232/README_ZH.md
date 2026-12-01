# RS232 桥接

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 USB 串口监视器和板载 RS232 收发器之间转发数据；RS232 侧为 9600 8N1（TX GPIO28，RX GPIO29）。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个连接到 RS232 端子的 RS232 设备或转换器

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `rs232.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

在串口监视器输入的文字出现在 RS232 设备上，设备发来的数据显示在串口监视器中。

## 常见问题

暂无。
