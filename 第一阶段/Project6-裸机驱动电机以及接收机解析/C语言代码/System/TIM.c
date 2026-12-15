#include "TIM.h"
/***/
//@brief 初始化TIM3_CH1到CH4的50Hz PWM输出
/***/
void APP_TIM3_PWMOutput_Init(void){
	//初始化GPIOA、GPIOB和TIM3时钟
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	//--配置TIM3_CH1-4的GPIO引脚(PA6/PA7/PB0/PB1)--//
	//设置为复用模式
	for(int i=0;i<2;i++){
		GPIOB->MODER &= ~(3U << (i*2));
		GPIOB->MODER |= (2U << (i*2));
		GPIOA->MODER &= ~(3U << ((i+6)*2));
		GPIOA->MODER |= (2U << ((i+6)*2));
	}
	//设置为推挽输出
	for(int i=0;i<2;i++){
		GPIOB->OTYPER &= ~(1U << i);
		GPIOA->OTYPER &= ~(1U << (i+6));
	}
	//设置速度为50MHz
	for(int i=0;i<2;i++){
		GPIOB->OSPEEDR &= ~(3U << (i * 2));
		GPIOB->OSPEEDR |=  (2U << (i * 2));
		GPIOA->OSPEEDR &= ~(3U << ((i+6) * 2));
		GPIOA->OSPEEDR |=  (2U << ((i+6) * 2));
	}
	//设置端口上拉
	for(int i=0;i<2;i++){
		GPIOB->PUPDR &= ~(3U << (i * 2));
		GPIOB->PUPDR |= (1U << (i * 2));
		GPIOA->PUPDR &= ~(3U << ((i+6) * 2));
		GPIOA->PUPDR |= (1U << ((i+6) * 2));
	}
	//设置AF2复用映射
	for(int i=0;i<2;i++){
		GPIOB->AFR[0] &= ~(0xFU << (i*4));
		GPIOB->AFR[0] |= (2U << (i*4));
		GPIOA->AFR[0] &= ~(0xFU << ((i+6)*4));
		GPIOA->AFR[0] |= (2U << ((i+6)*4));
	}
	
	//--配置TIM3时基--//
	//设置频率为50Hz
	TIM3->PSC = 84-1;
	TIM3->ARR = 20000-1;
	//使计数从0开始
	TIM3->CNT = 0;
	//设置PWM初始脉宽为1000μs
	TIM3->CCR1 = 1000;
	TIM3->CCR2 = 1000;
	TIM3->CCR3 = 1000;
	TIM3->CCR4 = 1000;
	
	//--配置PWM模式--//
	//配置预装载和PWM1模式
	TIM3->CCMR1 &= ~(TIM_CCMR1_CC1S | TIM_CCMR1_OC1M | TIM_CCMR1_CC2S | TIM_CCMR1_OC2M);
	TIM3->CCMR2 &= ~(TIM_CCMR2_CC3S | TIM_CCMR2_OC3M | TIM_CCMR2_CC4S | TIM_CCMR2_OC4M);
	TIM3->CCMR1 |= TIM_CCMR1_OC1M_1|TIM_CCMR1_OC1M_2|TIM_CCMR1_OC1PE
	               |TIM_CCMR1_OC2M_1|TIM_CCMR1_OC2M_2|TIM_CCMR1_OC2PE;
	TIM3->CCMR2 |= TIM_CCMR2_OC3M_1|TIM_CCMR2_OC3M_2|TIM_CCMR2_OC3PE
	               |TIM_CCMR2_OC4M_1|TIM_CCMR2_OC4M_2|TIM_CCMR2_OC4PE;
	
	//设置输出高电平有效, 清零CCxNP
	TIM3->CCER &= ~(TIM_CCER_CC1P | TIM_CCER_CC1NP |
	                TIM_CCER_CC2P | TIM_CCER_CC2NP |
					TIM_CCER_CC3P | TIM_CCER_CC3NP |
					TIM_CCER_CC4P | TIM_CCER_CC4NP); 
    //重新初始化计数器
	TIM3->EGR = TIM_EGR_UG;
    //使能输出通道	
	TIM3->CCER |= TIM_CCER_CC1E|TIM_CCER_CC2E|TIM_CCER_CC3E|TIM_CCER_CC4E;
	
	//--使能TIM3--//
	TIM3->CR1 |= TIM_CR1_CEN;
}

