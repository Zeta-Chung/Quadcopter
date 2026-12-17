#ifndef USART_H
#define USART_H
#include "stm32f4xx.h"
#include <stdio.h>
#include <string.h>

#define USART_RINGSIZE 64
#define USART_CMDSIZE 64

extern volatile uint8_t usart_rx_ring[USART_RINGSIZE];
extern volatile uint8_t usart_rx_write;
extern volatile uint8_t usart_rx_read;

void APP_USART_Init(USART_TypeDef* USART);
void APP_USART_NVICInit(USART_TypeDef* USART);
void APP_USART_WriteByte(USART_TypeDef* USARTx,uint8_t data);
void APP_USART_WriteString(USART_TypeDef *USARTx, uint8_t* data);
void APP_USART_ReadByte(USART_TypeDef *USARTx, uint8_t *data);
uint8_t APP_USART_GetCommand(uint8_t *cmd, uint8_t size);
#endif
