/* keypad.c : 3x4 matrix scan. Rows idle high. One row is driven low at a time and
 * a pressed key pulls its column low against the internal pull-up.
 * Tail pin to line, from the maker's key chart (2026-12-10, confirm by continuity):
 *   pin 1 C2, pin 2 R1, pin 3 C1, pin 4 R4, pin 5 C3, pin 6 R3, pin 7 R2.
 * PA15 and PB3 need SYS Debug = Serial Wire in CubeMX. */
#include "keypad.h"

static const uint16_t row_pin[KEYPAD_ROWS] = {KEY_R1_PIN, KEY_R2_PIN, KEY_R3_PIN, KEY_R4_PIN};
static const uint16_t col_pin[KEYPAD_COLS] = {KEY_C1_PIN, KEY_C2_PIN, KEY_C3_PIN};

/* Edit this table if the keypad legend differs. */
static const char key_map[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};

char Keypad_Scan(void)
{
    char found = 0;

    for (uint8_t r = 0; r < KEYPAD_ROWS; r++) {
        HAL_GPIO_WritePin(KEY_ROW_PORT, row_pin[r], GPIO_PIN_RESET);
        Board_DelayUs(20);                  /* let the column lines settle */
        for (uint8_t c = 0; c < KEYPAD_COLS; c++) {
            if (HAL_GPIO_ReadPin(KEY_COL_PORT, col_pin[c]) == GPIO_PIN_RESET && found == 0) {
                found = key_map[r][c];
            }
        }
        HAL_GPIO_WritePin(KEY_ROW_PORT, row_pin[r], GPIO_PIN_SET);
    }
    return found;
}

char Keypad_GetKey(void)
{
    static uint8_t held = 0;
    static uint32_t last_event = 0;
    char k = Keypad_Scan();
    uint32_t now = HAL_GetTick();

    if (k == 0) {
        held = 0;
        return 0;
    }
    if (held == 0U && (now - last_event) >= KEYPAD_DEBOUNCE_MS) {
        held = 1;
        last_event = now;
        return k;
    }
    return 0;
}
