# RS485 回环

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以半双工模式把 RS485 总线上收到的数据发回，使用 UART1，115200 波特率（TX GPIO27，RX GPIO26，方向 GPIO34），串口由 `esp_board_manager` 按 `uart_485` 外设初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个连接到 A/B 端子的 USB 转 RS485 转换器

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

空闲时 RS485 终端会收到 `.`；从终端发送的消息会被发回，串口日志显示 `Received N bytes`。

## 常见问题

- 收不到 `.` 时，检查 A/B 接线和终端电阻开关。
- 本示例需要 ESP-IDF v5.5.6 或更高版本。
- 运行 `idf.py bmgr` 前删除旧的 `sdkconfig`，否则板级默认配置不会生效。
