# MIPI-DSI 显示

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 `ESP32_Display_Panel` 初始化 JD9365 MIPI-DSI 屏幕（800 × 1280 RGB565，2 通道 1500 Mbps），显示测试图案。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `mipi_dsi.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

屏幕显示测试图案。

## 常见问题

- 请按 [Arduino 指南](../../../../README_ZH.md) 在 Arduino IDE 库管理器中安装 `ESP32_Display_Panel`、`ESP32_IO_Expander` 和 `esp-lib-utils`。
