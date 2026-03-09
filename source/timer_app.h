/*
 * timer_app.h
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */

#ifndef TIMER_APP_H_
#define TIMER_APP_H_

#include "fsl_common.h"
#define SAMPLING_FREQ 22050U

extern volatile bool g_SampleReady;
void Timer_Init(void);

#endif /* TIMER_APP_H_ */
