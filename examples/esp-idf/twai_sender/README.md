# TWAI Sender

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Sends TWAI/CAN frames at 1 Mbit/s (TX GPIO22, RX GPIO21): a heartbeat on ID 0x7FF, multi-frame data on ID 0x100 and periodic emergency frames on ID 0x080.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A CAN bus with another node, for example a second board running `twai_listen_only`

## How to Run

```bash
idf.py set-target esp32p4 build flash monitor
```

## Expected Result

The serial monitor logs each heartbeat, data packet and emergency frame as it is sent.

## Troubleshooting

- `Bus-off detected` means no other node acknowledges the frames; check the wiring, termination and bitrate.
