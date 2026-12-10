/* audio.h : PWM audio on TIM4 CH3 (PB8) into the RC filter, C2 and the 3.5 mm line output J5. */
#ifndef AUDIO_H
#define AUDIO_H

#include "board.h"

/* Firmware volume cap, of 255. Full scale is the 3.3 V PWM swing, about 3.3 V peak to peak
 * at the plug. 64 gives about 0.83 V peak to peak (0.29 V RMS), near consumer line level
 * (-10 dBV). Lower it if the powered speaker's input distorts. */
#define AUDIO_VOL_MAX   64U

void Audio_Init(void);                              /* start the PWM carrier */
void Audio_Tone(uint16_t freq_hz, uint8_t volume);  /* volume is clamped to AUDIO_VOL_MAX */
void Audio_Stop(void);
void Audio_TimerISR(void);                          /* call from the TIM4 update interrupt */

#endif /* AUDIO_H */
