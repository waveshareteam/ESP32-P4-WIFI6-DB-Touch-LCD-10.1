# TWAI Listen Only

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receives all TWAI/CAN frames at 1 Mbit/s in normal mode (TX GPIO22, RX GPIO21), sending ACKs to other nodes without transmitting frames.

## Hardware Required

- ESP32-P4-WIFI6-DB-Touch-LCD-10.1 development board
- A CAN bus at 1 Mbit/s with another node, such as a second board running `twai_sender`

## How to Run

```bash
idf.py set-target esp32p4 build flash monitor
```

## Expected Result

The serial monitor prints one `RX:` line per received frame with its timestamp, ID and data.

## Troubleshooting

- Although named `twai_listen_only`, this example runs in normal mode (`enable_listen_only = false`) and sends ACKs, so it can communicate directly with a single `twai_sender` node. If no frames are received, check the CAN wiring, termination, and bitrate.
