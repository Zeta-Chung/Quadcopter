#include "SI2C.h"

//---//
//@brief 初始化软件I2C的SCL和SDA引脚，GY-86使用PB8、PB9
//@param hi2c - SCL与SDA的端口和引脚掩码
//---//
void APP_SI2C_Init(SI2C_TypeDef *hi2c){
    if(hi2c == NULL){
        return;
    }

    GPIO_TypeDef *port[2] = {hi2c->SCL_GPIOx, hi2c->SDA_GPIOx};
    uint16_t pin[2] = {hi2c->SCL_GPIO_Pin, hi2c->SDA_GPIO_Pin};
    uint32_t clock = 0;

    //--使能SCL和SDA所在端口的时钟--//
    for(int i=0;i<2;i++){
        if(port[i] == GPIOA)      clock |= RCC_AHB1ENR_GPIOAEN;
        else if(port[i] == GPIOB) clock |= RCC_AHB1ENR_GPIOBEN;
        else if(port[i] == GPIOC) clock |= RCC_AHB1ENR_GPIOCEN;
        else if(port[i] == GPIOD) clock |= RCC_AHB1ENR_GPIODEN;
        else if(port[i] == GPIOE) clock |= RCC_AHB1ENR_GPIOEEN;
        else if(port[i] == GPIOH) clock |= RCC_AHB1ENR_GPIOHEN;
        else return;
    }
    RCC->AHB1ENR |= clock;
    (void)RCC->AHB1ENR;//等待时钟生效

    //--配置GPIO引脚--//
    for(int i=0;i<2;i++){
        //先释放总线，再切换到开漏输出模式
        port[i]->BSRR = pin[i];
        port[i]->OTYPER |= pin[i];
        for(int j=0;j<16;j++){
            if((pin[i] & (1U<<j)) == 0) continue;
            //设置端口上拉
            port[i]->PUPDR &= ~(3U<<(j*2));
            port[i]->PUPDR |=  (1U<<(j*2));
            //设置速度为50MHz
            port[i]->OSPEEDR &= ~(3U<<(j*2));
            port[i]->OSPEEDR |=  (2U<<(j*2));
            //设置通用输出模式
            port[i]->MODER &= ~(3U<<(j*2));
            port[i]->MODER |=  (1U<<(j*2));
        }
    }
}

//---//
//@brief 设置SCL电平
//@param level - 1释放SCL，0拉低SCL
//---//
void APP_SI2C_SCL_Write(SI2C_TypeDef *hi2c, uint8_t level){
    if(hi2c == NULL) return;
    if(level == 1){
        hi2c->SCL_GPIOx->BSRR = hi2c->SCL_GPIO_Pin;
    }
    else{
        hi2c->SCL_GPIOx->BSRR = (uint32_t)hi2c->SCL_GPIO_Pin << 16;
    }
}

//---//
//@brief 设置SDA电平
//@param level - 1释放SDA，0拉低SDA
//---//
void APP_SI2C_SDA_Write(SI2C_TypeDef *hi2c, uint8_t level){
    if(hi2c == NULL) return;
    if(level == 1){
        hi2c->SDA_GPIOx->BSRR = hi2c->SDA_GPIO_Pin;
    }
    else{
        hi2c->SDA_GPIOx->BSRR = (uint32_t)hi2c->SDA_GPIO_Pin << 16;
    }
}

//---//
//@brief 读取SDA引脚电平
//@retval 0低电平，1高电平，2空指针
//---//
uint8_t APP_SI2C_SDA_Read(SI2C_TypeDef *hi2c){
    if(hi2c == NULL) return 2;
    return (hi2c->SDA_GPIOx->IDR & hi2c->SDA_GPIO_Pin) ? 1U : 0U;
}

//---//
//@brief  发送起始位
//@param  hi2c 软件I2C结构体指针
//@retval 无
//---//
void APP_SI2C_SendStart(SI2C_TypeDef *hi2c){
    APP_SI2C_SDA_Write(hi2c, 1);   // 确保SDA先为高电平
    for(int i=0;i<84*2;i++);
    APP_SI2C_SCL_Write(hi2c, 1);   // 确保SCL先为高电平
    for(int i=0;i<84*2;i++);
    APP_SI2C_SDA_Write(hi2c, 0);   // SDA由高电平拉低，产生起始条件
    for(int i=0;i<84*2;i++);
    APP_SI2C_SCL_Write(hi2c, 0);   // 时钟线拉低，准备发送数据
}

