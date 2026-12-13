/* audio.h : PWM audio on TIM4 CH3 (PB8) through the RC filter to the 3.5 mm line-out jack. */
#ifndef AUDIO_H
#define AUDIO_H

#include "board.h"

/* Firmware volume cap, of 255. The jack is a line-level output into a powered
 * speaker. Raise this only while listening for distortion on that speaker. */
#define AUDIO_VOL_MAX   48U

void Audio_Init(void);                              /* start the PWM carrier */
void Audio_Tone(uint16_t freq_hz, uint8_t volume);  /* volume is clamped to AUDIO_VOL_MAX */
void Audio_Stop(void);
void Audio_TimerISR(void);                          /* call from the TIM4 update interrupt */

#endif /* AUDIO_H */
