# BOOT 按键

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取板载 BOOT 按键（`Key2`，`BOOT_PIN` = GPIO35，低电平有效），带软件消抖，串口输出按下、短按、长按（≥ 1000 ms）和释放事件。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `button.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

按下或长按板载 `Key2`（BOOT）按键时，串口监视器打印对应的短按、长按及释放事件。

## 常见问题

暂无。
