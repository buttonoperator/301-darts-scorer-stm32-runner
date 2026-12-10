/* I2C LCDs: print on all four rows of each 20x4 LCD that answers. Needs lcd_i2c.c and board.c.
 * Set LCD_A_ADDR and LCD_B_ADDR in board.h to the addresses the scan found.
 * With only LCD A fitted, the LCD B calls return HAL_ERROR and lcd_b_ok stays 0.
 * Row 3 fills all 20 columns, so a wrong row address or column count shows at once. */

/* USER CODE BEGIN Includes */
#include "lcd_i2c.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
volatile uint8_t lcd_a_ok = 0, lcd_b_ok = 0;   /* watch in the debugger */
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static uint8_t lcd_rows_test(uint8_t addr, const char *name)
{
  if (LCDI2C_Init(addr) != HAL_OK) {
    return 0;
  }
  LCDI2C_SetCursor(addr, 0, 0); LCDI2C_Print(addr, name);
  LCDI2C_SetCursor(addr, 1, 0); LCDI2C_Print(addr, "ROW 1");
  LCDI2C_SetCursor(addr, 2, 0); LCDI2C_Print(addr, "ROW 2");
  LCDI2C_SetCursor(addr, 3, 0); LCDI2C_Print(addr, "01234567890123456789");
  return 1;
}
/* USER CODE END 0 */

  /* USER CODE BEGIN 2 */
  lcd_a_ok = lcd_rows_test(LCD_A_ADDR, "PLAYER SIDE A");
  lcd_b_ok = lcd_rows_test(LCD_B_ADDR, "PLAYER SIDE B");
  /* USER CODE END 2 */
