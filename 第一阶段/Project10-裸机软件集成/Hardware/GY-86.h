#ifndef GY_86_H
#define GY_86_H


#define MS5611_ADDR 0x77  //当前模块的 MS5611的七位地址是0x77
#define UPDATE_TIME 1000  //每1000ms采样一次

#include "stm32f4xx.h"
#include "SI2C.h"
#include "main.h"

extern volatile uint32_t g_ms_ticks;
extern volatile uint8_t status;

//定义输出读取值的格式
typedef struct{
	float ax_out;
	float ay_out;
	float az_out;
	float gx_out;
	float gy_out;
	float gz_out;
	float tem_out;
}MPUdata;

typedef struct{
	float bx_out;
	float by_out;
	float bz_out;
}HMCdata;

typedef struct{
	//校准系数
	uint16_t c1,c2,c3,c4,c5,c6;
	//原始数据
	uint32_t d1;//原始读取气压
	uint32_t d2;//原始读取温度
	//校验后数据
	int32_t t;//温度，单位0.01°C
	int32_t p;//气压，单位0.01mbar
}MSdata;

void APP_GY86_Init(void);
uint8_t APP_MPU6050_Update(void);
MPUdata APP_MPU6050_Getdata(void);
uint8_t APP_HMC5883L_Update(void);
HMCdata APP_HMC5883L_Getdata(void);
void APP_MS5611_Update(void);
float APP_MS5611_Getdata(void);
uint8_t APP_GY86_Process(void);
#endif
