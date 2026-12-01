<div align="center">
  <h1>ESP32-P4-WIFI6-DB-Touch-LCD-10.1</h1>
  <p><strong>搭载 ESP32-P4NRW32X 和 ESP32-C5-MINI-1 Wi-Fi 6 协处理器，配备 10.1 英寸 800 × 1280 MIPI-DSI 电容触摸屏的开发板</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-p4-wifi6-db-touch-lcd-10.1.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/releases/latest">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a>
  </p>
</div>

---

## ✨ 概述

ESP32-P4-WIFI6-DB-Touch-LCD-10.1 以 ESP32-P4NRW32X 为主控，通过 SDIO 连接 ESP32-C5-MINI-1 Wi-Fi 6 和低功耗蓝牙协处理器，并配备 10.1 英寸 MIPI-DSI 触摸屏。本仓库提供 ESP-IDF 和 Arduino 示例、ESP-Brookesia 出厂固件源码以及开发板的 Board Manager 板卡定义。

| 功能 | 器件或接口 |
| --- | --- |
| MCU | ESP32-P4NRW32X |
| 存储器 | 32 MB Flash（GD25Q256EYIGR），32 MB PSRAM（合封） |
| 无线 | ESP32-C5-MINI-1 · ESP-Hosted SDIO · Wi-Fi 6 · 低功耗蓝牙 |
| 显示 | 10.1 英寸，800 × 1280，MIPI-DSI，JD9365 |
| 触摸 | GT911，I2C |
| 摄像头 | MIPI-CSI |
| 音频 | ES8389 编解码器、双麦克风、双路扬声器功放、耳机接口 |
| 实时时钟 | PCF85063A，I2C |
| 接口 | microSD（SDMMC）、USB Host、TWAI/CAN、RS232、RS485、GPIO 排针 |
| 板级支持 | Board Manager 板卡 `esp32_p4_wifi6_db_touch_lcd_10_1`（`waveshare/waveshare_boards`） |

## 📦 快速开始

体验示例最快的方法是使用[最新版本](https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/releases/latest)中打包好的可烧录固件。

1. 下载所需示例和框架版本对应的 `*-combined.zip`。
2. 解压后通过 `python -m pip install esptool` 安装 esptool。
3. 通过 USB 连接开发板。
4. Windows 运行 `flash_combined.bat COMx`，Linux 运行 `./flash_combined.sh /dev/ttyACM0`。
5. 如果开发板未自动重启，请手动复位。

出厂固件：在 [`firmware`](firmware/README_ZH.md) 目录下载文件名带 `FactoryOnly` 的文件，源码位于 [`examples/factory`](examples/factory/README_ZH.md)。

## 🧪 示例

### ESP-IDF

| 示例 | 主要功能 |
| --- | --- |
| [board_check](examples/esp-idf/board_check/README_ZH.md) | 芯片、Flash、PSRAM 和堆内存信息 |
| [gpio_monitor](examples/esp-idf/gpio_monitor/README_ZH.md) | GPIO 输入/输出监视（LVGL 界面） |
| [hw_console](examples/esp-idf/hw_console/README_ZH.md) | 板载外设串口控制台 |
| [i2c_tools](examples/esp-idf/i2c_tools/README_ZH.md) | I2C 扫描和控制台工具 |
| [sdmmc](examples/esp-idf/sdmmc/README_ZH.md) | microSD 卡读写 |
| [uart_rs232](examples/esp-idf/uart_rs232/README_ZH.md) | RS232 回环收发 |
| [uart_rs485](examples/esp-idf/uart_rs485/README_ZH.md) | RS485 半双工回环收发 |
| [twai_sender](examples/esp-idf/twai_sender/README_ZH.md) | TWAI/CAN 发送节点 |
| [twai_listen_only](examples/esp-idf/twai_listen_only/README_ZH.md) | TWAI/CAN 只听节点 |
| [mipi_dsi](examples/esp-idf/mipi_dsi/README_ZH.md) | MIPI-DSI LCD 测试色条 |
| [mipi_csi](examples/esp-idf/mipi_csi/README_ZH.md) | MIPI-CSI 摄像头采集和显示 |
| [lvgl_demo](examples/esp-idf/lvgl_demo/README_ZH.md) | JD9365 屏幕上的 LVGL 性能测试 |
| [lvgl_v8_demo](examples/esp-idf/lvgl_v8_demo/README_ZH.md) | JD9365 屏幕上的 LVGL v8 性能测试 |
| [rtc](examples/esp-idf/rtc/README_ZH.md) | PCF85063A 实时时钟 |
| [i2s_codec](examples/esp-idf/i2s_codec/README_ZH.md) | ES8389 音频播放和录音 |
| [usb_extend_screen](examples/esp-idf/usb_extend_screen/README_ZH.md) | Windows USB 扩展屏 |
| [wifi_sta](examples/esp-idf/wifi_sta/README_ZH.md) | ESP32-C5 ESP-Hosted Wi-Fi STA |
| [bleprph_gatt](examples/esp-idf/bleprph_gatt/README_ZH.md) | ESP-Hosted BLE 外设和 GATT 服务 |

### Arduino

| 示例 | 主要功能 |
| --- | --- |
| [board_check](examples/arduino/examples/board_check/README_ZH.md) | 芯片、Flash、PSRAM 和内存信息 |
| [button](examples/arduino/examples/button/README_ZH.md) | 板载 BOOT 按键检测 |
| [gpio](examples/arduino/examples/gpio/README_ZH.md) | GPIO 控制 |
| [i2c](examples/arduino/examples/i2c/README_ZH.md) | I2C 设备扫描 |
| [i2s](examples/arduino/examples/i2s/README_ZH.md) | ES8389 音频回环 |
| [lvgl_demo](examples/arduino/examples/lvgl_demo/README_ZH.md) | JD9365 屏幕上的 LVGL v8 性能测试 |
| [mipi_csi](examples/arduino/examples/mipi_csi/README_ZH.md) | 摄像头采集和显示 |
| [mipi_dsi](examples/arduino/examples/mipi_dsi/README_ZH.md) | LCD 初始化和测试色条 |
| [rtc](examples/arduino/examples/rtc/README_ZH.md) | PCF85063A 时间读写 |
| [sdmmc](examples/arduino/examples/sdmmc/README_ZH.md) | microSD 文件读写 |
| [touch](examples/arduino/examples/touch/README_ZH.md) | JD9365 屏幕上的 GT911 多点触摸画板 |
| [twai](examples/arduino/examples/twai/README_ZH.md) | TWAI/CAN 接收 |
| [rs232](examples/arduino/examples/rs232/README_ZH.md) | USB 串口与 RS232 桥接 |
| [rs485](examples/arduino/examples/rs485/README_ZH.md) | USB 串口与 RS485 桥接 |

草图使用 Arduino-ESP32 `3.3.13` 中的 **ESP32P4 Dev Module** 开发板配置（32 MB Flash，启用 PSRAM）。

## 🛠️ 开发环境

| 开发框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v5.5.6`、`v6.1.1` | 18 |
| Arduino-ESP32 | `3.3.13` | 14 |

## 📚 资料

- [产品页](https://www.waveshare.com/esp32-p4-wifi6-db-touch-lcd-10.1.htm)

## 🤝 支持

- 示例或仓库问题：[提交 issue](https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/issues/new/choose)。
- 产品使用、硬件或订单问题：[微雪技术支持](https://service.waveshare.com/)。

## 📄 许可证

Apache License 2.0，详见 [LICENSE](LICENSE)。
