#include "receiver.h"

static uint8_t receiverdma[RECEIVER_DMACACHE];
static uint8_t SBUSframe[SBUS_SIZE];
static uint8_t DMAWrite = 0; //查看NDTR时，DMA下次将搬运的数组下标
static uint8_t DMARead = 0;  //程序接下来要读取的下标
static uint32_t last_valid_time = 0;//存储正常帧的时间，用于超时判断
uint8_t receiver_valid = 0;//接受状态，0表示无效，1表示有效
volatile uint16_t throttle_raw = 0;//油门原始值
static volatile uint16_t throttle_out = 0;

static void throttle_transform(void);

//---//
//@brief 初始化接收机
//---//
void APP_Receiver_Init(void)
{
    APP_USART_Init(USART6);
	if(APP_DMA_USART6RX_Init(receiverdma,sizeof(receiverdma))!=0){
		status = 1;
		return;
	}
	APP_USART_NVICInit(USART6);
}

//---//
//@Brief 接收机处理信息
//---//
void APP_Receiver_Process(void){
	//检查USART是否接收完毕
	if(usart6_idle != 0){
		//清零状态位
		usart6_idle = 0;
		//计算下次将写入的位置
		uint16_t tmp = usart6_ndtr;
		DMAWrite = (RECEIVER_DMACACHE- tmp)%RECEIVER_DMACACHE;
		//计算本次收到的字节数，长度异常则丢弃
		uint8_t count = (DMAWrite + RECEIVER_DMACACHE - DMARead)%RECEIVER_DMACACHE;
		if(count%SBUS_SIZE){
			DMARead = DMAWrite;//读写位置相同, 等待下一轮传入数据
		}
		//处理所有未读取帧
		while(DMARead != DMAWrite){
			//读取完整的25字节
			for(uint8_t i=0;i<SBUS_SIZE;i++){
				SBUSframe[i] = receiverdma[DMARead];
				DMARead = (DMARead+1)%RECEIVER_DMACACHE;
			}
			//检查帧头帧尾是否正确
			if(SBUSframe[0] != 0x0F || SBUSframe[SBUS_SIZE-1]!=0)
				continue;
			//检查是否失控
			if(SBUSframe[23]&0x08){
				receiver_valid = 0;
				continue;
			}
			//检查丢帧
			if(SBUSframe[23] & 0x04)
				continue;
			//解析油门
			throttle_raw = (SBUSframe[3] >> 6) |
						   (SBUSframe[4] << 2) |
						   ((SBUSframe[5] & 0x01) << 10);
			last_valid_time = g_ms_ticks;
			receiver_valid = 1;
		}
	}
	//检查是否超时
	if((uint32_t)(g_ms_ticks - last_valid_time)>=100U){
		receiver_valid = 0;
	}
}
//---//
// @brief 检测接收到的数据是否有效
// @retval receiver_valid - 0表示无效, 1表示有效
//---//
uint8_t APP_Receiver_IsValid(void){
	return receiver_valid;
}
//---//
//@brief 传递油门值
//@retval 油门的值, 范围是1000-2000
//---//
uint16_t APP_Receiver_GetThrottle(void){
	throttle_transform();
	return throttle_out;
}

/**
  @brief 将油门测量的原始值转换为输出值
  */
static void throttle_transform(void){
	//计算得原始油门输出为200-1800, 映射到PWM输出的1000-2000
	throttle_out = 1000 + ((throttle_raw-200)*5)/(8);
	//控制边界条件
	if(throttle_out>2000) throttle_out=2000;
	if(throttle_out<1000) throttle_out=1000;
}
