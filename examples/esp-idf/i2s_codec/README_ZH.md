# I2S 编解码器

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ES8389 编解码器循环播放内置的 PCM 音频；在回声模式下把麦克风声音实时从扬声器播放。设备由 `esp_board_manager` 初始化。

## 硬件需求

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 开发板
- 一个接在扬声器接口上的扬声器

## 怎么运行

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## 预期现象

扬声器循环播放内置音乐；回声模式下播放麦克风采集到的声音。

## 常见问题

- 在 menuconfig 的 **Example Configuration** 中选择模式、音量和麦克风增益。
- 回声模式没有回声消除，请降低音量以免啸叫。
