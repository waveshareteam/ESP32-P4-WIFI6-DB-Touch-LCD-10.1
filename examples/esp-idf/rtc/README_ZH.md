# PCF85063A 实时时钟

[English](README.md) | [简体中文](README_ZH.md)

## 功能

测试 PCF85063A 实时时钟（I2C 0x51，INT GPIO20）：时间日期读写、Offset 和 RAM 寄存器、闹钟、定时器和软件复位，之后每秒打印一次时间。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

```bash
idf.py set-target esp32p4 build flash monitor
```

## 预期现象

串口监视器逐项打印测试结果，之后每秒打印一次当前 RTC 时间。

## 常见问题

- 闹钟和定时器测试会等待 GPIO20 中断，这两步日志会停顿几秒。
