/*
 * dac_app.h
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */

#ifndef DAC_APP_H_
#define DAC_APP_H_

#include "fsl_dac.h"

void DAC_App_Init(void);
static inline void DAC_App_Write(uint16_t value) {
    DAC_SetData(DAC0, value);
}


#endif /* DAC_APP_H_ */
