# 开发板检查

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过串口打印芯片型号和版本、Flash、PSRAM 和堆内存信息，之后每 5 秒打印一次 `alive`。建议作为第一个示例，用于确认工具链、烧录和串口监视器正常。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

```bash
idf.py set-target esp32p4 build flash monitor
```

## 预期现象

串口监视器显示芯片、Flash 和 PSRAM 信息，之后每 5 秒打印一次 `alive`。

## 常见问题

- ESP32-P4 早于 rev v3.0 的工程样片需要在 `idf.py menuconfig` 中启用 `CONFIG_ESP32P4_SELECTS_REV_LESS_V3`，并完整重新编译。
