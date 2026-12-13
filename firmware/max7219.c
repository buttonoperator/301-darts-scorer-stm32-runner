/* max7219.c : MAX7219 chain driver. Every write shifts 16 bits per chip through the
 * chain; data latches on the rising edge of chip select. The first frame sent ends
 * up in the chip farthest from the input, so frames are sent last chip first. */
#include "max7219.h"

#define REG_NOOP        0x00U
#define REG_DIGIT0      0x01U   /* rows 0 to 7 are digit registers 1 to 8 */
#define REG_DECODE      0x09U
#define REG_INTENSITY   0x0AU
#define REG_SCANLIMIT   0x0BU
#define REG_SHUTDOWN    0x0CU
#define REG_TEST        0x0FU
#define SPI_TIMEOUT_MS  10U

static uint16_t cs_pin(MX_Board b)
{
    return (b == MX_BOARD1) ? MX_CS1_PIN : MX_CS2_PIN;
}

/* Write reg/value to one chip (dev) and no-ops to the rest, or to every chip if dev is 0xFF. */
static void chain_write(MX_Board b, uint8_t dev, uint8_t reg, uint8_t value)
{
    uint8_t frame[2U * MX_DEVICES];
    for (uint8_t i = 0; i < MX_DEVICES; i++) {
        uint8_t chip = (uint8_t)(MX_DEVICES - 1U - i);   /* sent first = farthest chip */
        uint8_t hit = (dev == 0xFFU) || (dev == chip);
        frame[2U * i]      = hit ? reg : REG_NOOP;
        frame[2U * i + 1U] = hit ? value : 0x00U;
    }
    HAL_GPIO_WritePin(MX_CS_PORT, cs_pin(b), GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, frame, sizeof frame, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(MX_CS_PORT, cs_pin(b), GPIO_PIN_SET);
}

void MX_Init(MX_Board b)
{
    HAL_GPIO_WritePin(MX_CS_PORT, cs_pin(b), GPIO_PIN_SET);
    chain_write(b, 0xFFU, REG_TEST, 0x00U);
    chain_write(b, 0xFFU, REG_DECODE, 0x00U);
    chain_write(b, 0xFFU, REG_SCANLIMIT, 0x07U);
    MX_SetIntensity(b, 0x01U);
    MX_Clear(b);
    chain_write(b, 0xFFU, REG_SHUTDOWN, 0x01U);         /* leave shutdown */
}

void MX_SetIntensity(MX_Board b, uint8_t level)
{
    if (level > MX_INTENSITY_CAP) {
        level = MX_INTENSITY_CAP;
    }
    chain_write(b, 0xFFU, REG_INTENSITY, level);
}

void MX_SetRow(MX_Board b, uint8_t dev, uint8_t row, uint8_t bits)
{
    if (dev >= MX_DEVICES || row > 7U) {
        return;
    }
    chain_write(b, dev, (uint8_t)(REG_DIGIT0 + row), bits);
}

void MX_Fill(MX_Board b, uint8_t bits)
{
    for (uint8_t row = 0; row < 8U; row++) {
        chain_write(b, 0xFFU, (uint8_t)(REG_DIGIT0 + row), bits);
    }
}

void MX_Clear(MX_Board b)
{
    MX_Fill(b, 0x00U);
}
