#include "sys.h"
#include "delay.h"
#include "led.h"
#include "exti.h"
#include "alarm.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    exti_init();                        /* 初始化EXTI */
    alarm_init();                       /* 初始化继电器 */
    
    uint8_t alert_mode = FALSE;         //警戒模式标志

    while(1)
    { 
        //A按键是否按下？
        if(buttonA_flag_get() == TRUE)
        {
            alarm_on();
            delay_ms(2000);
            alarm_off();
            alert_mode = TRUE;
        }
        
        //B按键是否按下？
        if(buttonB_flag_get() == TRUE)
        {
            if(alarm_status_get() == ALARM_STATUS_ON)
                alarm_off();
            else
            {
                alarm_on();
                delay_ms(1000);
                alarm_off();
            }
            alert_mode = FALSE;
        }
        
        //如果处于警戒模式
        if(alert_mode == TRUE)
        {
            if(vibrate_flag_get() == TRUE)
                alarm_on();
        }
        else
            vibrate_flag_set(FALSE);
    }
}
