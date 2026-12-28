# 微雪 1.75 与 1.75C 接口对比

核对来源：

- [1.75 官方资料与原理图](https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.75/Resources-And-Documents/)
- [1.75C 官方资料](https://docs.waveshare.net/ESP32-S3-Touch-AMOLED-1.75C/)
- [1.75C 官方原理图](https://www.waveshare.net/w/upload/8/83/ESP32-S3-Touch-AMOLED-1.75C-schematic.pdf)
- [1.75C 官方 Arduino 引脚](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75C/blob/main/examples/arduino/libraries/board_config/pin_config.h)
- [1.75C 官方显示初始化](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75C/blob/main/examples/arduino/examples/01_HelloWorld/01_HelloWorld.ino)

| 接口 | 1.75 | 1.75C | 本版处理 |
| --- | --- | --- | --- |
| MCU / PSRAM | ESP32-S3 / 8MB | ESP32-S3 / 8MB | OPI PSRAM |
| Flash | 16MB | 32MB | 独立 32MB 镜像头及分区 |
| 屏幕 | CO5300，466×466 | CO5300，466×466 | 复用官方相同的显示初始化参数 |
| QSPI CS / CLK | GPIO12 / 38 | GPIO12 / 38 | 保持一致，默认 40MHz |
| QSPI D0/D1/D2/D3 | GPIO4/5/6/7 | GPIO4/5/6/7 | 保持一致 |
| 屏幕 RESET | GPIO39 | GPIO1 | 1.75C 独立配置为 GPIO1 |
| 触摸 | CST9217，I²C 0x5A | CST9217，I²C 0x5A | 复用 CST92xx 驱动 |
| I²C SDA / SCL | GPIO15 / 14 | GPIO15 / 14 | 保持一致 |
| 触摸 INT / RESET | GPIO11 / 40 | GPIO11 / 2 | 1.75C RESET 改为 GPIO2 |
| 电源 | AXP2101，I²C 0x34 | AXP2101，I²C 0x34 | 保留电量读取、VBUS 检测与关机逻辑，不改供电轨配置 |
| BOOT | GPIO0，低有效 | GPIO0，低有效 | 1.75C 短按切换调暗/恢复，30ms 消抖 |
| USB D- / D+ | GPIO19 / 20 | GPIO19 / 20 | USB CDC 开启，不占用 USB 引脚 |
| ES8311 数据输出 / PA | GPIO8 / 46 | GPIO8 / 46 | 保留引脚定义，本版未启用音频采集播放 |
| 板载 microSD | 有 | 无 | 1.75C 不定义旧 SD 引脚，避免占用 GPIO1/2 |
| 板载 RTC / IO 扩展 | PCF85063 / TCA9554 | 官方 1.75C 原理图未列出这些芯片 | 不调用它们；MotoNav 时间来自手机 |

不能只按屏幕尺寸判断固件兼容性。1.75C GPIO1/2 是屏幕和触摸复位，普通 1.75 曾将其用于 SD 接口。

## 本次适配的范围

目标 `175c` 共享导航、地图、蓝牙协议和渲染源码，通过 `MOTONAV_BOARD_175C` 选择专用引脚与版本。原 `175` 和 `185b` 构建目标继续保留。两个现有 1.75C 仓库下载快照内容相同，本次以 `ihuoxin/MotoNav-1.75C` 为维护入口。

BOOT 调暗时保留手机最新请求的亮度，恢复时使用最新值；短按在松开后生效，启动时按住或按住超过 800ms 不切换。不会写入 Flash。亮度命令与刷屏共用总线互斥锁。

本次仅做源码、编译、镜像/分区校验；不宣称已完成实际 1.75C 屏幕、触摸、电池、蓝牙、睡眠和导航验证。IMU、音频及充电参数调优不在此次验证范围。
