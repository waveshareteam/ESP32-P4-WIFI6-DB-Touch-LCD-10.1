# microSD 卡

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 4 线 SDMMC 挂载 microSD 卡，打印卡和文件系统容量，然后写入并读回 `/arduino_test.txt`。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一张 microSD 卡

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `sdmmc.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

串口监视器显示卡容量和从测试文件读回的内容。

## 常见问题

- 上电或复位前插入存储卡。
