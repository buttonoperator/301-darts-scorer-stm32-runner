/* lcd2004.c : HD44780 driver over a PCF8574 I2C expander. Write-only: RW stays low,
 * the busy flag is never read, and fixed delays cover each command. */
#include "lcd2004.h"

#define PIN_RS          0x01U
#define PIN_E           0x04U
#define PIN_BL          0x08U
#define I2C_TIMEOUT_MS  10U

static uint8_t backlight = PIN_BL;

static void expander_write(uint8_t v)
{
    v |= backlight;
    HAL_I2C_Master_Transmit(&hi2c2, (uint16_t)(LCD_I2C_ADDR << 1), &v, 1, I2C_TIMEOUT_MS);
}

static void write_nibble(uint8_t n, uint8_t rs)
{
    uint8_t v = (uint8_t)((n << 4) | rs);
    expander_write(v | PIN_E);
    Board_DelayUs(1);                       /* E high at least 450 ns */
    expander_write(v);
    Board_DelayUs(50);
}

static void write_byte(uint8_t value, uint8_t rs)
{
    write_nibble((uint8_t)(value >> 4), rs);
    write_nibble((uint8_t)(value & 0x0FU), rs);
}

static void command(uint8_t c)
{
    write_byte(c, 0);
}

HAL_StatusTypeDef LCD_Init(void)
{
    HAL_Delay(50);                          /* controller power-on time */
    HAL_StatusTypeDef st = HAL_I2C_IsDeviceReady(&hi2c2, (uint16_t)(LCD_I2C_ADDR << 1), 2, I2C_TIMEOUT_MS);
    if (st != HAL_OK) {
        return st;                          /* wrong address or wiring: check the I2C2 scan */
    }
    expander_write(0);
    HAL_Delay(5);
    write_nibble(0x3U, 0);                  /* reset sequence: 8-bit mode three times */
    HAL_Delay(5);
    write_nibble(0x3U, 0);
    Board_DelayUs(150);
    write_nibble(0x3U, 0);
    Board_DelayUs(150);
    write_nibble(0x2U, 0);                  /* then 4-bit mode */
    command(0x28U);                         /* 4-bit, 2 line groups, 5x8 font */
    command(0x08U);                         /* display off */
    LCD_Clear();
    command(0x06U);                         /* entry mode: increment, no shift */
    command(0x0CU);                         /* display on, cursor off */
    return HAL_OK;
}

void LCD_Clear(void)
{
    command(0x01U);
    HAL_Delay(2);                           /* clear takes 1.52 ms */
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    static const uint8_t row_addr[4] = {0x00U, 0x40U, 0x14U, 0x54U};
    if (row > 3U) {
        row = 3U;
    }
    if (col > 19U) {
        col = 19U;
    }
    command((uint8_t)(0x80U | (row_addr[row] + col)));
}

void LCD_PutChar(char c)
{
    write_byte((uint8_t)c, PIN_RS);
}

void LCD_Print(const char *s)
{
    while (*s != '\0') {
        LCD_PutChar(*s++);
    }
}

void LCD_Backlight(uint8_t on)
{
    backlight = on ? PIN_BL : 0U;
    expander_write(0);
}
