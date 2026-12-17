/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/stm32f4xx_it.c 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_it.h"
#include "main.h"
#include "usart.h"
/** @addtogroup Template_Project
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
volatile uint32_t g_ms_ticks = 0; //SysTick 毫秒计数
volatile uint8_t usart6_idle = 0; //usart6空闲状态
volatile uint16_t usart6_ndtr = 0;//记录中断时NDTR的值
volatile uint8_t usart_rx_ring[USART_RINGSIZE];//存储输入数据的环形缓冲区
volatile uint8_t usart_rx_write = 0;//写数据的索引
volatile uint8_t usart_rx_read = 0;//读数据的索引
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
  g_ms_ticks++;
  TimingDelay_Decrement();
}

/******************************************************************************/
/*                 STM32F4xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f4xx.s).                                               */
/******************************************************************************/

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

/**
  @brief USART6的中断处理函数
  */
void USART6_IRQHandler(void){
	if(USART6->SR & USART_SR_IDLE){
		(void)USART6->DR;
		usart6_ndtr = DMA2_Stream1->NDTR;
		usart6_idle = 1;
	}
	if(USART6->SR&(USART_SR_ORE|USART_SR_FE|USART_SR_NE)){
		(void)USART6->SR;
		(void)USART6->DR;
	}
}

/**
  @brief USART1的中断处理函数
  */
void USART1_IRQHandler(void){
	if(USART1->SR & USART_SR_RXNE){
		uint8_t tmp = USART1->DR;
		uint8_t next = (usart_rx_write+1)%USART_RINGSIZE;
		if(next==usart_rx_read)  return;//判断缓冲区是否写满
		usart_rx_ring[usart_rx_write] = tmp;
		usart_rx_write = next;
	}
	if(USART1->SR&(USART_SR_ORE|USART_SR_FE|USART_SR_NE)){
		(void)USART1->SR;
		(void)USART1->DR;
	}
}


/**
  * @}
  */ 


