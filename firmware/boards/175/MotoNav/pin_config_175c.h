#pragma once
// Waveshare native Arduino 1.75C pin map; see docs/HARDWARE-175-VS-175C.md.
#define XPOWERS_CHIP_AXP2101
#define MOTONAV_BOARD_NAME "Waveshare ESP32-S3-Touch-AMOLED-1.75C"
#define LCD_SDIO0 4
#define LCD_SDIO1 5
#define LCD_SDIO2 6
#define LCD_SDIO3 7
#define LCD_SCLK 38
#define LCD_CS 12
#define LCD_RESET 1
#define LCD_WIDTH 466
#define LCD_HEIGHT 466
#define IIC_SDA 15
#define IIC_SCL 14
#define TP_INT 11
#define TP_RESET 2
#define BOOT_PIN 0
#define I2S_MCK_IO 16
#define I2S_BCK_IO 9
#define I2S_DI_IO 10
#define I2S_WS_IO 45
#define I2S_DO_IO 8
#define PA 46
// No microSD socket on 1.75C. Do not reuse GPIO1/2 as SD pins: they reset LCD/touch.
