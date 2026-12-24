/**
  ******************************************************************************
  * @file    User/main.c
  * @brief   STM32F401 工程模板主程序
  * @note    复制本模板做新项目时的注意事项：
  *          1. 时钟不需要在 main() 里配置：启动文件 startup_stm32f401xx.s 复位后
  *             先调用 SystemInit()，优先使用 ST-LINK 8MHz MCO，HSE 超时改用内部 16MHz HSI。
  *             两种时钟源均通过 PLL 配置为 84MHz。
  *          2. 本文件只保留一个可直接使用的毫秒延时 Delay()；外设驱动请放到
  *             System / Hardware 分组中，不要写在 main.c 里，方便整包复用。
  *          3. 当前按 NUCLEO-F401RE MB1136 C-04 的原厂时钟接法配置：8MHz HSE 旁路。
  *             更换板卡或时钟源时，需同步检查 HSE_VALUE、PLL_M 与 HSEBYP，
  *             否则 Delay() 和定时器 PWM 脉宽都会失准。
  *          4. 需要检查库函数参数时，在 User/stm32f4xx_conf.h 里打开
  *             USE_FULL_ASSERT，文件末尾的 assert_failed() 会自动参与编译。
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "motor.h"
#include "receiver.h"
#include "Bluetooth.h"
#include "GY-86.h"
/* Private typedef -----------------------------------------------------------*/
//--电机的三种状态--//
typedef enum{
	MOTOR_WAIT_SIGNAL, //等待接收机信号/初始化状态
	MOTOR_RUNNING,     //正常运行状态
	MOTOR_FAILSAFE     //错误处理状态
}motor_state;
/* Private define ------------------------------------------------------------*/
#define THROTTLE_ARM_MAX_PULSE  1050U   //允许解锁的油门阈值
#define ARM_HOLD_TIME_MS        500U    //低油门连续保持满500ms才解锁
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* 毫秒倒计时：由 SysTick 中断每 1ms 减 1，主循环轮询其值。
   必须 volatile（防止编译优化掉轮询）；上电初值由启动代码清零，不必显式赋值 */
static volatile uint32_t uwTimingDelay;
//各硬件初始化状态变量, 0正常, 1错误
volatile uint8_t status = 0;
//系统运行状态变量
static motor_state mo_state = MOTOR_WAIT_SIGNAL;
//电机目标输出脉宽（us）
volatile uint16_t target_pulse = THROTTLE_MIN_PULSE;
//低油门连续计时起点
static uint32_t low_start_ms = 0U;
//是否已开始低油门计时,0未开始，1计时中
static uint8_t low_seen = 0U;
/* Private function prototypes -----------------------------------------------*/
/* 对外接口 Delay() / TimingDelay_Decrement() 已声明在 main.h 中 */
/* Private functions ---------------------------------------------------------*/
/**
  * @brief  判断解锁条件是否稳定成立（硬件正常,接收机有效,油门<=1050us持续500ms）
  * @param  valid - 接收机信号有效标志（0无效，1有效）
  * @retval 1 - 满足解锁条件；0 - 不满足解锁条件
  */
static uint8_t IsThrottleLowStable(uint8_t valid)
{	
	//判断是否满足解锁条件
    if (status != 0||valid == 0|| APP_Receiver_GetThrottle()>THROTTLE_ARM_MAX_PULSE)
    {
        //任一条件断开就清零计时状态
        low_seen = 0;
        return 0;
    }
    if (low_seen == 0)
    {
		//首次检测到低油门，开始计时
        low_start_ms = g_ms_ticks;
        low_seen = 1;
        return 0;
    }
    //计算是否达到了低油门时间
    if ((uint32_t)(g_ms_ticks - low_start_ms) >= ARM_HOLD_TIME_MS)
    {
        return 1;
    }
    return 0U;
}
/**
  * @brief  根据接收机状态和油门更新电机状态，异常时输出最低脉宽 1000us
  */
static void UpdateSystemState(void)
{
    uint8_t valid = APP_Receiver_IsValid();
    target_pulse = THROTTLE_MIN_PULSE;
	
    switch (mo_state)
    {	
		//上电初始态与失控保护态共用同一个解锁逻辑
        case MOTOR_WAIT_SIGNAL:
        case MOTOR_FAILSAFE:
            if (IsThrottleLowStable(valid) != 0)
            {
                mo_state = MOTOR_RUNNING;
                low_seen = 0U; //复位计时标志
            }
            break;
        case MOTOR_RUNNING:
            if (status == 0 && valid != 0)
            {
                //正常时输出当前油门
                target_pulse = APP_Receiver_GetThrottle();
            }
            else
            {
                //失控时切入失控保护态
                mo_state = MOTOR_FAILSAFE;
                low_seen = 0U;
            }
            break;
        default://防止出错出现其它状态值
            mo_state = MOTOR_FAILSAFE;
            low_seen = 0U;
            break;
    }
}
/**
  * @brief  程序入口
  * @param  None
  * @retval None
  */
int main(void)
{
    SystemCoreClockUpdate();
    /* 配置 SysTick 每 1ms 产生一次中断（返回 0 表示成功），为 Delay() 提供时基 */
    SysTick_Config(SystemCoreClock / 1000U);
	
	APP_GY86_Init();
    APP_Motor_Init(); 
    APP_Receiver_Init();
	APP_BlueTooth_Init();
    while (1)
    {	
		APP_GY86_Process();
		APP_BlueTooth_Process();
		APP_Receiver_Process();
		UpdateSystemState();
		APP_Motor_SetAllPulse(target_pulse, target_pulse, target_pulse, target_pulse);
    }
}

/**
  * @brief  阻塞式毫秒延时（依赖 SysTick 中断，调用前必须已配置 SysTick）
  * @param  nTime: 延时时间，单位为 ms
  * @retval None
  */
void Delay(uint32_t nTime)
{
    uwTimingDelay = nTime;

    while (uwTimingDelay != 0U)
    {
    }
}

/**
  * @brief  延时倒计时，由 stm32f4xx_it.c 中的 SysTick_Handler() 调用
  * @param  None
  * @retval None
  */
void TimingDelay_Decrement(void)
{
    if (uwTimingDelay != 0U)
    {
        uwTimingDelay--;
    }
}


#ifdef USE_FULL_ASSERT
/**
  * @brief  断言失败时进入此函数，报告出错的源文件和行号
  * @param  file: 源文件名指针
  * @param  line: assert_param 出错的行号
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* 可在此打印信息，例如：printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

    while (1)
    {
    }
}
#endif

/************************ (C) STM32F401 project template - END OF FILE ************************/
