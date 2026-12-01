# 硬件控制台

[English](README.md) | [简体中文](README_ZH.md)

## 功能

提供 Linux 风格命令的串口控制台，可操作 I2C 总线、microSD、U 盘、Wi-Fi 和 iperf、屏幕和触摸、摄像头、音频、排针 GPIO、RS232、RS485 和 CAN，输入 `help` 查看全部命令。任何命令都可以用 `watch` 在后台循环执行；`test all` 会运行可自动判断结果的检查项并打印结果表。各命令的用法和对应引脚见[命令说明](docs/commands_ZH.md)。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 仅对应命令需要：microSD 卡、U 盘、OV5647 摄像头、扬声器、RS232/RS485/CAN 设备，以及 Wi-Fi 热点和装有 iperf 2 的电脑

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

串口监视器打印 `ESP32-P4-WIFI6-DB-Touch-LCD-10.1 hardware console` 和 `waveshare>` 提示符。外设在第一次被命令使用时才初始化，例如 `i2cdetect` 会列出板载 I2C 器件，`fbtest colorbar` 会在屏幕上显示色条。

## 常见问题

- Wi-Fi 命令需要先给 ESP32-C5-MINI-1 烧录一次 [`firmware`](../../../firmware/README_ZH.md) 中的 `*_C5-Hosted_*.bin` 固件；iperf 使用 iperf 2 协议，不兼容 iperf3。
- `mount -t sd -o freq=40` 需要支持高速模式的存储卡。
- `watch`、`alsaloop`、`evtest`、`v4l2-ctl --stream` 等后台命令会一直运行，用 `kill` 停止。
