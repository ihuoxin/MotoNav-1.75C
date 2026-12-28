#include "../boards/175/MotoNav/pin_config.h"
static_assert(LCD_WIDTH == 466 && LCD_HEIGHT == 466, "Display resolution");
static_assert(LCD_CS == 12 && LCD_SCLK == 38, "QSPI control");
static_assert(LCD_SDIO0 == 4 && LCD_SDIO1 == 5 && LCD_SDIO2 == 6 && LCD_SDIO3 == 7, "QSPI data");
static_assert(IIC_SDA == 15 && IIC_SCL == 14 && TP_INT == 11, "Touch bus");
#if defined(MOTONAV_BOARD_175C)
static_assert(LCD_RESET == 1 && TP_RESET == 2 && BOOT_PIN == 0, "1.75C reset/button mapping");
#else
static_assert(LCD_RESET == 39 && TP_RESET == 40, "Original 1.75 mapping");
#endif
int main() {}
