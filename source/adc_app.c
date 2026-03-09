/*
 * adc_app.c
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */


#include "adc_app.h"

void ADC_App_Init(void) {
    lpadc_config_t lpadcConfigStruct;
    lpadc_conv_command_config_t lpadcCommandConfigStruct;
    lpadc_conv_trigger_config_t lpadcTriggerConfigStruct;

    LPADC_GetDefaultConfig(&lpadcConfigStruct);
    lpadcConfigStruct.enableAnalogPreliminary = true;
    LPADC_Init(DEMO_LPADC_BASE, &lpadcConfigStruct);

    /* Calibración */
    LPADC_DoAutoCalibration(DEMO_LPADC_BASE);

    /* Configuración de Comando */
    LPADC_GetDefaultConvCommandConfig(&lpadcCommandConfigStruct);
    lpadcCommandConfigStruct.channelNumber = DEMO_LPADC_USER_CHANNEL;
    LPADC_SetConvCommandConfig(DEMO_LPADC_BASE, DEMO_LPADC_USER_CMDID, &lpadcCommandConfigStruct);

    /* Configuración de Trigger */
    LPADC_GetDefaultConvTriggerConfig(&lpadcTriggerConfigStruct);
    lpadcTriggerConfigStruct.targetCommandId = DEMO_LPADC_USER_CMDID;
    lpadcTriggerConfigStruct.enableHardwareTrigger = false;
    LPADC_SetConvTriggerConfig(DEMO_LPADC_BASE, 0U, &lpadcTriggerConfigStruct);
}

uint16_t ADC_App_Read(void) {
    lpadc_conv_result_t lpadcResultStruct;

    LPADC_DoSoftwareTrigger(DEMO_LPADC_BASE, 1U);

    while (!LPADC_GetConvResult(DEMO_LPADC_BASE, &lpadcResultStruct, 0U));

    /* Retornamos escalado a 12 bits */
    return (uint16_t)(lpadcResultStruct.convValue >> 3U);
}
