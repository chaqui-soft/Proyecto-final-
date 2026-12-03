
#include <stm32f10x.h>
#include <stdio.h>
#include <math.h>

#include "adc.h"
#include "dma.h"
#include "usart.h"
#include "delay.h"

#define VREF       3.3f
#define V_SENSOR   5.0f
#define ADC_MAX    4095.0f

#define R1         4700.0f
#define R2         4700.0f
#define R0_NTC     10000.0f
#define BETA       3435.0f
#define T0         298.15f

/* Variables para observar en Debug */
volatile float voltaje_humedad;
volatile float voltaje_temperatura;
volatile float resistencia_ntc;
volatile float humedad;
volatile float temperatura;

int main(void)
{
    char mensaje[80];

    long humedad_x100;
    long temperatura_x100;

    SystemCoreClockUpdate();

    /* Inicializacion de perifericos */
    init_usart1_pin();
    init_usart1();

    init_adc1_pin();
    init_adc1();

    init_dma1();

    usart1_sendstring(
        "ADC_H,ADC_T,HR_x100,T_x100\r\n"
    );

    while (1)
    {
        if (dma1_read_adc())
        {
            /* Conversion ADC a voltaje */
            voltaje_humedad =
                adc_data[0] * VREF / ADC_MAX;

            voltaje_temperatura =
                adc_data[1] * VREF / ADC_MAX;

            /* Calcular humedad relativa */
            humedad = voltaje_humedad / 0.03f;

            /* -1 indica una lectura fuera de rango */
            humedad_x100 = -1;
            temperatura_x100 = -1;

            if (humedad >= 20.0f &&
                humedad <= 90.0f)
            {
                humedad_x100 =
                    (long)(humedad * 100.0f + 0.5f);
            }

            /* Calcular resistencia del termistor */
            if (voltaje_temperatura > 0.0f)
            {
                resistencia_ntc =
                    (V_SENSOR * R2 /
                    voltaje_temperatura) - R1 - R2;

                if (resistencia_ntc > 0.0f)
                {
                    /* Ecuacion Beta del NTC */
                    temperatura =
                        1.0f /
                        ((1.0f / T0) +
                        (1.0f / BETA) *
                        logf(resistencia_ntc / R0_NTC))
                        - 273.15f;

                    if (temperatura >= 0.0f &&
                        temperatura <= 60.0f)
                    {
                        temperatura_x100 =
                            (long)(temperatura *
                            100.0f + 0.5f);
                    }
                }
            }

            /* Formar cadena de datos */
            sprintf(mensaje, "%u,%u,%ld,%ld\r\n",
                    (unsigned int)adc_data[0],
                    (unsigned int)adc_data[1],
                    humedad_x100,
                    temperatura_x100);

            /* Transmitir mediante USART */
            usart1_sendstring(mensaje);
        }
        else
        {
            usart1_sendstring("ERROR DMA\r\n");

            while (1);
        }

        delay_ms(3000);
    }
}
