/* lcd2004.h : HD44780 20x4 LCD through a PCF8574 I2C backpack on I2C2.
 * Backpack bit map assumed: P0 RS, P1 RW, P2 E, P3 backlight, P4 to P7 = D4 to D7.
 * This is the common layout. Confirm on the backpack in hand if text does not appear. */
#ifndef LCD2004_H
#define LCD2004_H

#include "board.h"

HAL_StatusTypeDef LCD_Init(void);                 /* 4-bit init, display on, cleared */
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);     /* row 0 to 3, col 0 to 19 */
void LCD_Print(const char *s);
void LCD_PutChar(char c);
void LCD_Backlight(uint8_t on);

#endif /* LCD2004_H */
