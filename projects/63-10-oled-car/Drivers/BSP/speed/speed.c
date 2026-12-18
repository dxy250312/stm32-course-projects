#include "speed.h"
#include "stdio.h"
#include "string.h"
#include "oled.h"
#include "bluetooth.h"

uint16_t speed_cnt = 0;
char speed_str[24] = {0};
TIM_HandleTypeDef timer_handle = {0};

void speed_gpio_init(void)
{
    GPIO_InitTypeDef gpio_initstruct;
    //打开时钟
    __HAL_RCC_GPIOB_CLK_ENABLE();                           // 使能GPIOA时钟
    
    //调用GPIO初始化函数
    gpio_initstruct.Pin = GPIO_PIN_12;                       // 按键对应的引脚
    gpio_initstruct.Mode = GPIO_MODE_IT_FALLING;            // 下降沿触发
    gpio_initstruct.Pull = GPIO_NOPULL;                     // 上拉
    HAL_GPIO_Init(GPIOB, &gpio_initstruct);
    
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 2, 0);                 // 设置EXTI0中断线的优先级
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);                         // 使能中断
}

void speed_timer_init(uint16_t arr, uint16_t psc)
{
    timer_handle.Instance = TIM2;
    timer_handle.Init.Prescaler = psc;
    timer_handle.Init.Period = arr;
    timer_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    timer_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&timer_handle);
    HAL_TIM_Base_Start_IT(&timer_handle);
}

void speed_init(void)
{
    speed_gpio_init(); 
    speed_timer_init(10000 - 1, 7200 - 1);
}

void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_12);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_12)
    {
        if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET)
        {
            speed_cnt++;
//            printf("speed: %d\r\n", speed_cnt);
        }
    }
}

//msp函数
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2)
    {
        __HAL_RCC_TIM2_CLK_ENABLE();
        HAL_NVIC_SetPriority(TIM2_IRQn, 2, 2);
        HAL_NVIC_EnableIRQ(TIM2_IRQn);
    }
}

//中断服务函数
void TIM2_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&timer_handle);
}

//更新中断回调函数
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2)
    {
        printf("speed: %d\r\n", speed_cnt);
        memset(speed_str, 0, sizeof(speed_str));
        sprintf(speed_str, "speed:%2d cm/s", speed_cnt);
        oled_show_string(10, 2, speed_str, 16);
        bt_send(speed_str);
        bt_send("\r\n");
        speed_cnt = 0;
    }
}
