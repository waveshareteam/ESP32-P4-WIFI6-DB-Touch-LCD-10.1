# RS232 回环

[English](README.md) | [简体中文](README_ZH.md)

## 功能

把 RS232 接口收到的数据原样发回，使用 UART2，115200 波特率（TX GPIO28，RX GPIO29），串口由 `esp_board_manager` 按 `uart_232` 外设初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个连接到 RS232 端子的 RS232 串口转换器

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

在 RS232 转换器连接的终端中输入的字符会回显到同一终端。

## 常见问题

- 回显出现在 RS232 终端上，而不是烧录用的 USB 串口监视器中。
- 本示例需要 ESP-IDF v5.5.6 或更高版本。
- 运行 `idf.py bmgr` 前删除旧的 `sdkconfig`，否则板级默认配置不会生效。
