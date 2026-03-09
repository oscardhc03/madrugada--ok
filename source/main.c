#include "board.h"
#include "app.h"
#include "pin_mux.h"
#include "fsl_debug_console.h"
#include "fsl_spc.h"
#include "adc_app.h"
#include "dac_app.h"
#include "audio_controls.h"
#include "timer_app.h"
/* Coeficientes h1 y h2 de la Práctica */
/* Filtro Pasa-Altas h11(n) */
const float h1[] = {0.0341f, 0.0146f, -0.0183f, -0.0604f, -0.1000f, 0.8113f,
                    -0.1000f, -0.0604f, -0.0183f, 0.0146f, 0.0341f};

/* Filtro Pasa-Bajas h22(n) */
const float h2[] = {0.0414f, 0.0525f, 0.0630f, 0.0718f, 0.0778f, 0.0800f,
                    0.0778f, 0.0718f, 0.0630f, 0.0525f, 0.0414f};

float x_buffer[11] = {0}; // Buffer de entrada


int main(void) {
    /* 1. Hardware base (Pines, Relojes y SPC definidos en BOARD_InitHardware) */
    BOARD_InitHardware();

    /* Configura P4_1 como salida digital */
	gpio_pin_config_t led_config = {kGPIO_DigitalOutput, 0};
	GPIO_PinInit(GPIO4, 1U, &led_config);

    /* 2. Inicialización de los módulos creados */
    ADC_App_Init();
    DAC_App_Init();
    Audio_ControlsInit();
    Timer_Init(); /*Frecuencia de muestreo a 22,050 Hz*/

    PRINTF("Sistema PDS Modular Iniciado.\r\n");
	PRINTF("Fs: %d Hz | Modo: %d | Ganancia: %.2f\r\n", SAMPLING_FREQ, g_audioMode, g_audioGain);

	while(1) {
	        /* ESPERAR AL TIMER (Frecuencia de Muestreo Constante) */
	        while(!g_SampleReady);
	        g_SampleReady = false;

	        /* TOGGLE del pin P4_1 */
	                /* Al conmutar cada vez que g_SampleReady es true, obtendrás
	                   una onda cuadrada cuya frecuencia será exactamente Fs / 2 */
	                GPIO_PortToggle(GPIO4, 1U << 1U);
	        /* 1. Captura y Normalización */
	        uint16_t adc_raw = ADC_App_Read();
	        float x_n = (float)adc_raw / 4095.0f;

	        /* --- INICIO PROCESAMIENTO (Medir con osciloscopio en P0_10) --- */
	        Audio_ToggleProcPin(true);

	        /* 2. Actualizar Buffer (Desplazamiento para convolución) */
	        for(int i = 10; i > 0; i--) {
	            x_buffer[i] = x_buffer[i-1];
	        }
	        x_buffer[0] = x_n;

	        float y_n = 0;

	        /* 3. Selección de Sistema (Convolución en tiempo real) */
	        switch(g_audioMode) {
	            case MODE_TRANSPARENT:
	                y_n = x_buffer[0];
	                break;

	            case MODE_LPF: /* Convolución con h2 (Pasa-Bajas) */
	                for(int n = 0; n < 11; n++) {
	                    y_n += h2[n] * x_buffer[n];
	                }
	                break;

	            case MODE_HPF: /* Convolución con h1 (Pasa-Altas) */
	                for(int n = 0; n < 11; n++) {
	                    y_n += h1[n] * x_buffer[n];
	                }
	                break;
	        }

	        /* 4. Aplicar Control de Amplitud (Gana controlada por SW3) */
	        y_n *= g_audioGain;

	        /* --- FIN PROCESAMIENTO --- */
	        Audio_ToggleProcPin(false);

	        /* 5. Saturación y Salida al DAC */
	        if (y_n > 1.0f) y_n = 1.0f;
	        if (y_n < 0.0f) y_n = 0.0f;

	        DAC_App_Write((uint16_t)(y_n * 4095.0f));
	    }
	    return 0;
	}
