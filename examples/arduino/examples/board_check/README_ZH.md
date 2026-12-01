# 开发板检查

[English](README.md) | [简体中文](README_ZH.md)

## 功能

启动时打印 Arduino-ESP32 Core 版本、ESP-IDF 目标和版本、芯片型号与版本、SoC 特性、CPU 信息、Flash 容量、PSRAM 状态以及内部堆内存统计。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `board_check.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

串口监视器先显示启动诊断信息，随后每 5 秒打印一条 `alive` 日志，显示当前剩余的内部堆内存和 PSRAM。

## 常见问题

暂无。
