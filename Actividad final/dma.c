
#include <stm32f10x.h>
#include "dma.h"
#include "adc.h"

// Arreglo donde el DMA almacena los datos del ADC
volatile uint16_t adc_data[2];

void init_dma1(void)
{
    // Habilitar reloj de DMA1
    RCC->AHBENR |= (1U << 0);

    // Deshabilitar canal 1
    DMA1_Channel1->CCR = 0;

    // Limpiar banderas del canal
    DMA1->IFCR = 0x0F;

    // Direccion de origen: registro de datos ADC
    DMA1_Channel1->CPAR = (uint32_t)&ADC1->DR;

    // Direccion de destino: arreglo en SRAM
    DMA1_Channel1->CMAR = (uint32_t)adc_data;

    // Dos datos por transferencia
    DMA1_Channel1->CNDTR = 2;

    // Configuracion del canal
    DMA1_Channel1->CCR =
          (1U << 7)   // Incremento de memoria
        | (1U << 8)   // Periferico de 16 bits
        | (1U << 10)  // Memoria de 16 bits
        | (1U << 12); // Prioridad media
}

uint8_t dma1_read_adc(void)
{
    uint32_t timeout = 1000000U;

    // Deshabilitar canal
    DMA1_Channel1->CCR &= ~(1U << 0);

    // Limpiar banderas
    DMA1->IFCR = 0x0F;

    // Preparar dos nuevas transferencias
    DMA1_Channel1->CNDTR = 2;

    // Habilitar canal DMA
    DMA1_Channel1->CCR |= (1U << 0);

    // Iniciar conversion ADC
    adc1_start();

    // Esperar transferencia completa
    while (!(DMA1->ISR & (1U << 1)))
    {
        if ((DMA1->ISR & (1U << 3)) || (--timeout == 0))
        {
            DMA1_Channel1->CCR &= ~(1U << 0);
            return 0;
        }
    }

    DMA1_Channel1->CCR &= ~(1U << 0);

    DMA1->IFCR = 0x0F;

    return 1;
}
