/* Matrix board A: orientation, then one-module current. Needs max7219.c and board.c.
 * Chain A is one pre-chained 8-module board. The meter sits in series with the board's VCC
 * lead, so every reading includes the quiescent draw of all eight drivers. Phase 1 records
 * that baseline; subtract it from phases 3 and 4 to get one module's LED current.
 * Phase 1: all blank, 10 s.
 * Phase 2: orientation glyph on module 0 only, 10 s: top row and left column lit, one dot
 *          bottom right. If it shows rotated or mirrored, change MX_DIGIT_IS_COLUMN,
 *          MX_FLIP_X or MX_FLIP_Y in board.h and rerun.
 * Phase 3: module 0 all on at the intensity cap (0x05), others blank, 10 s.
 * Phase 4: module 0 in display-test mode (31/32 duty), others blank, 10 s. */

/* USER CODE BEGIN Includes */
#include "max7219.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
volatile uint8_t mx_phase = 0;          /* watch in the debugger: phase number, 0 = done */
/* USER CODE END PV */

  /* USER CODE BEGIN 2 */
  MX_Init(MX_CHAIN_A);                  /* blank, intensity at the cap */
  mx_phase = 1;
  HAL_Delay(10000);                     /* record the baseline current */

  MX_SetRow(MX_CHAIN_A, 0, 0, 0xFF);    /* top row */
  for (uint8_t r = 1; r < 7U; r++) {
    MX_SetRow(MX_CHAIN_A, 0, r, 0x80);  /* left column */
  }
  MX_SetRow(MX_CHAIN_A, 0, 7, 0x81);    /* left column and bottom-right dot */
  MX_Flush(MX_CHAIN_A);
  mx_phase = 2;
  HAL_Delay(10000);                     /* check the glyph and which module shows it */

  MX_Fill(MX_CHAIN_A, 0);
  for (uint8_t r = 0; r < 8U; r++) {
    MX_SetRow(MX_CHAIN_A, 0, r, 0xFF);
  }
  MX_Flush(MX_CHAIN_A);
  mx_phase = 3;
  HAL_Delay(10000);                     /* record the current at intensity 0x05 */

  MX_DisplayTest(MX_CHAIN_A, 0, 1);     /* module 0 only */
  mx_phase = 4;
  HAL_Delay(10000);                     /* record the current in display-test mode */

  MX_DisplayTest(MX_CHAIN_A, 0, 0);
  MX_Fill(MX_CHAIN_A, 0);
  MX_Flush(MX_CHAIN_A);
  mx_phase = 0;
  /* USER CODE END 2 */
