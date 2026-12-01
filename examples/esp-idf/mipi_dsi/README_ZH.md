# MIPI-DSI 色条

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 2 通道 MIPI-DSI 初始化 10.1 英寸 800 × 1280 JD9365 屏幕，显示硬件生成的竖向色条，屏幕和背光由 `esp_board_manager` 初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

背光点亮，屏幕显示竖向色条；日志打印 `Display jd9365: 800x1280, 16 bpp`。

## 常见问题

- 本示例需要 ESP-IDF v5.5.6 或更高版本。
- 运行 `idf.py bmgr` 前删除旧的 `sdkconfig`，否则板级默认配置不会生效。
