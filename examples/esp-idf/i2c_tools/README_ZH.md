# I2C 工具

[English](README.md) | [简体中文](README_ZH.md)

## 功能

提供串口控制台，可用 `i2cconfig`、`i2cdetect`、`i2cget`、`i2cset` 和 `i2cdump` 命令测试 I2C 器件。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

```bash
idf.py set-target esp32p4 build flash monitor
```

## 预期现象

执行 `i2cconfig --sda=7 --scl=8` 后，`i2cdetect` 会列出板载 ES8389 和 PCF85063A 的地址。

## 常见问题

- 先执行 `i2cconfig` 再执行其他命令，启动时不会自动配置总线。