//---//
//@brief  发送停止位
//@param  hi2c 软件I2C结构体指针
//@retval 无
//---//
void APP_SI2C_SendStop(SI2C_TypeDef *hi2c){
    APP_SI2C_SCL_Write(hi2c, 0);   // 先拉低SCL，避免SDA模式切换产生额外起始/停止条件
    APP_SI2C_SDA_Write(hi2c, 0);   // 确保SDA先为低电平
    for(int i=0;i<84*2;i++);
    APP_SI2C_SCL_Write(hi2c, 1);   // SCL拉高
    for(int i=0;i<84*2;i++);
    APP_SI2C_SDA_Write(hi2c, 1);   // SDA由低电平拉高，产生停止条件
    for(int i=0;i<84*5;i++);               // 总线空闲时间
}

//---//
//@brief  发送单个字节
//@param  hi2c 软件I2C结构体指针
//@param  byte 待发送的8位数据
//@retval 返回从机应答：0表示收到ACK，1表示未收到ACK
//---//
uint8_t APP_SI2C_SendByte(SI2C_TypeDef *hi2c, uint8_t byte){
    uint8_t i;
    uint8_t ack;

    for (i = 0; i < 8; i++)
    {
        APP_SI2C_SCL_Write(hi2c, 0);               // 拉低时钟，准备发送数据位
        for(int i=0;i<84;i++);
        if (byte & 0x80)                       // 发送当前最高位
        {
            APP_SI2C_SDA_Write(hi2c, 1);
        }
        else
        {
            APP_SI2C_SDA_Write(hi2c, 0);
        }
        for(int i=0;i<84;i++);                          // 给出短暂的建立时间
        APP_SI2C_SCL_Write(hi2c, 1);               // 拉高时钟，数据有效
        for(int i=0;i<84;i++);
        byte <<= 1;                            // 继续发送下一位
    }

    APP_SI2C_SCL_Write(hi2c, 0);                   // 准备修改SDA
    APP_SI2C_SDA_Write(hi2c, 1);                   // 释放数据线
    for(int i=0;i<84;i++);
    APP_SI2C_SCL_Write(hi2c, 1);
    for(int i=0;i<84;i++);
    ack = APP_SI2C_SDA_Read(hi2c);                 // 在第9个时钟的高电平期间采样ACK
    APP_SI2C_SCL_Write(hi2c, 0);                   // 结束ACK时钟，让从机准备下一字节的首位
    return ack;
}

//---//
//@brief  读取单个字节
//@param  hi2c 软件I2C结构体指针
//@param  ACK 应答控制，1发送ACK，0发送NACK
//@retval 返回接收到的8位数据
//---//
uint8_t APP_SI2C_ReceiveByte(SI2C_TypeDef *hi2c, uint8_t ACK){
    uint8_t i;
    uint8_t receive = 0;

    APP_SI2C_SDA_Write(hi2c, 1);                   // 释放SDA，让从机控制
    for (i = 0; i < 8; i++)
    {
        receive <<= 1;                         // 左移，空出最低位
        APP_SI2C_SCL_Write(hi2c, 1);               // 拉高时钟，数据有效
        for(int i=0;i<84;i++);
        if (APP_SI2C_SDA_Read(hi2c))               // 读取SDA电平
        {
            receive |= 0x01;                   // 若为高电平，当前位为1
        }
        APP_SI2C_SCL_Write(hi2c, 0);               // 拉低时钟
        for(int i=0;i<84;i++);
    }

    // 发送ACK或NACK 
    APP_SI2C_SDA_Write(hi2c, ACK ? 0 : 1);         // ACK=1拉低SDA，ACK=0释放SDA
    for(int i=0;i<84;i++);
    APP_SI2C_SCL_Write(hi2c, 1);                   // 拉高时钟，从机读取ACK/NACK
    for(int i=0;i<84;i++);
    APP_SI2C_SCL_Write(hi2c, 0);                   // 拉低时钟完成应答位
    APP_SI2C_SDA_Write(hi2c, 1);                   // 释放SDA
    return receive;
}

