# TWAI 接收

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以只听模式接收 500 kbit/s 的 CAN 帧并打印，接受所有 ID。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一条 500 kbit/s 的正常工作的 CAN 总线

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `twai.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

每收到一帧就打印其 ID 和数据。

## 常见问题

- 本草图只监听，总线上需要有其他会应答的节点。
