/* Matrix: light every LED on both boards at the intensity cap, then a checkerboard.
 * Needs max7219.c and board.c. Measure board current in series with VCC while
 * all LEDs are on (measurement sheet row 43). */

/* USER CODE BEGIN Includes */
#include "max7219.h"
/* USER CODE END Includes */

  /* USER CODE BEGIN 2 */
  MX_Init(MX_BOARD1);
  MX_Init(MX_BOARD2);
  MX_SetIntensity(MX_BOARD1, MX_INTENSITY_CAP);
  MX_SetIntensity(MX_BOARD2, MX_INTENSITY_CAP);
  MX_Fill(MX_BOARD1, 0xFFU);              /* all on: worst-case current */
  MX_Fill(MX_BOARD2, 0xFFU);
  HAL_Delay(5000);                        /* read the meter here */
  for (uint8_t row = 0; row < 8U; row++) {
    for (uint8_t dev = 0; dev < MX_DEVICES; dev++) {
      uint8_t bits = ((row + dev) & 1U) ? 0xAAU : 0x55U;
      MX_SetRow(MX_BOARD1, dev, row, bits);
      MX_SetRow(MX_BOARD2, dev, row, (uint8_t)~bits);
    }
  }
  /* USER CODE END 2 */
