
#include <stm32f10x.h>
#include "adc.h"
#include "delay.h"

void init_adc1_pin(void)
{
    // Habilitar reloj de GPIOA y ADC1
    RCC->APB2ENR |= (1U << 2) | (1U << 9);

    // PA0 y PA1 como entradas analogicas
    GPIOA->CRL &= ~0x000000FFU;

    // Prescaler ADC = PCLK2 / 6
    RCC->CFGR &= ~(3U << 14);
    RCC->CFGR |= (2U << 14);
}

void init_adc1(void)
{
    // Configurar modo Scan
    ADC1->CR1 = (1U << 8);

    ADC1->CR2 = 0;

    // Tiempo de muestreo de 239.5 ciclos
    // para los canales 0 y 1
    ADC1->SMPR2 &= ~0x3FU;
    ADC1->SMPR2 |= 0x3FU;

    // Dos conversiones en la secuencia
    ADC1->SQR1 = (1U << 20);
    ADC1->SQR2 = 0;

    // Primera conversion: canal 0
    // Segunda conversion: canal 1
    ADC1->SQR3 = (0U << 0) | (1U << 5);

    // Encender ADC
    ADC1->CR2 |= (1U << 0);

    delay_ms(1);

    // Reiniciar calibracion
    ADC1->CR2 |= (1U << 3);

    while (ADC1->CR2 & (1U << 3));

    // Calibrar ADC
    ADC1->CR2 |= (1U << 2);

    while (ADC1->CR2 & (1U << 2));

    // Habilitar DMA
    ADC1->CR2 |= (1U << 8);

    // Seleccionar disparo por software
    ADC1->CR2 |= (7U << 17);
    ADC1->CR2 |= (1U << 20);
}

void adc1_start(void)
{
    // Iniciar la secuencia de conversion
    ADC1->CR2 |= (1U << 22);
}
