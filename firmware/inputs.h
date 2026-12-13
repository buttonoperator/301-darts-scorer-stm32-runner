/* inputs.h : brightness pot. Undo and New Game are keypad keys (buttons removed 2026-12-13). */
#ifndef INPUTS_H
#define INPUTS_H

#include "board.h"

uint16_t ADC_ReadChannel(uint32_t channel);   /* 0 to 4095, 0xFFFF on timeout */
uint8_t  Pot_ReadBrightness(void);      /* 0 to 15, for HT16K33_SetBrightness */

#endif /* INPUTS_H */
