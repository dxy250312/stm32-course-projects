#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "motor.h"
#include "pwm.h"
#include "track.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    motor_init();
    pwm_init(200 - 1, 720 - 1);
    track_init();
    printf("hello world!\r\n");

    while(1)
    { 
        if(track_left_flag() == TRUE && track_right_flag() == TRUE)
        {
            pwm_left_motor_set(95);
            pwm_right_motor_set(95);
        }
        else if(track_left_flag() == FALSE && track_right_flag() == TRUE)
        {
            pwm_left_motor_set(0);
            pwm_right_motor_set(95);
        }
        else if(track_left_flag() == TRUE && track_right_flag() == FALSE)
        {
            pwm_left_motor_set(95);
            pwm_right_motor_set(0);
        }
        else if(track_left_flag() == FALSE && track_right_flag() == FALSE)
        {
            pwm_left_motor_set(0);
            pwm_right_motor_set(0);
        }
    }
}
