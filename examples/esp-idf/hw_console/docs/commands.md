# hw_console Command Reference

[English](commands.md) | [简体中文](commands_ZH.md)

This document describes the commands of the [hw_console](../README.md) example and the hardware interfaces they use on the ESP32-P4-WIFI6-DB-Touch-LCD-10.1.

## Conventions

- The serial port runs at 115200 8N1 with the prompt `waveshare>`. Type `help` for the full command list.
- In the examples, the text after `waveshare>` is the command to type; the other lines are sample output and vary by board and peripheral.
- No peripheral is initialized at boot; each one is initialized by the first command that uses it.
- List background jobs with `jobs` and stop them with `kill <id>` or `kill all`. Background jobs print a statistics line (`iter` / `err` / `MB/s`) every five seconds.
- `watch <command>` runs the command once in the foreground and, if it succeeds, repeats it in the background, which is useful for probing signals with an oscilloscope. Several background jobs can run at once.

| Section | Feature | Peripherals needed |
|---|---|---|
| [1](#1-system-information-and-nvs) | System information, NVS | — |
| [2](#2-i2c) | I2C | — |
| [3](#3-sd-card) | SD card | microSD card |
| [4](#4-usb-host) | USB Host | USB stick |
| [5](#5-wi-fi-and-iperf) | Wi-Fi and iperf | Wi-Fi access point, PC with iperf 2 |
| [6](#6-display-backlight-and-touch) | Display, backlight and touch | — |
| [7](#7-camera) | Camera | OV5647 MIPI-CSI camera |
| [8](#8-audio) | Audio | Speaker; recording needs a microSD card |
| [9](#9-expansion-header-gpio) | Expansion header GPIO | Multimeter or oscilloscope (optional) |
| [10](#10-rs232) | RS232 | USB-to-RS232 adapter |
| [11](#11-rs485) | RS485 | USB-to-RS485 adapter |
| [12](#12-can) | CAN | USB-CAN analyzer, 120 Ω termination |
| [13](#13-result-summary) | Result summary | — |
| [14](#14-signal-probe-points) | Signal probe points | Oscilloscope or logic analyzer |

## 1. System Information and NVS

```
waveshare> uname -a
chip:      ESP32-P4 rev v3.x, 2 core(s)
idf:       v6.x
flash:     32 MB
psram:     32 MB
base mac:  xx:xx:xx:xx:xx:xx
waveshare> free                 # heap usage
waveshare> nvs test             # read and write the boot counter in NVS
nvs ok, boot_count=1
waveshare> reboot
```

## 2. I2C

| Signal | Pin |
|---|---|
| SDA | GPIO7 |
| SCL | GPIO8 |

Devices on the bus:

| Device | 7-bit address |
|---|---|
| ES8389 audio codec | `0x10` |
| GT911 touch | `0x5d` or `0x14` |
| PCF85063A real-time clock | `0x51` |
| Camera SCCB | Depends on the camera module |

The backlight is driven by PWM on GPIO30, not over I2C.

```
waveshare> i2cconfig --freq 100000          # SCL frequency, 100000 or 400000
waveshare> i2cdetect                        # scan the bus
     0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f
10: 10 -- -- -- -- -- -- -- -- -- -- -- -- -- -- --
50: -- 51 -- -- -- -- -- -- -- -- -- -- -- 5d -- --
waveshare> i2cget -c 0x10 -r 0x00 -l 4      # read registers
waveshare> i2cset -c 0x10 -r 0x00 0x12      # write a register
waveshare> i2cdump -c 0x10                  # dump registers 0x00-0xff
waveshare> watch i2cget -c 0x10 -r 0x00     # read in a background loop to probe SCL/SDA
```

`i2cdetect` performs a real 1-byte read at each address, so the scan runs at the frequency set by `i2cconfig`.

## 3. SD Card

| Signal | Pin |
|---|---|
| CLK | GPIO43 |
| CMD | GPIO44 |
| D0–D3 | GPIO39–GPIO42 |
| Power enable | GPIO45 (active low) |

```
waveshare> mount -t sd -o freq=20 /sdcard            # mount at 20 MHz; freq=40 is also available
requested 20 MHz, negotiated 20000 kHz
waveshare> df
waveshare> ls /sdcard
waveshare> dd if=/dev/urandom of=/sdcard/t.bin bs=64k count=512   # write 32 MB of random data and time it
waveshare> dd if=/sdcard/t.bin of=/dev/null bs=64k                # read back, verify and time it
33554432 bytes, 1.6 s, 20.0 MB/s  verify ok
waveshare> umount /sdcard
```

- `freq=40` needs a card that supports high-speed mode; `mount` prints the negotiated clock.
- `dd` overwrites a file of the same name on the card.

## 4. USB Host

After inserting a USB stick:

```
waveshare> lsusb
1 device(s) enumerated
MSC device at address 1 (not mounted; use: mount -t usb /usb)
waveshare> mount -t usb /usb
mounted at /usb
waveshare> dd if=/dev/urandom of=/usb/t.bin bs=64k count=1024
waveshare> dd if=/usb/t.bin of=/dev/null bs=64k
waveshare> umount /usb
```

## 5. Wi-Fi and iperf

Wi-Fi is provided by the ESP32-C5-MINI-1 coprocessor, connected to the ESP32-P4 over SDIO. Flash the coprocessor once with the `*_C5-Hosted_*.bin` firmware from [`firmware`](../../../../firmware/README.md) before use.

| Signal | Pin |
|---|---|
| SDIO CLK | GPIO18 |
| SDIO CMD | GPIO19 |
| SDIO D0–D3 | GPIO14–GPIO17 |
| C5 reset | GPIO54 |

```
waveshare> iwconfig wifi0 essid <SSID> key <password>
waveshare> ifup wifi0
wifi0: coprocessor fw x.y.z
wifi0: associated
wifi0: ip 192.168.1.51 mask 255.255.255.0 gw 192.168.1.1
waveshare> ifconfig
waveshare> iwconfig                 # RSSI and channel
waveshare> ping 192.168.1.1
waveshare> ifdown wifi0
```

Throughput uses the iperf 2 protocol; iperf3 on the PC is not compatible:

| Direction | Board command | PC command |
|---|---|---|
| Upload (board → PC) | `iperf -c <PC IP> -t 30` | `iperf -s` |
| Download (PC → board) | `iperf -s` | `iperf -c <board IP> -t 30` |

Add `-u` for UDP and stop iperf with `iperf -a`. If `ifup wifi0` reports `esp_hosted_init failed`, check that the coprocessor is flashed with the `*_C5-Hosted_*.bin` firmware.

## 6. Display, Backlight and Touch

The display is a 10.1-inch 800 × 1280 JD9365 MIPI-DSI portrait panel with GT911 touch.

```
waveshare> fbtest colorbar     # color bars: white yellow cyan green magenta red blue black
waveshare> fbtest red          # also green, blue, white, black
waveshare> fbtest checker      # 32 px black-and-white checkerboard
waveshare> backlight 50        # backlight brightness 0-100
waveshare> evtest              # touch drawing board (background job)
waveshare> kill <id>
```

`evtest` clears the screen to black and draws five red cross targets in the corners and the center. A touched target turns green, finger movements leave strokes, and each finger draws in a different color. To clear the screen, `kill <id>` and run it again.

## 7. Camera

```
waveshare> v4l2-ctl --stream   # live preview on the display (background job); prints the frame count every 5 s
waveshare> v4l2-ctl --stop
```

## 8. Audio

| Signal | Pin | Direction |
|---|---|---|
| SCLK | GPIO12 | ESP32-P4 → codec |
| WS | GPIO10 | ESP32-P4 → codec |
| DOUT | GPIO9 | ESP32-P4 → codec |
| DIN | GPIO11 | codec → ESP32-P4 |
| Amplifier enable | GPIO53 | ESP32-P4 → amplifier |

By default the ES8389 does not use MCLK (GPIO13 is not connected) and derives its clock from SCLK.

```
waveshare> speaker-test                  # 1 kHz sine at 48 kHz (background job)
waveshare> speaker-test -f 440           # another frequency
waveshare> amixer set Master 80          # playback volume 0-100, applied immediately
waveshare> kill all
waveshare> mount -t sd /sdcard
waveshare> arecord -d 5 /sdcard/rec.wav  # record 5 s and print the peak of both microphones
mic peak: FL=... FR=...
waveshare> aplay /sdcard/rec.wav         # play a wav, mp3, aac, m4a or flac file
waveshare> alsaloop                      # microphone loopback: left mic to left channel, right mic to right channel
waveshare> amixer set Capture 30         # microphone gain 0-60 dB
waveshare> amixer                        # show the current volume and gain
waveshare> kill <id>
```

`alsaloop` has no echo cancellation; a high volume causes acoustic feedback.

## 9. Expansion Header GPIO

| Connector | Pin → GPIO |
|---|---|
| P1 | 3 → GPIO24, 4 → GPIO25, 5 → GPIO51, 6 → GPIO50, 7 → GPIO49, 8 → GPIO36, 9 → GPIO33, 10 → GPIO32, 11 → GPIO5, 12 → GPIO4, 13 → GPIO3, 14 → GPIO2 |
| P4 | 2 → GPIO47, 3 → GPIO46, 4 → GPIO48 |

- GPIO24 / GPIO25 are also the D− / D+ of the USB 1.1 Full-Speed PHY.
- GPIO36 is a strapping pin; do not connect loads that change its level at power-up.
- GPIO32, GPIO33, GPIO49 and GPIO50 pass through a TXB0104 level shifter; H8 selects the header-side voltage.
- The P4 connector is not populated by default.

Bulk operations:

```
waveshare> gpioinfo              # list the header pin of each GPIO
waveshare> gpioset all=1         # drive all pins high
waveshare> gpioset all=0         # drive all pins low
waveshare> gpioset --blink all   # 1 Hz square wave on all pins (background job)
waveshare> kill <id>
waveshare> gpioget all           # switch all pins to pull-up input and read them
```

Each pin is mapped to the files `/gpio<N>/value` and `/gpio<N>/direction`; no export is needed, and writing `value` switches the pin to output:

```
waveshare> ls /                         # gpio2 gpio3 ... gpio51
waveshare> echo 1 > /gpio4/value        # drive high
waveshare> cat /gpio4/value             # read the level
waveshare> echo in > /gpio4/direction   # back to pull-up input
waveshare> cat /gpio4/direction         # prints in or out
```

## 10. RS232

| Signal | P2 terminal | ESP32-P4 |
|---|---|---|
| RS232_T | 7 | UART2 TX, GPIO28 |
| RS232_R | 6 | UART2 RX, GPIO29 |
| SGND | 5 | — |

Connect the USB-to-RS232 adapter TX to P2-6, RX to P2-7 and GND to P2-5, and set the PC terminal to 115200 8N1.

```
waveshare> rs232 send hello      # the PC receives hello
waveshare> rs232 echo            # background echo: print received data and send it back
rs232 12 bytes: hello board!
waveshare> kill <id>
```

Every `rs232` command accepts `-b <baud>` for that command only; the default is 115200.

## 11. RS485

| Signal | P2 terminal | ESP32-P4 |
|---|---|---|
| A1 | 10 | UART1 TX GPIO27 / RX GPIO26, through the transceiver |
| B1 | 9 | Same as above |
| SGND | 5 | — |
| Direction | — | GPIO34, driven by the UART |

Connect the USB-to-RS485 adapter A to P2-10, B to P2-9 and GND to P2-5, and set the PC terminal to 115200 8N1. SW1 selects the termination resistor.

```
waveshare> rs485 send hello      # the PC receives hello
waveshare> rs485 echo            # background echo
rs485 12 bytes: hello board!
waveshare> kill <id>
```

RS485 is half-duplex and cannot loop back on its own. If nothing is received, check whether A and B are swapped. Every `rs485` command accepts `-b <baud>`.

## 12. CAN

| Signal | P2 terminal | ESP32-P4 |
|---|---|---|
| CANH | 4 | TWAI0 TX GPIO22 / RX GPIO21, through the transceiver |
| CANL | 3 | Same as above |
| SGND | 5 | — |

The controller is always named `twai0`. The default bitrate is 500 kbit/s; change it with `twai_init twai0 -b <bps>`, which stays in effect until `twai_deinit`.

Without external devices, use self-test loopback mode:

```
waveshare> twai_init twai0 --self-test --loopback
twai0 up: 500000 bps, TX GPIO22, RX GPIO21, loopback, self-test
waveshare> twai_dump twai0                 # print received frames in the background
waveshare> twai_send twai0 123#DEADBEEF
  twai0  123  [4]  DE AD BE EF
waveshare> twai_deinit twai0
```

With a USB-CAN analyzer (CAN_H to P2-4, CAN_L to P2-3, a 120 Ω termination at each end of the bus):

```
waveshare> twai_init twai0
waveshare> twai_dump twai0                       # print frames sent by the analyzer
waveshare> twai_send twai0 123#0102030405060708  # the analyzer receives this frame
waveshare> twai_info twai0                       # state and TEC / REC
waveshare> twai_dump twai0 --stop
waveshare> twai_deinit twai0
```

The frame format is the same as Linux `cansend`:

| Syntax | Meaning |
|---|---|
| `123#DEADBEEF` | Standard frame, ID 0x123, 4 data bytes |
| `12345678#0011` | Extended frame (ID longer than 3 hex digits) |
| `123#R` | Remote frame |

In normal mode `twai_send` reports `send failed` when no other node acknowledges. After bus-off, recover with `twai_recover twai0`.

## 13. Result Summary

Commands with a clear pass criterion record their result. `test report` prints the result table at any time and `test clear` empties it. `test all` clears the table and then runs system information, NVS, I2C scans at 100 kHz / 400 kHz, SD card write and verify at 20 / 40 MHz, and USB stick write and verify; items without an SD card or USB stick are recorded as SKIP.

```
waveshare> test all
waveshare> test report
ITEM                           RESULT  VALUE                  NOTE
sys.uname                      PASS
nvs.rw                         PASS    count=3
i2c.detect.100k                PASS                           es8389@0x10:y gt911:y
sd.mount.20M                   PASS    20000 kHz              SD32G
...
```

`ifup wifi0` records `wifi.link`; display, camera, audio and GPIO items that need a person to judge are recorded as MANUAL.

## 14. Signal Probe Points

| Interface | Probe point | Expected | Command |
|---|---|---|---|
| I2C | GPIO8 SCL / GPIO7 SDA | 100 kHz or 400 kHz | `watch i2cget -c 0x10 -r 0x00` |
| SD card | GPIO43 CLK / GPIO44 CMD / GPIO39 D0 | 20 MHz or 40 MHz | `watch dd if=/sdcard/t.bin of=/dev/null bs=64k` |
| USB | Connector D+ / D− | High-Speed about ±400 mV, Full-Speed 3.3 V | `watch dd if=/usb/t.bin of=/dev/null bs=64k` |
| SDIO | GPIO18 CLK / GPIO19 CMD | 40 MHz | While iperf is running |
| Audio | GPIO12 SCLK / GPIO10 WS | 1.536 MHz / 48 kHz | `speaker-test` |
| Header | Each GPIO | 3.3 V / 0 V / 1 Hz square wave | `gpioset all=1` / `all=0` / `--blink all` |
