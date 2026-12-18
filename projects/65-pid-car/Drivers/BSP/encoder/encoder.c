#include "encoder.h"

TIM_HandleTypeDef encoder_left_handle = {0};
TIM_HandleTypeDef encoder_right_handle = {0};

void encoder_left_init(void)
{
    TIM_Encoder_InitTypeDef config = {0};
    
    encoder_left_handle.Instance = TIM2;
    encoder_left_handle.Init.Period = 65536 - 1;
    encoder_left_handle.Init.Prescaler = 0;
    encoder_left_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    encoder_left_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    
    config.EncoderMode = TIM_ENCODERMODE_TI12;
    config.IC1Polarity = TIM_ICPOLARITY_RISING;
    config.IC1Selection = TIM_ICSELECTION_DIRECTTI;
    config.IC1Prescaler = TIM_ICPSC_DIV1;
    config.IC1Filter = 0xF;
    config.IC2Polarity = TIM_ICPOLARITY_RISING;
    config.IC2Selection = TIM_ICSELECTION_DIRECTTI;
    config.IC2Prescaler = TIM_ICPSC_DIV1;
    config.IC2Filter = 0xF;
    HAL_TIM_Encoder_Init(&encoder_left_handle, &config);
    HAL_TIM_Encoder_Start(&encoder_left_handle, TIM_CHANNEL_ALL);
}

void encoder_right_init(void)
{
    TIM_Encoder_InitTypeDef config = {0};
    
    encoder_right_handle.Instance = TIM3;
    encoder_right_handle.Init.Period = 65536 - 1;
    encoder_right_handle.Init.Prescaler = 0;
    encoder_right_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    encoder_right_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    
    config.EncoderMode = TIM_ENCODERMODE_TI12;
    config.IC1Polarity = TIM_ICPOLARITY_RISING;
    config.IC1Selection = TIM_ICSELECTION_DIRECTTI;
    config.IC1Prescaler = TIM_ICPSC_DIV1;
    config.IC1Filter = 0xF;
    config.IC2Polarity = TIM_ICPOLARITY_RISING;
    config.IC2Selection = TIM_ICSELECTION_DIRECTTI;
    config.IC2Prescaler = TIM_ICPSC_DIV1;
    config.IC2Filter = 0xF;
    HAL_TIM_Encoder_Init(&encoder_right_handle, &config);
    HAL_TIM_Encoder_Start(&encoder_right_handle, TIM_CHANNEL_ALL);
}

void encoder_init(void)
{
    encoder_left_init();
    encoder_right_init();
}

void HAL_TIM_Encoder_MspInit(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2)
    {
        __HAL_RCC_TIM2_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();                           // 使能GPIOB时钟
    
        GPIO_InitTypeDef gpio_initstruct;
        //调用GPIO初始化函数
        gpio_initstruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;          // 两个LED对应的引脚
        gpio_initstruct.Mode = GPIO_MODE_INPUT;            
        gpio_initstruct.Pull = GPIO_PULLUP;                     // 上拉
        gpio_initstruct.Speed = GPIO_SPEED_FREQ_HIGH;           // 高速
        HAL_GPIO_Init(GPIOA, &gpio_initstruct);
    }
    else if(htim->Instance == TIM3)
    {
        __HAL_RCC_TIM3_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();                           // 使能GPIOB时钟
    
        GPIO_InitTypeDef gpio_initstruct;
        //调用GPIO初始化函数
        gpio_initstruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;          // 两个LED对应的引脚
        gpio_initstruct.Mode = GPIO_MODE_INPUT;            
        gpio_initstruct.Pull = GPIO_PULLUP;                     // 上拉
        gpio_initstruct.Speed = GPIO_SPEED_FREQ_HIGH;           // 高速
        HAL_GPIO_Init(GPIOA, &gpio_initstruct);
    }
}

int16_t encoder_left_get(void)
{
    int16_t temp = __HAL_TIM_GET_COUNTER(&encoder_left_handle);
    __HAL_TIM_SET_COUNTER(&encoder_left_handle, 0);
    return temp;
}

int16_t encoder_right_get(void)
{
    int16_t temp = __HAL_TIM_GET_COUNTER(&encoder_right_handle);
    __HAL_TIM_SET_COUNTER(&encoder_right_handle, 0);
    return temp;
}
