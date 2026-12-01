# GT911 电容触摸画板

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 `ESP32_Display_Panel` 初始化 JD9365 MIPI-DSI 屏幕（`800 × 1280`）与 GT911 电容触摸控制器，支持在屏幕上直接用手指多点画线，按下板载 `BOOT`（`Key2`）按键清屏。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板（连接 10.1 英寸触摸屏）

## 怎么运行

1. 按 [Arduino 指南](../../../../README_ZH.md) 安装 Arduino-ESP32 `3.3.13`、板级文件以及依赖库（`ESP32_Display_Panel`、`ESP32_IO_Expander`、`esp-lib-utils`）。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `touch.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

屏幕上电清屏为黑色，手指在屏幕上滑动即可绘制彩色线条，按下板载 `BOOT` 按键可清空画布。

## 常见问题

- 若编译提示找不到 `esp_display_panel.hpp`，请先按 [Arduino 指南](../../../../README_ZH.md) 配置 `ESP32_Display_Panel` 及其依赖库。
- 若触摸无响应，请断电检查触摸排线（`J1`）是否插紧。
