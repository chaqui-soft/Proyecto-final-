
#include <stm32f10x.h>

void init_usart1_pin(void)
{
    // Habilitar USART1, GPIOA y AFIO
    RCC->APB2ENR |= (1U << 14)
                  | (1U << 2)
                  | (1U << 0);

    // Limpiar configuracion de PA9 y PA10
    GPIOA->CRH &= ~0x00000FF0U;

    // PA9: salida alternativa push-pull
    GPIOA->CRH |= (0xBU << 4);

    // PA10: entrada flotante
    GPIOA->CRH |= (0x4U << 8);
}

void init_usart1(void)
{
    uint32_t pclk2;
    uint32_t prescaler;

    pclk2 = SystemCoreClock;

    prescaler = (RCC->CFGR >> 11) & 7U;

    if (prescaler >= 4U)
        pclk2 >>= (prescaler - 3U);

    // Configuracion 9600 baudios, 8N1
    USART1->CR1 = 0;
    USART1->CR2 = 0;
    USART1->CR3 = 0;

    USART1->BRR = (pclk2 + 4800U) / 9600U;

    // Habilitar USART, transmisor y receptor
    USART1->CR1 = (1U << 13)
                | (1U << 3)
                | (1U << 2);
}

void usart1_sendbyte(unsigned char c)
{
    // Esperar registro de transmision disponible
    while (!(USART1->SR & (1U << 7)));

    USART1->DR = c;
}

void usart1_sendstring(char s[])
{
    uint32_t i = 0;

    while (s[i] != '\0')
    {
        usart1_sendbyte(s[i]);
        i++;
    }
}

uint8_t usart1_receivebyte(void)
{
    while (!(USART1->SR & (1U << 5)));

    return (uint8_t)USART1->DR;
}
