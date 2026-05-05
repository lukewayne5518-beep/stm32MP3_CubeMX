#ifndef LCD_LGDP4535_FSMC_H
#define LCD_LGDP4535_FSMC_H

#include "main.h"
#include <stdint.h>

#define LCD_WIDTH   240U
#define LCD_HEIGHT  320U

/*
 * 按原理图修改这两项：
 * NE1: 0x60000000, NE2: 0x64000000, NE3: 0x68000000, NE4: 0x6C000000
 * RS/DC 接 FSMC_Ax 时，16 位总线下数据偏移 = 1 << (x + 1)
 */
#define LCD_FSMC_BANK_BASE    0x6C000000UL
#define LCD_REG_SELECT_BIT    10U

#define LCD_CMD_ADDR  ((uint32_t)LCD_FSMC_BANK_BASE)
#define LCD_DATA_ADDR ((uint32_t)(LCD_FSMC_BANK_BASE + (1UL << (LCD_REG_SELECT_BIT + 1U))))

/*
 * 普中 F103-Z100Mini 原理图：
 * LCD_RST -> PC13
 * LCD_BL  -> PB0
 *
 * 如果你手上的板卡版本不同，请按原理图修改这里。
 * 如果没有接 MCU，可把 LCD_USE_RESET_PIN 或 LCD_USE_BL_PIN 改成 0。
 */
#define LCD_USE_RESET_PIN  1
#define LCD_RST_GPIO_Port  GPIOC
#define LCD_RST_Pin        GPIO_PIN_13

#define LCD_USE_BL_PIN     1
#define LCD_BL_GPIO_Port   GPIOB
#define LCD_BL_Pin         GPIO_PIN_0
#define LCD_BL_ON_LEVEL    GPIO_PIN_SET

/*
 * LCD controller: LGDP4535
 *
 * 触摸接口从截图看很像 XPT2046，但芯片型号待确认：
 * T_SCK  -> PB1
 * T_MISO -> PB2
 * T_MOSI -> PF9
 * T_PEN  -> PF10
 * T_CS   -> PF11
 *
 * 这组引脚不是 STM32F103 的硬件 SPI 完整复用组合，更适合先用 GPIO 模拟 SPI。
 */

#define LCD_COLOR_BLACK    0x0000U
#define LCD_COLOR_BLUE     0x001FU
#define LCD_COLOR_RED      0xF800U
#define LCD_COLOR_GREEN    0x07E0U
#define LCD_COLOR_CYAN     0x07FFU
#define LCD_COLOR_MAGENTA  0xF81FU
#define LCD_COLOR_YELLOW   0xFFE0U
#define LCD_COLOR_WHITE    0xFFFFU

void LCD_Init(void);
void LCD_SetBacklight(uint8_t on);
void LCD_SetRotation(uint8_t rotation);
void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void LCD_Fill(uint16_t color);
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void LCD_DrawChar(uint16_t x, uint16_t y, char ch, uint16_t fg, uint16_t bg);
void LCD_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t fg, uint16_t bg);
void LCD_TestPattern(void);

#endif
