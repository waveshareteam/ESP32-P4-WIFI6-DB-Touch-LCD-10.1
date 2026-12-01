# MIPI-CSI 摄像头

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 `ESP_Video` 采集 OV5647 摄像头画面，并通过草图自带的 DSI 驱动显示在 800 × 1280 JD9365 屏幕上。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个 OV5647 MIPI-CSI 摄像头模组

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `mipi_csi.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

屏幕实时显示摄像头画面。

## 常见问题

- 检测到 OV5647 之前，日志可能会出现其他传感器型号探测失败的信息。
