# GPIO 监视器

[English](README.md) | [简体中文](README_ZH.md)

## 功能

在 10.1 英寸屏幕上用 LVGL 网格实时显示扩展排针 GPIO 的电平，屏幕、触摸和背光由 `esp_board_manager` 初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

屏幕上每个被监视的 GPIO 显示为一张卡片，卡片随引脚电平实时变化。

## 常见问题

- 引脚默认处于输入模式；切换为输出前，确认该引脚没有被屏幕、触摸、摄像头或其他外设占用。
- 本示例需要 ESP-IDF v5.5.6 或更高版本。
- 运行 `idf.py bmgr` 前删除旧的 `sdkconfig`，否则板级默认配置不会生效。