//---//
//@brief  向指定从机发送多个字节
//@param  hi2c 软件I2C结构体指针
//@param  Addr 7位从机地址
//@param  pData 待发送数据缓冲区指针
//@param  Size 待发送字节数
//@retval 0表示正常，1表示寻址失败，-1表示参数错误，-2表示数据发送失败
//---//
int8_t APP_SI2C_SendBuffer(SI2C_TypeDef *hi2c, uint8_t Addr,const uint8_t *pData, uint16_t Size){
    uint16_t i;

    if (pData == NULL || Size == 0)
    {
        return -1;                            // 参数错误
    }

    APP_SI2C_SendStart(hi2c);                     // 发送起始位

    if (APP_SI2C_SendByte(hi2c, (Addr << 1) | 0) == 1)  // 发送从机地址+写方向位
    {
        APP_SI2C_SendStop(hi2c);                  // 从机无应答，释放总线
        return 1;                             // 寻址失败
    }

    for (i = 0; i < Size; i++)
    {
        if (APP_SI2C_SendByte(hi2c, pData[i]) == 1)  // 发送数据，检查从机ACK
        {
            APP_SI2C_SendStop(hi2c);
            return -2;                        // 数据发送失败
        }
    }

    APP_SI2C_SendStop(hi2c);                      // 发送停止位
    return 0;                                 // 正常完成
}

//---//
//@brief  从指定从机接收多个字节
//@param  hi2c 软件I2C结构体指针
//@param  Addr 7位从机地址
//@param  pBuffer 接收数据缓冲区指针
//@param  Size 期望接收字节数
//@retval 0表示正常，1表示寻址失败，-1表示参数错误
//---//
int8_t APP_SI2C_ReceiveBuffer(SI2C_TypeDef *hi2c, uint8_t Addr, uint8_t *pBuffer, uint16_t Size){
    uint16_t i;

    if (pBuffer == NULL || Size == 0)
    {
        return -1;                            // 参数错误
    }

    APP_SI2C_SendStart(hi2c);                     // 发送起始位

    if (APP_SI2C_SendByte(hi2c, (Addr << 1) | 1) == 1)  // 发送从机地址+读方向位
    {
        APP_SI2C_SendStop(hi2c);                  // 从机无应答，释放总线
        return 1;                             // 寻址失败
    }

    for (i = 0; i < Size; i++)
    {
        if (i == Size - 1)
        {
            pBuffer[i] = APP_SI2C_ReceiveByte(hi2c, 0); // 最后一个字节发送NACK
        }
        else
        {
            pBuffer[i] = APP_SI2C_ReceiveByte(hi2c, 1); // 其余字节发送ACK
        }
    }

    APP_SI2C_SendStop(hi2c);                      // 发送停止位
    return 0;                                 // 正常完成
}
//---//
//@brief  读取从机寄存器数据
//@param  hi2c 软件I2C结构体指针
//@param  SlaveAddr 从机地址
//@param  RegAddr   寄存器地址
//@param  pBuffer 接收数据缓冲区指针
//@param  Size 期望接收字节数
//@retval 0表示正常，1表示寻址失败，2表示发送寄存器失败，3表示读取数据失败
//---//
uint8_t APP_SI2C_ReadReg(SI2C_TypeDef *hi2c,uint8_t SlaveAddr,uint8_t RegAddr,uint8_t *pbuffer,uint16_t Size){
	//发送起始位
	APP_SI2C_SendStart(hi2c);
	//发送从机地址
	if(APP_SI2C_SendByte(hi2c,(SlaveAddr<<1)) != 0){
		APP_SI2C_SendStop(hi2c);
		return 1;
	}
	//发送需要读取的寄存器地址
	if(APP_SI2C_SendByte(hi2c,RegAddr) != 0){
		APP_SI2C_SendStop(hi2c);
		return 2;
	}
	//拉低SCL以发送REPEATED START
	APP_SI2C_SCL_Write(hi2c,0);
	for(uint8_t i=0;i<200;i++);
	//REPEATED START，读取数据
	if(APP_SI2C_ReceiveBuffer(hi2c,SlaveAddr,pbuffer,Size) != 0){
		APP_SI2C_SendStop(hi2c);
		return 3;
	}
	return 0;
}
