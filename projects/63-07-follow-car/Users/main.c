#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "motor.h"
#include "follow.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    motor_init();
    follow_init();
    printf("hello world!\r\n");

    while(1)
    { 
        if(follow_left_flag() == TRUE && follow_right_flag() == TRUE)
            motor_go_forward();
        else if(follow_left_flag() == TRUE && follow_right_flag() == FALSE)
            motor_go_left();
        else if(follow_left_flag() == FALSE && follow_right_flag() == TRUE)
            motor_go_right();
        else if(follow_left_flag() == FALSE && follow_right_flag() == FALSE)
            motor_stop();
    }
}
