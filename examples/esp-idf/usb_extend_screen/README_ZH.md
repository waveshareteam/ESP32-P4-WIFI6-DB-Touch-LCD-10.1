# USB 扩展屏

[English](README.md) | [简体中文](README_ZH.md)

## 功能

把开发板变成 Windows 的 USB 扩展屏，支持触摸输入和音频，屏幕由 `esp_board_manager` 初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一台安装了 [windows_driver](windows_driver/README_ZH.md) 驱动的 Windows 电脑
- 一个扬声器（可选）

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

将高速 USB 口连接到电脑后，Windows 识别出新的显示器，开发板显示扩展桌面。

## 常见问题

- 本示例要求 ESP-IDF v5.5.6 或更高版本。
