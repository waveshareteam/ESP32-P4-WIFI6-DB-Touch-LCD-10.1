# TWAI 发送节点

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以 1 Mbit/s 发送 TWAI/CAN 帧（TX GPIO22，RX GPIO21）：ID 0x7FF 心跳、ID 0x100 多帧数据，以及周期性的 ID 0x080 紧急帧。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一条连接了其他节点的 CAN 总线，例如另一块运行 `twai_listen_only` 的开发板

## 怎么运行

```bash
idf.py set-target esp32p4 build flash monitor
```

## 预期现象

串口监视器打印每次发送的心跳、数据包和紧急帧。

## 常见问题

- 出现 `Bus-off detected` 说明没有节点应答；检查接线、终端电阻和波特率。
