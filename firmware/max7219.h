/* max7219.h : two eight-MAX7219 8x8 LED matrix boards on SPI2.
 * Each board is one daisy chain of MX_DEVICES chips with its own chip select.
 * Status: written against the MAX7219 data sheet. Not yet run on hardware. */
#ifndef MAX7219_H
#define MAX7219_H

#include "board.h"

/* Intensity cap, 0x0 to 0xF. At 0xF with every LED on, each MAX7219 draws about
 * 330 mA (data sheet, ISEG 40 mA), so 16 chips would draw about 5.3 A. The cap
 * holds both boards near 1.2 A worst case. Raise it only after measuring the
 * board current (measurement sheet row 43). */
#define MX_INTENSITY_CAP  0x03U

typedef enum { MX_BOARD1 = 0, MX_BOARD2 = 1 } MX_Board;

void MX_Init(MX_Board b);                               /* normal mode, no decode, all rows, cleared */
void MX_SetIntensity(MX_Board b, uint8_t level);        /* clamped to MX_INTENSITY_CAP */
void MX_SetRow(MX_Board b, uint8_t dev, uint8_t row, uint8_t bits); /* dev 0 = nearest the input */
void MX_Fill(MX_Board b, uint8_t bits);                 /* same pattern on every row of every chip */
void MX_Clear(MX_Board b);

#endif /* MAX7219_H */
