
#include <stm32f10x.h>

void delay_ms(uint16_t t)
{
    SysTick->CTRL = 0;

    // Configurar periodo de 1 ms
    SysTick->LOAD = (SystemCoreClock / 1000U) - 1U;

    SysTick->VAL = 0;

    // Habilitar SysTick usando reloj del procesador
    SysTick->CTRL = (1U << 2) | (1U << 0);

    while (t > 0)
    {
        while (!(SysTick->CTRL & (1U << 16)));

        t--;
    }

    SysTick->CTRL = 0;
}
