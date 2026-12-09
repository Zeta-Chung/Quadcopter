#include "USART.h"

/////
//@brief 初始化USART外设
//@param USARTx - 需要初始化的USART外设
/////
/***
void APP_USART_Init(USART_TypeDef* USARTx){
	if(USARTx == USART1){
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
		//设置GPIO复用功能
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);
		//初始化GPIO口
		GPIO_InitTypeDef GPIO_InitStruct;
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9|GPIO_Pin_10;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
		GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
		GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_Init(GPIOA,&GPIO_InitStruct);
	}
	else if(USARTx == USART2){
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
		//设置GPIO复用功能
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_USART2);
		GPIO_PinAFConfig(GPIOA,GPIO_PinSource3,GPIO_AF_USART2);
		//初始化GPIO口
		GPIO_InitTypeDef GPIO_InitStruct;
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2|GPIO_Pin_3;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
		GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
		GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_Init(GPIOA,&GPIO_InitStruct);
	}
	else if(USARTx == USART6){
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART6,ENABLE);
		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
		//设置GPIO复用功能
		GPIO_PinAFConfig(GPIOC,GPIO_PinSource6,GPIO_AF_USART6);
		GPIO_PinAFConfig(GPIOC,GPIO_PinSource7,GPIO_AF_USART6);
		//初始化GPIO口
		GPIO_InitTypeDef GPIO_InitStruct;
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
		GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
		GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_Init(GPIOB,&GPIO_InitStruct);
	}
	
	USART_InitTypeDef US;
	US.USART_BaudRate = 9600;
	US.USART_StopBits = USART_StopBits_1;
	US.USART_Mode = USART_Mode_Rx|USART_Mode_Tx;
	US.USART_Parity = USART_Parity_No;
	US.USART_WordLength = USART_WordLength_8b;
	US.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Init(USARTx,&US);
	    
	USART_Cmd(USARTx,ENABLE);
}
***/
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
		GPIOA->AFR[1] &= ~((0xFU<<8)|(0xFU<<12));
		GPIOA->AFR[1] |= ((7U<<8)|(7U<<12));
		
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
	}
	
	
}

void APP_USART_NVICInit(USART_TypeDef *USARTx){
	NVIC_InitTypeDef NVIC_InitStruct;
	if(USARTx == USART1){
		NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;

	}
	else if(USARTx == USART2){
		NVIC_InitStruct.NVIC_IRQChannel = USART2_IRQn;
	}
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStruct);
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
}
