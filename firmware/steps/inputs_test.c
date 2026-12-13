/* Pot: the pot sets display brightness and the display shows the 0 to 15
 * level. Needs inputs.c and ht16k33.c. */

/* USER CODE BEGIN Includes */
#include "inputs.h"
#include "ht16k33.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
volatile uint16_t pot_raw;              /* watch in the debugger: 0 to 4095 */
/* USER CODE END PV */

  /* USER CODE BEGIN 2 */
  HT16K33_Init(DISP1_ADDR);
  /* USER CODE END 2 */

  /* USER CODE BEGIN WHILE */
  while (1)
  {
    pot_raw = ADC_ReadChannel(ADC_CH_POT);
    uint8_t level = Pot_ReadBrightness();
    HT16K33_SetBrightness(DISP1_ADDR, level);
    HT16K33_ShowNumber(DISP1_ADDR, level);
    HAL_Delay(50);
    /* USER CODE END WHILE */
