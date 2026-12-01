# I2S 音频回环

[English](README.md) | [简体中文](README_ZH.md)

## 功能

配置 ES8389 编解码器（I2C 0x10），以 48 kHz、16 位立体声把麦克风声音转发到扬声器。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个接在扬声器接口上的扬声器

## 怎么运行

1. 安装仓库 README 所列版本的 Arduino-ESP32，并按 [Arduino 指南](../../../../README_ZH.md) 安装板卡文件。
2. 在「工具 → 开发板」选择 **ESP32P4 Dev Module** 并选择开发板串口，将 **Chip Variant** 设为 `postv3`、**PSRAM** 设为 **Enabled**、**Flash Size** 设为 **32MB**、**Partition Scheme** 设为 `app13M_data7M_32MB`（32MB 分区方案）。
3. 打开 `i2s.ino` 并上传，然后以 115200 波特率打开串口监视器。

## 预期现象

麦克风采集的声音从扬声器播放出来。

## 常见问题

- 降低扬声器音量以减少啸叫。
