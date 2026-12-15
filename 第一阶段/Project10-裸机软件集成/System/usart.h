#ifndef USART_H
#define USART_H
#include "stm32f4xx.h"
#include <stdio.h>

#define USART_RINGSIZE 256



void APP_USART_Init(USART_TypeDef* USART);
void APP_USART_NVICInit(USART_TypeDef* USART);
uint8_t APP_USART_GetCommand(uint8_t *cmd, uint8_t size);
#endif
