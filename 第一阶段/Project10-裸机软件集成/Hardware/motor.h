#ifndef MOTOR_H
#define MOTOR_H
#define THROTTLE_MIN_PULSE      1000U   //最低油门脉宽
#define THROTTLE_MAX_PULSE      2000U   //最高油门脉宽 
#include "TIM.h"


void APP_Motor_Init(void);
void APP_Motor_SetPulse(uint8_t id, uint16_t pulse);
void APP_Motor_SetAllPulse(uint16_t pulse1, uint16_t pulse2, uint16_t pulse3, uint16_t pulse4);

#endif
