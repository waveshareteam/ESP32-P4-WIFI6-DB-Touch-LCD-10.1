# TWAI 只听节点

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以正常模式接收 1 Mbit/s 的全部 TWAI/CAN 帧（TX GPIO22，RX GPIO21）并打印，会向其他节点发送应答（ACK），但不主动发送数据帧。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一条 1 Mbit/s 的 CAN 总线及另一个节点，例如另一块运行 `twai_sender` 的开发板

## 怎么运行

```bash
idf.py set-target esp32p4 build flash monitor
```

## 预期现象

每收到一帧，串口监视器打印一行 `RX:`，包含时间戳、ID 和数据。

## 常见问题

- 本示例虽名为 `twai_listen_only`，但实际以正常模式（`enable_listen_only = false`）运行并发送 ACK，可直接与单个 `twai_sender` 节点通信；若收不到帧，请检查 CAN 接线、终端电阻和波特率。
