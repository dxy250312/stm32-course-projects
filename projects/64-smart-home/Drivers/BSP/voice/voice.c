#include "voice.h"

void voice_init(void)
{
    GPIO_InitTypeDef gpio_initstruct;
    //打开时钟
    __HAL_RCC_GPIOB_CLK_ENABLE();                           // 使能GPIOB时钟
    
    //调用GPIO初始化函数
    gpio_initstruct.Pin = GPIO_PIN_5 | GPIO_PIN_4;          // 两个LED对应的引脚
    gpio_initstruct.Mode = GPIO_MODE_INPUT;             // 推挽输出
    gpio_initstruct.Speed = GPIO_SPEED_FREQ_HIGH;           // 高速
    HAL_GPIO_Init(GPIOB, &gpio_initstruct);
}

uint8_t voice_value_get(void)
{
    return ((HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4) << 1) | HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5));
}
