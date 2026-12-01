# hw_console 命令说明

[English](commands.md) | [简体中文](commands_ZH.md)

本文说明 [hw_console](../README_ZH.md) 示例各命令的用法和对应的硬件接口，适用于 ESP32-P4-WIFI6-DB-Touch-LCD-10.1。

## 约定

- 串口参数 115200 8N1，提示符为 `waveshare>`，输入 `help` 查看全部命令。
- 示例中 `waveshare>` 后面是输入的命令，其余行是输出示例，具体数值因板和外设而异。
- 启动时不初始化任何外设，每个外设在第一次使用相关命令时才初始化。
- 后台任务用 `jobs` 查看，用 `kill <id>` 或 `kill all` 停止。后台任务每 5 秒打印一行统计（`iter` / `err` / `MB/s`）。
- `watch <命令>` 先在前台执行一次命令，成功后在后台循环执行，便于接示波器观察信号。可以同时运行多个后台任务。

| 节 | 功能 | 需要的外设 |
|---|---|---|
| [1](#1-系统信息与-nvs) | 系统信息、NVS | — |
| [2](#2-i2c) | I2C | — |
| [3](#3-sd-卡) | SD 卡 | microSD 卡 |
| [4](#4-usb-host) | USB Host | U 盘 |
| [5](#5-wi-fi-和-iperf) | Wi-Fi 和 iperf | Wi-Fi 热点、装有 iperf 2 的电脑 |
| [6](#6-屏幕背光和触摸) | 屏幕、背光和触摸 | — |
| [7](#7-摄像头) | 摄像头 | OV5647 MIPI-CSI 摄像头 |
| [8](#8-音频) | 音频 | 扬声器；录音需要 microSD 卡 |
| [9](#9-扩展排针-gpio) | 扩展排针 GPIO | 万用表或示波器（可选） |
| [10](#10-rs232) | RS232 | USB 转 RS232 模块 |
| [11](#11-rs485) | RS485 | USB 转 RS485 模块 |
| [12](#12-can) | CAN | USB-CAN 分析仪、120 Ω 终端电阻 |
| [13](#13-结果汇总) | 结果汇总 | — |
| [14](#14-信号观察点) | 信号观察点 | 示波器或逻辑分析仪 |

## 1. 系统信息与 NVS

```
waveshare> uname -a
chip:      ESP32-P4 rev v3.x, 2 core(s)
idf:       v6.x
flash:     32 MB
psram:     32 MB
base mac:  xx:xx:xx:xx:xx:xx
waveshare> free                 # 堆内存使用情况
waveshare> nvs test             # 读写 NVS 中的启动计数
nvs ok, boot_count=1
waveshare> reboot
```

## 2. I2C

| 信号 | 引脚 |
|---|---|
| SDA | GPIO7 |
| SCL | GPIO8 |

总线上的器件：

| 器件 | 7 位地址 |
|---|---|
| ES8389 音频编解码器 | `0x10` |
| GT911 触摸 | `0x5d` 或 `0x14` |
| PCF85063A 实时时钟 | `0x51` |
| 摄像头 SCCB | 视摄像头型号而定 |

背光由 GPIO30 的 PWM 控制，不在 I2C 总线上。

```
waveshare> i2cconfig --freq 100000          # 设置 SCL 频率，100000 或 400000
waveshare> i2cdetect                        # 扫描总线
     0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f
10: 10 -- -- -- -- -- -- -- -- -- -- -- -- -- -- --
50: -- 51 -- -- -- -- -- -- -- -- -- -- -- 5d -- --
waveshare> i2cget -c 0x10 -r 0x00 -l 4      # 读寄存器
waveshare> i2cset -c 0x10 -r 0x00 0x12      # 写寄存器
waveshare> i2cdump -c 0x10                  # 打印 0x00–0xff 寄存器
waveshare> watch i2cget -c 0x10 -r 0x00     # 后台循环读，便于观察 SCL/SDA 波形
```

`i2cdetect` 对每个地址做一次真实的 1 字节读取，因此扫描速度与 `i2cconfig` 设置的频率一致。

## 3. SD 卡

| 信号 | 引脚 |
|---|---|
| CLK | GPIO43 |
| CMD | GPIO44 |
| D0–D3 | GPIO39–GPIO42 |
| 电源使能 | GPIO45（低电平有效） |

```
waveshare> mount -t sd -o freq=20 /sdcard            # 以 20 MHz 挂载，可选 freq=40
requested 20 MHz, negotiated 20000 kHz
waveshare> df
waveshare> ls /sdcard
waveshare> dd if=/dev/urandom of=/sdcard/t.bin bs=64k count=512   # 写 32 MB 随机数据并测速
waveshare> dd if=/sdcard/t.bin of=/dev/null bs=64k                # 读回、校验并测速
33554432 bytes, 1.6 s, 20.0 MB/s  verify ok
waveshare> umount /sdcard
```

- `freq=40` 需要支持高速模式的存储卡，`mount` 会打印实际协商的时钟。
- `dd` 写入会覆盖卡上的同名文件。

## 4. USB Host

插入 U 盘后：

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

## 5. Wi-Fi 和 iperf

Wi-Fi 由 ESP32-C5-MINI-1 协处理器提供，通过 SDIO 与 ESP32-P4 相连。使用前先给协处理器烧录一次 [`firmware`](../../../../firmware/README_ZH.md) 中的 `*_C5-Hosted_*.bin` 固件。

| 信号 | 引脚 |
|---|---|
| SDIO CLK | GPIO18 |
| SDIO CMD | GPIO19 |
| SDIO D0–D3 | GPIO14–GPIO17 |
| C5 复位 | GPIO54 |

```
waveshare> iwconfig wifi0 essid <SSID> key <密码>
waveshare> ifup wifi0
wifi0: coprocessor fw x.y.z
wifi0: associated
wifi0: ip 192.168.1.51 mask 255.255.255.0 gw 192.168.1.1
waveshare> ifconfig
waveshare> iwconfig                 # 查看 RSSI 和信道
waveshare> ping 192.168.1.1
waveshare> ifdown wifi0
```

吞吐测量使用 iperf 2 协议，电脑上不能用 iperf3：

| 方向 | 板端命令 | 电脑端命令 |
|---|---|---|
| 上行（板 → 电脑） | `iperf -c <电脑 IP> -t 30` | `iperf -s` |
| 下行（电脑 → 板） | `iperf -s` | `iperf -c <板子 IP> -t 30` |

加 `-u` 使用 UDP，`iperf -a` 停止 iperf。`ifup wifi0` 报 `esp_hosted_init failed` 时，先确认协处理器已烧录 `*_C5-Hosted_*.bin` 固件。

## 6. 屏幕、背光和触摸

屏幕为 10.1 英寸 800 × 1280 JD9365 MIPI-DSI 竖屏，触摸为 GT911。

```
waveshare> fbtest colorbar     # 彩条：白 黄 青 绿 品红 红 蓝 黑
waveshare> fbtest red          # 也可用 green、blue、white、black
waveshare> fbtest checker      # 32 px 黑白棋盘格
waveshare> backlight 50        # 背光亮度 0–100
waveshare> evtest              # 触摸画板（后台任务）
waveshare> kill <id>
```

`evtest` 先把屏幕清成黑色，并在四角和中心画 5 个红色十字靶标：点中的靶标变成绿色；手指划过的地方留下笔迹，多根手指的笔迹颜色不同。需要清屏时 `kill <id>` 后重新运行。

## 7. 摄像头

```
waveshare> v4l2-ctl --stream   # 在屏幕上实时预览（后台任务），每 5 秒打印累计帧数
waveshare> v4l2-ctl --stop
```

## 8. 音频

| 信号 | 引脚 | 方向 |
|---|---|---|
| SCLK | GPIO12 | ESP32-P4 → 编解码器 |
| WS | GPIO10 | ESP32-P4 → 编解码器 |
| DOUT | GPIO9 | ESP32-P4 → 编解码器 |
| DIN | GPIO11 | 编解码器 → ESP32-P4 |
| 功放使能 | GPIO53 | ESP32-P4 → 功放 |

ES8389 默认不使用 MCLK（GPIO13 未连接），时钟由 SCLK 派生。

```
waveshare> speaker-test                  # 播放 1 kHz 正弦波（后台任务），48 kHz 采样率
waveshare> speaker-test -f 440           # 指定频率
waveshare> amixer set Master 80          # 播放音量 0–100，播放中即时生效
waveshare> kill all
waveshare> mount -t sd /sdcard
waveshare> arecord -d 5 /sdcard/rec.wav  # 录音 5 秒，结束时打印两个麦克风的峰值
mic peak: FL=... FR=...
waveshare> aplay /sdcard/rec.wav         # 播放 wav、mp3、aac、m4a 或 flac 文件
waveshare> alsaloop                      # 麦克风直通：左麦克风到左声道，右麦克风到右声道
waveshare> amixer set Capture 30         # 麦克风增益 0–60 dB
waveshare> amixer                        # 查看当前音量和增益
waveshare> kill <id>
```

`alsaloop` 没有回声消除，音量过大会产生啸叫。

## 9. 扩展排针 GPIO

| 连接器 | 引脚号 → GPIO |
|---|---|
| P1 | 3 → GPIO24，4 → GPIO25，5 → GPIO51，6 → GPIO50，7 → GPIO49，8 → GPIO36，9 → GPIO33，10 → GPIO32，11 → GPIO5，12 → GPIO4，13 → GPIO3，14 → GPIO2 |
| P4 | 2 → GPIO47，3 → GPIO46，4 → GPIO48 |

- GPIO24 / GPIO25 同时是 USB 1.1 全速 PHY 的 D− / D+。
- GPIO36 是 strapping 引脚，不要外接会改变上电电平的负载。
- GPIO32、GPIO33、GPIO49、GPIO50 经过 TXB0104 电平转换，排针侧电压由 H8 选择。
- P4 连接器默认不焊接。

批量操作：

```
waveshare> gpioinfo              # 列出每个 GPIO 对应的排针引脚
waveshare> gpioset all=1         # 全部输出高电平
waveshare> gpioset all=0         # 全部输出低电平
waveshare> gpioset --blink all   # 全部输出 1 Hz 方波（后台任务）
waveshare> kill <id>
waveshare> gpioget all           # 全部切为上拉输入并读取
```

单个引脚映射为文件 `/gpio<N>/value` 和 `/gpio<N>/direction`，不需要 export，写 `value` 时自动切为输出：

```
waveshare> ls /                         # gpio2 gpio3 ... gpio51
waveshare> echo 1 > /gpio4/value        # 输出高电平
waveshare> cat /gpio4/value             # 读取电平
waveshare> echo in > /gpio4/direction   # 切回上拉输入
waveshare> cat /gpio4/direction         # 输出 in 或 out
```

## 10. RS232

| 信号 | P2 端子 | ESP32-P4 |
|---|---|---|
| RS232_T | 7 | UART2 TX，GPIO28 |
| RS232_R | 6 | UART2 RX，GPIO29 |
| SGND | 5 | — |

USB 转 RS232 模块的 TX 接 P2-6，RX 接 P2-7，GND 接 P2-5；电脑串口工具设为 115200 8N1。

```
waveshare> rs232 send hello      # 电脑上收到 hello
waveshare> rs232 echo            # 后台回显：打印收到的数据并原样发回
rs232 12 bytes: hello board!
waveshare> kill <id>
```

所有 `rs232` 命令都可以加 `-b <波特率>`，只对当前命令有效，默认 115200。

## 11. RS485

| 信号 | P2 端子 | ESP32-P4 |
|---|---|---|
| A1 | 10 | UART1 TX GPIO27 / RX GPIO26，经收发器 |
| B1 | 9 | 同上 |
| SGND | 5 | — |
| 方向控制 | — | GPIO34，由 UART 自动控制 |

USB 转 RS485 模块的 A 接 P2-10，B 接 P2-9，GND 接 P2-5；电脑串口工具设为 115200 8N1。终端电阻由 SW1 选择。

```
waveshare> rs485 send hello      # 电脑上收到 hello
waveshare> rs485 echo            # 后台回显
rs485 12 bytes: hello board!
waveshare> kill <id>
```

RS485 是半双工，不能自己回环。收不到数据时先检查 A、B 是否接反。所有 `rs485` 命令都可以加 `-b <波特率>`。

## 12. CAN

| 信号 | P2 端子 | ESP32-P4 |
|---|---|---|
| CANH | 4 | TWAI0 TX GPIO22 / RX GPIO21，经收发器 |
| CANL | 3 | 同上 |
| SGND | 5 | — |

控制器名固定为 `twai0`，默认 500 kbit/s，可用 `twai_init twai0 -b <bps>` 修改，`twai_deinit` 前一直有效。

不接外部设备时可用自发自收模式：

```
waveshare> twai_init twai0 --self-test --loopback
twai0 up: 500000 bps, TX GPIO22, RX GPIO21, loopback, self-test
waveshare> twai_dump twai0                 # 后台打印收到的帧
waveshare> twai_send twai0 123#DEADBEEF
  twai0  123  [4]  DE AD BE EF
waveshare> twai_deinit twai0
```

连接 USB-CAN 分析仪（CAN_H 接 P2-4，CAN_L 接 P2-3，总线两端各接一个 120 Ω 终端电阻）：

```
waveshare> twai_init twai0
waveshare> twai_dump twai0                       # 打印分析仪发送的帧
waveshare> twai_send twai0 123#0102030405060708  # 分析仪收到该帧
waveshare> twai_info twai0                       # 查看状态和 TEC / REC
waveshare> twai_dump twai0 --stop
waveshare> twai_deinit twai0
```

帧格式与 Linux `cansend` 相同：

| 写法 | 含义 |
|---|---|
| `123#DEADBEEF` | 标准帧，ID 0x123，4 字节数据 |
| `12345678#0011` | 扩展帧（ID 超过 3 位十六进制） |
| `123#R` | 远程帧 |

正常模式下没有其他节点应答时，`twai_send` 会报 `send failed`。总线进入 bus-off 后用 `twai_recover twai0` 恢复。

## 13. 结果汇总

有明确判断标准的命令会记录结果，`test report` 随时打印结果表，`test clear` 清空。`test all` 先清空记录，再依次执行系统信息、NVS、I2C 100 kHz / 400 kHz 扫描、SD 卡 20 / 40 MHz 读写校验和 U 盘读写校验；未插 SD 卡或 U 盘时对应项记为 SKIP。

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

Wi-Fi 运行 `ifup wifi0` 后记为 `wifi.link`；屏幕、摄像头、音频、GPIO 等需要人工观察的项运行后记为 MANUAL。

## 14. 信号观察点

| 接口 | 观察点 | 期望 | 命令 |
|---|---|---|---|
| I2C | GPIO8 SCL / GPIO7 SDA | 100 kHz 或 400 kHz | `watch i2cget -c 0x10 -r 0x00` |
| SD 卡 | GPIO43 CLK / GPIO44 CMD / GPIO39 D0 | 20 MHz 或 40 MHz | `watch dd if=/sdcard/t.bin of=/dev/null bs=64k` |
| USB | 连接器 D+ / D− | 高速约 ±400 mV，全速 3.3 V | `watch dd if=/usb/t.bin of=/dev/null bs=64k` |
| SDIO | GPIO18 CLK / GPIO19 CMD | 40 MHz | iperf 运行期间 |
| 音频 | GPIO12 SCLK / GPIO10 WS | 1.536 MHz / 48 kHz | `speaker-test` |
| 排针 | 各 GPIO | 3.3 V / 0 V / 1 Hz 方波 | `gpioset all=1` / `all=0` / `--blink all` |
