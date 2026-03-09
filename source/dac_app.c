/*
 * dac_app.c
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */

#include "dac_app.h"
void DAC_App_Init(void) {
    dac_config_t dacConfigStruct;

    DAC_GetDefaultConfig(&dacConfigStruct);
    dacConfigStruct.referenceVoltageSource = kDAC_ReferenceVoltageSourceAlt1;
    DAC_Init(DAC0, &dacConfigStruct);
    DAC_Enable(DAC0, true);
}
