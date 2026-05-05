# STM32F103ZET6 + LGDP4535 2.8 LCD(FSMC) 示例

适用环境：

- STM32CubeMX 6.16.1
- STM32CubeIDE 2.00
- MCU: STM32F103ZET6
- LCD: 2.8 inch, LGDP4535, 240x320, 16-bit 8080/FSMC

## CubeMX 配置

1. 新建工程，MCU 选择 `STM32F103ZETx`。
2. `System Core -> SYS`：Debug 选择 `Serial Wire`。
3. `RCC`：按开发板实际晶振选择。常见普中 F103ZET6 板为外部 8MHz HSE。
4. `Clock Configuration`：SYSCLK 配到 72MHz，HCLK 72MHz，PCLK1 36MHz，PCLK2 72MHz。
5. `Connectivity -> FSMC`：
   - Bank1 选择 `NOR Flash/PSRAM/SRAM`
   - Memory type: `SRAM`
   - Data width: `16 bits`
   - Extended mode: `Disable`
   - Write operation: `Enable`
   - Address setup time: `2`
   - Data setup time: `5` 到 `8`，不稳定时加大
   - Bus turnaround: `0`
6. GPIO：
   - `PC13` 配置为 `GPIO_Output`，对应 `LCD_RESET`。
   - `PB0` 配置为 `GPIO_Output`，对应 `LCD_BL`。
   - 触摸芯片待确认，先不用启用；若后续确认是 XPT2046，可把触摸引脚配置为普通 GPIO 后用模拟 SPI。
7. 生成代码后，把本目录的 `lcd_lgdp4535_fsmc.c/.h` 放入工程：
   - `Core/Src/lcd_lgdp4535_fsmc.c`
   - `Core/Inc/lcd_lgdp4535_fsmc.h`
8. 参考 `main_lcd_example.c`，在 `Core/Src/main.c` 中包含头文件并调用：

```c
#include "lcd_lgdp4535_fsmc.h"

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_FSMC_Init();

  LCD_Init();
  LCD_TestPattern();

  while (1)
  {
  }
}
```

## FSMC 地址说明

根据你给的原理图截图，LCD 片选接 `FSMC_NE4`，LCD_RS/DC 接 `FSMC_A10`：

- 命令地址：`0x6C000000`
- 数据地址：`0x6C000800`

当前示例已经按这个连接配置。若其它板卡不是 NE4/A10，请在 `lcd_lgdp4535_fsmc.h` 修改：

- `LCD_FSMC_BANK_BASE`
- `LCD_REG_SELECT_BIT`

常见换算：

- NE1: `0x60000000`
- NE2: `0x64000000`
- NE3: `0x68000000`
- NE4: `0x6C000000`
- RS 接 Ax 时，16 位总线下数据地址偏移为 `1 << (x + 1)`。

例如 RS 接 A16，则偏移是 `1 << 17`，数据地址为 `BASE + 0x20000`。

## 触摸说明

截图中的触摸接口如下：

- `T_SCK  -> PB1`
- `T_MISO -> PB2`
- `T_MOSI -> PF9`
- `T_PEN  -> PF10`
- `T_CS   -> PF11`

这组脚不是 STM32F103 的硬件 SPI 完整复用组合，更适合用 GPIO 模拟 SPI。若屏幕触摸芯片确认是 XPT2046，可再加读取坐标和校准程序；当前示例先只负责稳定点亮 ILI9341。

## 原理图对应关系

LCD 并口：

| LCD 信号 | STM32 引脚 |
| --- | --- |
| LCD_CS | PG12 / FSMC_NE4 |
| LCD_RS | PG0 / FSMC_A10 |
| LCD_WR | PD5 / FSMC_NWE |
| LCD_RD | PD4 / FSMC_NOE |
| LCD_RST | PC13 |
| LCD_BL | PB0 |
| D0 | PD14 |
| D1 | PD15 |
| D2 | PD0 |
| D3 | PD1 |
| D4 | PE7 |
| D5 | PE8 |
| D6 | PE9 |
| D7 | PE10 |
| D8 | PE11 |
| D9 | PE12 |
| D10 | PE13 |
| D11 | PE14 |
| D12 | PE15 |
| D13 | PD8 |
| D14 | PD9 |
| D15 | PD10 |
