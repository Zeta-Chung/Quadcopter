#include "receiver.h"

static uint8_t receiverdma[RECEIVER_DMACACHE];
static uint8_t SBUSframe[SBUS_SIZE];
static uint8_t DMAWrite = 0; //查看NDTR时，DMA下次将搬运的数组下标
static uint8_t DMARead = 0;  //程序接下来要读取的下标
static uint32_t last_valid_time = 0;//存储正常帧的时间，用于超时判断
static uint8_t SBUS = 0;//向SBUS数组内写入数据的索引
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
		uint8_t tmp = usart6_ndtr;
		DMAWrite = (RECEIVER_DMACACHE- tmp)%RECEIVER_DMACACHE;
		//循环读取字节
		while(DMARead != DMAWrite){
			uint8_t data = receiverdma[DMARead];
			DMARead = (DMARead+1)%RECEIVER_DMACACHE;
			//寻找帧头
			if(SBUS==0 && data!=0x0F){
				continue;
			}
			//接收一个完整的SBUS帧
			if(SBUS<SBUS_SIZE){
				SBUSframe[SBUS++]=data;
				if(SBUS == SBUS_SIZE )//判断是否接收完成
				{
					if(SBUSframe[SBUS_SIZE -1]==0)//判断是否接收到帧尾
					{
						if(SBUSframe[23]&0x08)	//检查传输是否失控
							receiver_valid = 0;
						else if(!(SBUSframe[23]&0x04))//检查传输是否丢帧
						{
							throttle_raw = (SBUSframe[3]>>6)| (SBUSframe[4]<<2)|((SBUSframe[5]&0x01)<<10);
							last_valid_time = g_ms_ticks;
							receiver_valid = 1;
						}
					}
					SBUS = 0;//清零SBUS帧索引
				}
			}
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
	if(throttle_out>2000) throttle_out=2000;
	if(throttle_out<1000) throttle_out=1000;
	//预备将throttle_raw转换成throttle_out
}
