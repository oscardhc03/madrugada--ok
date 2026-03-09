/*
 * audio_controls.c
 *
 *  Created on: 9 mar. 2026
 *      Author: Oscar
 */
#include "audio_controls.h"
#include "fsl_gpio.h"
#include "fsl_port.h"

volatile audio_mode_t g_audioMode = MODE_TRANSPARENT;
volatile float        g_audioGain = 1.0f;

/* Definiciones de Hardware */
#define SW_PORT     PORT0
#define SW_GPIO     GPIO0
#define SW2_PIN     23U
#define SW3_PIN     6U
#define PROC_PIN    10U
#define SW_IRQ      GPIO00_IRQn

void Audio_ControlsInit(void)
{
    /* Los relojes ya están en HardwareInit según tu instrucción */

    /* 1. Configuración de Pines (Entrada para Botones) */
    const port_pin_config_t sw_config = {
        kPORT_PullUp, kPORT_LowPullResistor, kPORT_FastSlewRate,
        kPORT_PassiveFilterDisable, kPORT_OpenDrainDisable, kPORT_LowDriveStrength,
        kPORT_MuxAlt0, kPORT_InputBufferEnable, kPORT_InputNormal, kPORT_UnlockRegister
    };
    PORT_SetPinConfig(SW_PORT, SW2_PIN, &sw_config);
    PORT_SetPinConfig(SW_PORT, SW3_PIN, &sw_config);

    /* 2. Configuración de Pin de Salida (Monitoreo de Procesamiento) */
    const port_pin_config_t proc_config = {
        kPORT_PullDisable, kPORT_LowPullResistor, kPORT_FastSlewRate,
        kPORT_PassiveFilterDisable, kPORT_OpenDrainDisable, kPORT_LowDriveStrength,
        kPORT_MuxAlt0, kPORT_InputBufferDisable, kPORT_InputNormal, kPORT_UnlockRegister
    };
    PORT_SetPinConfig(SW_PORT, PROC_PIN, &proc_config);

    /* 3. Inicializar GPIOs */
    gpio_pin_config_t gpio_in = {kGPIO_DigitalInput, 0};
    gpio_pin_config_t gpio_out = {kGPIO_DigitalOutput, 0};

    GPIO_PinInit(SW_GPIO, SW2_PIN, &gpio_in);
    GPIO_PinInit(SW_GPIO, SW3_PIN, &gpio_in);
    GPIO_PinInit(SW_GPIO, PROC_PIN, &gpio_out);

    /* 4. Configurar Interrupciones */
    GPIO_SetPinInterruptConfig(SW_GPIO, SW2_PIN, kGPIO_InterruptFallingEdge);
    GPIO_SetPinInterruptConfig(SW_GPIO, SW3_PIN, kGPIO_InterruptFallingEdge);

    NVIC_SetPriority(SW_IRQ, 2);
    EnableIRQ(SW_IRQ);
}

void Audio_ToggleProcPin(bool state) {
    if (state) GPIO_PinWrite(SW_GPIO, PROC_PIN, 1U);
    else       GPIO_PinWrite(SW_GPIO, PROC_PIN, 0U);
}

void GPIO00_IRQHandler(void)
{
    uint32_t flags = GPIO_GpioGetInterruptFlags(SW_GPIO);

    /* SW2: Cambiar Filtro */
    if (flags & (1U << SW2_PIN)) {
        g_audioMode = (audio_mode_t)((g_audioMode + 1) % 3);
        GPIO_GpioClearInterruptFlags(SW_GPIO, 1U << SW2_PIN);
    }

    /* SW3: Cambiar Ganancia */
    if (flags & (1U << SW3_PIN)) {
        if (g_audioGain > 0.9f)      g_audioGain = 0.5f;
        else if (g_audioGain > 0.4f) g_audioGain = 0.2f;
        else                         g_audioGain = 1.0f;
        GPIO_GpioClearInterruptFlags(SW_GPIO, 1U << SW3_PIN);
    }
    SDK_ISR_EXIT_BARRIER;
}