/***/
//@brief 初始化TIM1的PWM输入（用于接收遥控器信号）
/***/
void APP_TIM1_PWMInput_Init(void){
	//使能GPIOA和TIM1时钟
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
	
	//---初始化GPIO引脚---//
	//设置PA8复用模式
	GPIOA->MODER &= ~(3U << (8*2));
	GPIOA->MODER |= (2U << (8*2));
	//设置推挽输出
	GPIOA->OTYPER &= ~(1U << 8);
	//设置速度为50MHz
	GPIOA->OSPEEDR &= ~(3U << (8*2));
	GPIOA->OSPEEDR |=  (2U << (8*2));
	//设置上拉输入
	GPIOA->PUPDR &= ~(3U << (8*2));
	GPIOA->PUPDR |= (1U << (8*2));
	//设置AF1复用映射
	GPIOA->AFR[1] &= ~(0xFU << (0*4));
	GPIOA->AFR[1] |= (1U << (0*4));
	
	//---初始化时基单元---//
	TIM1->PSC = 84-1;//设置分频系数为84
	TIM1->ARR = 0xFFFF;//ARR设为最大值，防止测量时间溢出归零
	TIM1->CNT = 0;
	
	//---配置通道1（捕获上升沿）---//
	//设置输入，映射到通道1
	TIM1->CCMR1 &= ~(TIM_CCMR1_CC1S);
	TIM1->CCMR1 |= TIM_CCMR1_CC1S_0;
	//设置滤波
	TIM1->CCMR1 &= ~(TIM_CCMR1_IC1F);
	TIM1->CCMR1 |= (TIM_CCMR1_IC1F);
	//设置预分频系数为1
	TIM1->CCMR1 &= ~(TIM_CCMR1_IC1PSC);
	//设置上升沿触发
	TIM1->CCER &= ~(TIM_CCER_CC1P | TIM_CCER_CC1NP);
	//---配置通道2（捕获下降沿）---//
	//设置输入，映射到通道1
	TIM1->CCMR1 &= ~(TIM_CCMR1_CC2S);
	TIM1->CCMR1 |= TIM_CCMR1_CC2S_1;
	//设置滤波
	TIM1->CCMR1 &= ~(TIM_CCMR1_IC2F);
	TIM1->CCMR1 |= TIM_CCMR1_IC2F;
	//设置预分频系数为1
	TIM1->CCMR1 &= ~(TIM_CCMR1_IC2PSC);
	//设置下降沿触发
	TIM1->CCER &= ~(TIM_CCER_CC2NP);
	TIM1->CCER |= TIM_CCER_CC2P;
	
	//---使能捕获通道---//
	TIM1->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;
	
	//---配置从模式控制器（捕获信号）---//
	//设置从模式为复位模式
	TIM1->SMCR &= ~(TIM_SMCR_SMS);
	TIM1->SMCR |= TIM_SMCR_SMS_2;
	//设置TRGI为TI1FP1
	TIM1->SMCR &= ~(TIM_SMCR_TS);
	TIM1->SMCR |= (TIM_SMCR_TS_0 | TIM_SMCR_TS_2);
	
	//---配置定时器中断---//
	//只使能通道1捕获中断；通道2捕获值由中断读取CCR2
	TIM1->EGR = TIM_EGR_UG; //立即装载预分频值
	TIM1->SR = 0U;
	TIM1->DIER |= TIM_DIER_CC1IE;
	//NVIC配置
	NVIC_EnableIRQ(TIM1_CC_IRQn);
	
	//---启动定时器--//
	//使能定时器计数
	TIM1->CR1 |= TIM_CR1_CEN;
}

