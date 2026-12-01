<div align="center">
  <h1>ESP32-P4-WIFI6-DB-Touch-LCD-10.1</h1>
  <p><strong>ESP32-P4NRW32X development board with an ESP32-C5-MINI-1 Wi-Fi 6 coprocessor and a 10.1-inch 800 × 1280 MIPI-DSI capacitive touch display</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-p4-wifi6-db-touch-lcd-10.1.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/releases/latest">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a>
  </p>
</div>

---

## ✨ Overview

ESP32-P4-WIFI6-DB-Touch-LCD-10.1 combines an ESP32-P4NRW32X with an ESP32-C5-MINI-1 Wi-Fi 6 and Bluetooth LE coprocessor over SDIO, and a 10.1-inch MIPI-DSI touch display. This repository provides ESP-IDF and Arduino examples, the ESP-Brookesia factory firmware source and the board's Board Manager definition.

| Feature | Device / interface |
| --- | --- |
| MCU | ESP32-P4NRW32X |
| Memory | 32 MB Flash (GD25Q256EYIGR), 32 MB PSRAM (in package) |
| Wireless | ESP32-C5-MINI-1 · ESP-Hosted SDIO · Wi-Fi 6 · Bluetooth LE |
| Display | 10.1-inch, 800 × 1280, MIPI-DSI, JD9365 |
| Touch | GT911, I2C |
| Camera | MIPI-CSI |
| Audio | ES8389 codec, two microphones, dual speaker amplifiers, headset jack |
| Real-time clock | PCF85063A, I2C |
| Interfaces | microSD (SDMMC), USB Host, TWAI/CAN, RS232, RS485, GPIO headers |
| Board support | Board Manager board `esp32_p4_wifi6_db_touch_lcd_10_1` (`waveshare/waveshare_boards`) |

## 📦 Quick Start

The fastest way to try an example is a ready-to-flash package from the
[latest release](https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/releases/latest).

1. Download the `*-combined.zip` package for the example and framework version you need.
2. Extract the archive and install esptool with `python -m pip install esptool`.
3. Connect the board over USB.
4. Run `flash_combined.bat COMx` on Windows or `./flash_combined.sh /dev/ttyACM0` on Linux.
5. Reset the board if it does not restart automatically.

Factory firmware: download the file with `FactoryOnly` in its name from [`firmware`](firmware/); the source code is in [`examples/factory`](examples/factory/).

## 🧪 Examples

### ESP-IDF

| Example | Main feature |
| --- | --- |
| [board_check](examples/esp-idf/board_check/) | Chip, flash, PSRAM and heap information |
| [gpio_monitor](examples/esp-idf/gpio_monitor/) | GPIO input/output monitor with an LVGL UI |
| [hw_console](examples/esp-idf/hw_console/) | Serial console for the onboard peripherals |
| [i2c_tools](examples/esp-idf/i2c_tools/) | I2C scanning and console tools |
| [sdmmc](examples/esp-idf/sdmmc/) | microSD card access |
| [uart_rs232](examples/esp-idf/uart_rs232/) | RS232 echo |
| [uart_rs485](examples/esp-idf/uart_rs485/) | RS485 half-duplex echo |
| [twai_sender](examples/esp-idf/twai_sender/) | TWAI/CAN sender node |
| [twai_listen_only](examples/esp-idf/twai_listen_only/) | TWAI/CAN listen-only node |
| [mipi_dsi](examples/esp-idf/mipi_dsi/) | MIPI-DSI LCD color bars |
| [mipi_csi](examples/esp-idf/mipi_csi/) | MIPI-CSI camera capture and display |
| [lvgl_demo](examples/esp-idf/lvgl_demo/) | LVGL benchmark on the JD9365 display |
| [lvgl_v8_demo](examples/esp-idf/lvgl_v8_demo/) | LVGL v8 benchmark on the JD9365 display |
| [rtc](examples/esp-idf/rtc/) | PCF85063A real-time clock |
| [i2s_codec](examples/esp-idf/i2s_codec/) | ES8389 audio playback and recording |
| [usb_extend_screen](examples/esp-idf/usb_extend_screen/) | USB extended display for Windows |
| [wifi_sta](examples/esp-idf/wifi_sta/) | ESP32-C5 ESP-Hosted Wi-Fi station |
| [bleprph_gatt](examples/esp-idf/bleprph_gatt/) | ESP-Hosted BLE peripheral with a GATT service |

### Arduino

| Example | Main feature |
| --- | --- |
| [board_check](examples/arduino/examples/board_check/) | Chip, flash, PSRAM and memory information |
| [button](examples/arduino/examples/button/) | On-board BOOT button press detection |
| [gpio](examples/arduino/examples/gpio/) | GPIO control |
| [i2c](examples/arduino/examples/i2c/) | I2C device scanning |
| [i2s](examples/arduino/examples/i2s/) | ES8389 audio loopback |
| [lvgl_demo](examples/arduino/examples/lvgl_demo/) | LVGL v8 benchmark on the JD9365 display |
| [mipi_csi](examples/arduino/examples/mipi_csi/) | Camera capture and display |
| [mipi_dsi](examples/arduino/examples/mipi_dsi/) | LCD initialization and color bars |
| [rtc](examples/arduino/examples/rtc/) | PCF85063A time access |
| [sdmmc](examples/arduino/examples/sdmmc/) | microSD file access |
| [touch](examples/arduino/examples/touch/) | GT911 multi-touch drawing on the JD9365 display |
| [twai](examples/arduino/examples/twai/) | TWAI/CAN reception |
| [rs232](examples/arduino/examples/rs232/) | USB serial to RS232 bridge |
| [rs485](examples/arduino/examples/rs485/) | USB serial to RS485 bridge |

The sketches target the **ESP32P4 Dev Module** board in Arduino-ESP32 `3.3.13` (32 MB flash, PSRAM enabled).

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v5.5.6`, `v6.1.1` | 18 |
| Arduino-ESP32 | `3.3.13` | 14 |

## 📚 Resources

- [Product page](https://www.waveshare.com/esp32-p4-wifi6-db-touch-lcd-10.1.htm)

## 🤝 Support

- Example or repository problem: [open an issue](https://github.com/waveshareteam/ESP32-P4-WIFI6-DB-Touch-LCD-10.1/issues/new/choose).
- Product usage, hardware or order questions: [Waveshare support](https://service.waveshare.com/).

## 📄 License

Apache License 2.0. See [LICENSE](LICENSE).
