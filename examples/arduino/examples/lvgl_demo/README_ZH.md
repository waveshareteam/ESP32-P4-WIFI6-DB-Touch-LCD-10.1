# LVGL 基准测试（Benchmark）

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 `ESP32_Display_Panel` 与 `LVGL v8.4` 驱动 JD9365 MIPI-DSI 屏幕（`800 × 1280`）和 GT911 电容触摸，运行 LVGL 官方 `lv_demo_benchmark()` 性能基准测试。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板（连接 10.1 英寸触摸屏）

## 怎么运行

1. 按 [Arduino 指南](../../../../README_ZH.md) 安装 Arduino-ESP32 `3.3.13`、板卡支持以及依赖库（`ESP32_Display_Panel`、`ESP32_IO_Expander`、`esp-lib-utils`、`lvgl`），并将本目录下的 `lv_conf.h` 复制到 Arduino `libraries` 目录中与 `lvgl` 文件夹同级。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `lvgl_demo.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

屏幕运行 LVGL 各项图形基准测试，测试结束后在屏幕和串口输出帧率汇总。

## 常见问题

- 若编译提示找不到 `lv_conf.h`，请确认已将本目录下的 `lv_conf.h` 复制到 Arduino `libraries` 目录中与 `lvgl` 同级，且 `lv_conf.h` 中已启用 `#define LV_USE_DEMO_BENCHMARK 1`。
