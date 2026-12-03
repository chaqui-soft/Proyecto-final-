
#ifndef DMA_H
#define DMA_H

#include <stm32f10x.h>

extern volatile uint16_t adc_data[2];

void init_dma1(void);
uint8_t dma1_read_adc(void);

#endif
