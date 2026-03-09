/*
 * adc_app.h
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */

#ifndef ADC_APP_H_
#define ADC_APP_H_

#include "fsl_lpadc.h"

/* Definiciones */
#define DEMO_LPADC_BASE             ADC0
#define DEMO_LPADC_USER_CHANNEL     2U    /* Pin U12 - ADC0_A2 */
#define DEMO_LPADC_USER_CMDID       1U

/* Prototipos */
void ADC_App_Init(void);
uint16_t ADC_App_Read(void);


#endif /* ADC_APP_H_ */
