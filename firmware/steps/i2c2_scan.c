/* LCD: scan I2C2 once at startup for the 2004 backpack. Read i2c2_found[] in the
 * debugger. Expect one address, usually 0x27 (PCF8574T) or 0x3F (PCF8574AT). */

/* USER CODE BEGIN PV */
volatile uint8_t i2c2_found[8];
volatile uint8_t i2c2_found_count = 0;
/* USER CODE END PV */

  /* USER CODE BEGIN 2 */
  for (uint8_t addr = 0x08; addr <= 0x77; addr++) {
    if (HAL_I2C_IsDeviceReady(&hi2c2, (uint16_t)(addr << 1), 2, 10) == HAL_OK) {
      if (i2c2_found_count < 8) {
        i2c2_found[i2c2_found_count] = addr;
      }
      i2c2_found_count++;
    }
  }
  /* USER CODE END 2 */
