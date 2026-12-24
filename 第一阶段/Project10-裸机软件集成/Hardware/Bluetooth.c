#include "Bluetooth.h"

static void SendAcc(void);
static void SendGyro(void);
static void SendMag(void);
static void SendBaro(void);
/**
  @brief 初始化蓝牙
  */
void APP_BlueTooth_Init(void){
	APP_USART_Init(USART1);
	APP_USART_NVICInit(USART1);
}

/**
  @brief 蓝牙处理信号，并发送对应测量值
  */
void APP_BlueTooth_Process(void){
	uint8_t cmd[10];
	if(APP_USART_GetCommand(cmd, sizeof(cmd))!=0) return;

    if(strcmp((const char *)cmd, "CLK") == 0)//电池冷启动时查询实际的PLL输入源
    {
        if((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
            APP_USART_WriteString(USART1, (uint8_t *)"CLK,NO_PLL\r\n");
        else if(RCC->PLLCFGR & RCC_PLLCFGR_PLLSRC)
            APP_USART_WriteString(USART1, (uint8_t *)"CLK,HSE\r\n");
        else
            APP_USART_WriteString(USART1, (uint8_t *)"CLK,HSI\r\n");
    }
    else if(strcmp((const char *)cmd, "ACC") == 0)//发送加速度
    {
        SendAcc();
    }
    else if(strcmp((const char *)cmd, "GYRO") == 0)//发送角速度
    {
        SendGyro();
    }
    else if(strcmp((const char *)cmd, "MAG") == 0)//发送磁感应强度
    {
        SendMag();
    }
    else if(strcmp((const char *)cmd, "BARO") == 0)//发送气压
    {
        SendBaro();
    }
    else if(strcmp((const char *)cmd, "ALL") == 0)
    {
        SendAcc();
		SendGyro();
		SendMag();
		SendBaro();
    }
    else
    {
		uint8_t default_send[20] = "Unknown_Request\r\n";
        APP_USART_WriteString(USART1, default_send);
    }
}
/**
  @brief 蓝牙发送加速度计测量结果
  */
static void SendAcc(void){
	MPUdata data = APP_MPU6050_Getdata();
	char reply[64];
	//将数据转换成字符串格式
	snprintf(reply, sizeof(reply), "ACC,%d,%d,%d,mg\r\n",
			(int)(data.ax_out * 1000.0f),
			(int)(data.ay_out * 1000.0f),
			(int)(data.az_out * 1000.0f));
	//发送数据
	APP_USART_WriteString(USART1, (uint8_t *)reply);
}
/**
  @brief 蓝牙发送陀螺仪测量结果
  */
static void SendGyro(void){
	MPUdata data = APP_MPU6050_Getdata();
	char reply[64];
	//将数据转换成字符串格式
	snprintf(reply, sizeof(reply), "GYRO,%d,%d,%d,mdps\r\n",
			(int)(data.gx_out * 1000.0f),
			(int)(data.gy_out * 1000.0f),
			(int)(data.gz_out * 1000.0f));
	APP_USART_WriteString(USART1, (uint8_t *)reply);
}
/**
  @brief 蓝牙发送磁力计测量结果
  */
static void SendMag(void){
	HMCdata data = APP_HMC5883L_Getdata();
	char reply[64];
	snprintf(reply, sizeof(reply), "MAG,%d,%d,%d,mG\r\n",
			(int)(data.bx_out * 1000.0f),
			(int)(data.by_out* 1000.0f),
			(int)(data.bz_out* 1000.0f));
	APP_USART_WriteString(USART1, (uint8_t *)reply);
}
/**
  @brief 蓝牙发送气压计测量结果
  */
static void SendBaro(void){
	float pressure = APP_MS5611_Getdata();
	int p100 = (int)(pressure * 100.0f + 0.5f);
	char reply[32];
	snprintf(reply, sizeof(reply), "BARO,%d.%02d,mbar\r\n",p100 / 100, p100 % 100);
	APP_USART_WriteString(USART1, (uint8_t *)reply);
}
