# I2S Codec

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Plays an embedded PCM clip in a loop through the ES8389 codec, or in echo mode plays the microphone back through the speaker; devices are initialized by `esp_board_manager`.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A speaker connected to the speaker connector

## How to Run

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_p4_wifi6_db_touch_lcd_10_1
idf.py build flash monitor
```

## Expected Result

The speaker plays the embedded music in a loop; in echo mode it plays what the microphone picks up.

## Troubleshooting

- Select the mode, volume and microphone gain under **Example Configuration** in menuconfig.
- Echo mode has no echo cancellation; keep the volume low to avoid feedback.
