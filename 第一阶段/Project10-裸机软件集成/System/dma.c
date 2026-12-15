#include "dma.h"

//---//
//@brief USART6接收DMA的初始化函数
//@param data - 接收缓冲区的地址
//@param size - 接收的字节数量
//@retval 0 - 初始化成功
//@retval 1 - 初始化失败
//---//
uint8_t APP_DMA_USART6RX_Init(uint8_t *data, uint16_t size){
	//--检验参数--//
	if(data == NULL||size == 0){
		return 1;
	}
	//--初始化DMA--//
	RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;//使能时钟
	DMA2_Stream1->CR &= ~(DMA_SxCR_EN);//关闭Stream1
	while(DMA2_Stream1->CR & DMA_SxCR_EN);//等待Stream1关闭
	DMA2_Stream1->CR &= ~(DMA_SxCR_CHSEL);
	DMA2_Stream1->CR |= (DMA_SxCR_CHSEL_0|DMA_SxCR_CHSEL_2);//选择通道5
	DMA2_Stream1->CR &= ~(DMA_SxCR_DIR);//选择传输方向为外设到内存
	DMA2_Stream1->CR &= ~(DMA_SxCR_PINC);//外设地址不变
	DMA2_Stream1->CR |= DMA_SxCR_MINC;  //内存地址递增
	DMA2_Stream1->CR &= ~(DMA_SxCR_PSIZE|DMA_SxCR_MSIZE);//设置每次外设读取1字节，内存写入1字节
	DMA2_Stream1->PAR = (uint32_t)(&USART6->DR);//设置外设读取地址为USART6的DR
	DMA2_Stream1->M0AR = (uint32_t)data;        //设置内存写入地址为data
	DMA2_Stream1->NDTR = size;                  //设置转运次数为size
    DMA2_Stream1->CR |= DMA_SxCR_CIRC;       //启用循环模式
	DMA2_Stream1->CR &= ~(DMA_SxCR_DBM);        //使用单缓冲区(M0AR指向的数组)
	DMA2_Stream1->CR &= ~(DMA_SxCR_PFCTRL);     //设置由DMA管理传输数量
	DMA2_Stream1->FCR &= ~(DMA_SxFCR_DMDIS);    //关闭FIFO，启用直接模式
	//清零stream1的标志位
	DMA2->LIFCR = DMA_LIFCR_CTCIF1|DMA_LIFCR_CHTIF1|
	              DMA_LIFCR_CTEIF1|DMA_LIFCR_CDMEIF1|
	              DMA_LIFCR_CFEIF1;
	//--使能stream1--//
	DMA2_Stream1->CR |= DMA_SxCR_EN;
	
	return 0;
}

