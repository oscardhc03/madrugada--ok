/*
 * timer_app.c
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */
#include "timer_app.h"

volatile bool g_SampleReady = false;

void Timer_Init(void) {
    SysTick_Config(SystemCoreClock / SAMPLING_FREQ);
}

void SysTick_Handler(void) {
    g_SampleReady = true;
}

