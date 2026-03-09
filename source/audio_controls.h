/*
 * audio_controls.h
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */

#ifndef AUDIO_CONTROLS_H_
#define AUDIO_CONTROLS_H_

#include "fsl_common.h"

/* Modos de Audio */
typedef enum {
    MODE_TRANSPARENT = 0,
    MODE_LPF,           /* Low Pass Filter */
    MODE_HPF            /* High Pass Filter */
} audio_mode_t;

/* Variables Globales (extern para que main las vea) */
extern volatile audio_mode_t g_audioMode;
extern volatile float        g_audioGain;

/* Prototipos */
void Audio_ControlsInit(void);
void Audio_ToggleProcPin(bool state);

#endif /* AUDIO_CONTROLS_H_ */
