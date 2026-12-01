# MIPI-CSI 摄像头

[English](README.md) | [简体中文](README_ZH.md)

## 功能

用 `esp_video` 采集 MIPI-CSI 摄像头画面，并显示在 10.1 英寸屏幕上；屏幕、背光和摄像头由 `esp_board_manager` 初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个 OV5647 MIPI-CSI 摄像头模组（或 `esp_video` 支持的其他传感器）

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

屏幕实时显示摄像头画面。

## 常见问题

- 使用 OV5647 以外的传感器时，在 menuconfig 的 **Espressif Camera Sensors** 中选择对应型号并匹配输出格式。
- 本示例需要 ESP-IDF v5.5.6 或更高版本。
- 运行 `idf.py bmgr` 前删除旧的 `sdkconfig`，否则板级默认配置不会生效。
