#include "usart.h"

char usart_cmd_line[USART_CMDSIZE];           //存储读出的一条含转义字符的命令
uint8_t usart_cmd_len = 0;          //一条命令的长度
typedef enum{
	USART_CMD_IDLE, 
	USART_CMD_RECEIVING, 
	USART_CMD_DISCARD
}USART_CmdState;//蓝牙接收的状态变量
static USART_CmdState cmd_state = USART_CMD_IDLE;

/////
//@brief 初始化USART外设
//@param USARTx - 需要初始化的USART外设
/////
void APP_USART_Init(USART_TypeDef* USARTx){
	if(USARTx == USART1){
		//使能时钟
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
		RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
		//--配置GPIO引脚--//
		//设置复用模式
		GPIOA->MODER &= ~((3U<<18)|(3U<<20));
		GPIOA->MODER |= ((2U<<18)|(2U<<20));
		//设置推挽输出
		GPIOA->OTYPER &= ~((1U<<9)|(1U<<10));
		//设置端口上拉
		GPIOA->PUPDR &= ~((3U<<18)|(3U<<20));
		GPIOA->PUPDR |= ((1U<<18)|(1U<<20));
		//设置速度为50MHz
		GPIOA->OSPEEDR &= ~((3U<<18)|(3U<<20));
		GPIOA->OSPEEDR |= ((2U<<18)|(2U<<20));
		//设置AF07复用映射
		GPIOA->AFR[1] &= ~((0xFU<<4)|(0xFU<<8));
		GPIOA->AFR[1] |= ((7U<<4)|(7U<<8));
		//--配置USART1参数--//
		//关闭USART
		USARTx->CR1 &= ~USART_CR1_UE;
		//设置16倍采样、8位数据、无奇偶校验
		USARTx->CR1 &= ~(USART_CR1_OVER8 | USART_CR1_M | USART_CR1_PCE | USART_CR1_PS);
		//设置异步模式、1位停止位
		USARTx->CR2 &= ~(USART_CR2_CLKEN | USART_CR2_STOP);
		//关闭RTS、CTS硬件流控
		USARTx->CR3 &= ~(USART_CR3_RTSE | USART_CR3_CTSE);
		//PCLK2为84MHz，由公式设置9600波特率
		USARTx->BRR = 0x222E;
		//--开启USART1的中断源--//
		USARTx->CR1 |= USART_CR1_RXNEIE;
	}
	else if(USARTx == USART2){
		//使能时钟
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
		RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
		//--配置GPIO引脚--//
		//设置复用模式
		GPIOA->MODER &= ~((3U<<4)|(3U<<6));
		GPIOA->MODER |= ((2U<<4)|(2U<<6));
		//设置推挽输出
		GPIOA->OTYPER &= ~((1U<<2)|(1U<<3));
		//设置端口上拉
		GPIOA->PUPDR &= ~((3U<<4)|(3U<<6));
		GPIOA->PUPDR |= ((1U<<4)|(1U<<6));
		//设置速度为50MHz
		GPIOA->OSPEEDR &= ~((3U<<4)|(3U<<6));
		GPIOA->OSPEEDR |= ((2U<<4)|(2U<<6));
		//设置AF07复用映射
		GPIOA->AFR[0] &= ~((0xFU<<8)|(0xFU<<12));
		GPIOA->AFR[0] |= ((7U<<8)|(7U<<12));
	}
	else if(USARTx == USART6){
		//使能时钟
		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
		RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
		//--配置GPIO引脚--//
		//设置复用模式
		GPIOC->MODER &= ~((3U<<12)|(3U<<14));
		GPIOC->MODER |= ((2U<<12)|(2U<<14));
		//设置推挽输出
		GPIOC->OTYPER &= ~((1U<<6)|(1U<<7));
		//设置端口上拉
		GPIOC->PUPDR &= ~((3U<<12)|(3U<<14));
		GPIOC->PUPDR |= ((1U<<12)|(1U<<14));
		//设置速度为50MHz
		GPIOC->OSPEEDR &= ~((3U<<12)|(3U<<14));
		GPIOC->OSPEEDR |= ((2U<<12)|(2U<<14));
		//设置AF08复用映射
		GPIOC->AFR[0] &= ~((0xFU<<24)|(0xFU<<28));
		GPIOC->AFR[0] |= ((8U<<24)|(8U<<28));
		//--配置USART6参数--//
		USARTx->CR1 &= ~(USART_CR1_UE);//关闭USART6
		USARTx->CR1 &= ~(USART_CR1_OVER8);//设置16倍过采样
		USARTx->CR1 |= USART_CR1_M;    //设置9位数据位
		USARTx->CR1 |= USART_CR1_PCE;  //开启校验位
		USARTx->CR1 &= ~(USART_CR1_PS);//选择偶校验
		USARTx->CR2 &= ~(USART_CR2_CLKEN);//开启异步模式
		USARTx->CR2 &= ~(USART_CR2_STOP_0);
		USARTx->CR2 |= USART_CR2_STOP_1;   //设置2位停止位
		USARTx->BRR = 0x0348;          //由换算公式设置波特率为100000
		USARTx->CR3 &= ~(USART_CR3_RTSE | USART_CR3_CTSE);//关闭RTS和CTS
		USARTx->CR3 |= USART_CR3_DMAR;    //使能DMA模式
		//--开启USART6的中断源--//
		USARTx->CR1 |= USART_CR1_IDLEIE;
		
	}
	//使能发送和接收
	USARTx->CR1 |= (USART_CR1_TE | USART_CR1_RE);
	//最后使能USART
	USARTx->CR1 |= USART_CR1_UE;
}
//---//
//@brief 使能USART的NVIC中断控制
//@param 需要使能的USART编号
//---//
void APP_USART_NVICInit(USART_TypeDef *USARTx){
	if(USARTx == USART6){
		NVIC->IP[USART6_IRQn] = 2<<4;//设置抢占优先级2
		NVIC->ISER[2] |= 1<<7;       //使能USART6中断
	}
	if(USARTx == USART1){
		NVIC->IP[USART1_IRQn] = 3<<4;//设置抢占优先级3
		NVIC->ISER[1] |= 1<<5;
	}
}
//---//
//@brief USART发送单字节数据
//@param USARTx - 发送数据的USART编号
//@param data - 发送的数据
//--//
void APP_USART_WriteByte(USART_TypeDef* USARTx,uint8_t data){
	while(!(USARTx->SR & USART_SR_TXE));
	USARTx->DR = data;
}
//---//
//@brief USART发送多字节数据
//@param USARTx - 发送数据的USART编号
//@param data - 发送数据缓冲区的指针
void APP_USART_WriteString(USART_TypeDef *USARTx, uint8_t* data){
	while(*data != '\0'){
		APP_USART_WriteByte(USARTx, *data);
		data++;
	}
}
//---//
//@brief USART接收单字节
//@param USARTx - 接收数据的USART编号
//---//
void APP_USART_ReadByte(USART_TypeDef* USARTx, uint8_t* data){
	while(!(USARTx->SR & USART_SR_RXNE));
	*data = (uint8_t)USARTx->DR;
}
/////
//@brief USART处理读到的指令信息
//@param cmd - 命令字符串
//@param size - 命令字符串最大长度
//@retval 0 - 读取到有效完整命令
//@retval 1 - 读取指令不完整或为空
/////
uint8_t APP_USART_GetCommand(uint8_t *cmd, uint8_t size)
{
	while(usart_rx_write != usart_rx_read)
	{	
		//读取命令
		uint8_t c = usart_rx_ring[usart_rx_read];
		usart_rx_read = (uint16_t)((usart_rx_read + 1) % USART_RINGSIZE);
		switch(cmd_state){
			case USART_CMD_IDLE:
				if(c != '\r'&&c != '\n')
				{
					usart_cmd_len = 0;
					usart_cmd_line[usart_cmd_len++]=c;
					cmd_state = USART_CMD_RECEIVING;
				}
				break;
			case USART_CMD_RECEIVING:
				//到末尾时
				if(c == '\r' || c == '\n')
				{
					if(usart_cmd_len > 0)//将缓冲区写入命令
					{
						uint8_t i;
						for(i = 0; i < usart_cmd_len && i < size - 1; i++)
							cmd[i] = usart_cmd_line[i];
						cmd[i] = '\0';
						usart_cmd_len = 0;
						cmd_state = USART_CMD_IDLE;
						return 0;
					}
				}
				//未到末尾且未超出最大长度时
				else if(usart_cmd_len <USART_CMDSIZE - 1)
				{
					usart_cmd_line[usart_cmd_len++] = c;
				}
				//其余出错情况
				else
				{
					usart_cmd_len = 0;
					cmd_state = USART_CMD_DISCARD;
				}
				break;
			case USART_CMD_DISCARD:
				if(c == '\r' || c == '\n')
				{
					usart_cmd_len = 0;
					cmd_state = USART_CMD_IDLE;
				}
				break;
		}
	}
	return 1;
}


