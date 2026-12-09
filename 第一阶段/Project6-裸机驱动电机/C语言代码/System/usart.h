#ifndef USART_H
#define USART_H
#include "stm32f4xx.h"
#include <stdio.h>

void APP_USART_Init(USART_TypeDef* USART);
void APP_USART_NVICInit(USART_TypeDef* USART);

#endif
