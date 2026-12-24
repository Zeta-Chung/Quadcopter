#ifndef RECEIVER_H
#define RECEIVER_H
#include "dma.h"
#include "usart.h"

#define RECEIVER_DMACACHE 256
#define SBUS_SIZE 25
extern volatile uint8_t status;
extern volatile uint8_t usart6_idle;
extern volatile uint16_t usart6_ndtr;
extern volatile uint32_t g_ms_ticks;

void APP_Receiver_Init(void);
void APP_Receiver_Process(void);
uint8_t APP_Receiver_IsValid(void);
uint16_t APP_Receiver_GetThrottle(void);
#endif
