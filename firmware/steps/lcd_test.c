/* LCD: initialize the 2004 through its I2C backpack and print on all four rows.
 * Needs lcd2004.c and board.c. If LCD_Init returns an error, run the I2C2 scan
 * and set LCD_I2C_ADDR in board.h to the address found. */

/* USER CODE BEGIN Includes */
#include "lcd2004.h"
/* USER CODE END Includes */

  /* USER CODE BEGIN 2 */
  if (LCD_Init() == HAL_OK) {
    LCD_SetCursor(0, 0);
    LCD_Print("301 DARTS SCORER");
    LCD_SetCursor(1, 0);
    LCD_Print("LCD 2004 ON I2C2");
    LCD_SetCursor(2, 0);
    LCD_Print("ROW 3 OK");
    LCD_SetCursor(3, 0);
    LCD_Print("ROW 4 OK");
  }
  /* USER CODE END 2 */
