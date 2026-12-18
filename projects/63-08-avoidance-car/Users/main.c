#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "motor.h"
#include "sg90.h"
#include "hcsr04.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    motor_init();
    sg90_init();
    hcsr04_init();
    printf("hello world!\r\n");

    double dis_left = 0, dis_middle = 0, dis_right = 0;
    sg90_turn_middle();
    while(1)
    { 
        dis_middle = hcsr04_get_length();
        if(dis_middle > 35)
            motor_go_forward();
        else if(dis_middle < 15)
            motor_go_backward();
        else
        {
            motor_stop();
            
            //向左看并测量左侧距离
            sg90_turn_left();
            delay_ms(500);
            dis_left = hcsr04_get_length();
            
            //居中
            sg90_turn_middle();
            delay_ms(500);
            
            //向右看并测量右侧距离
            sg90_turn_right();
            delay_ms(500);
            dis_right = hcsr04_get_length();
            
            //根据距离判断左转还是右转
            if(dis_left < dis_right)
                motor_go_right();
            else
                motor_go_left();
            
            delay_ms(200);
            motor_stop();
            sg90_turn_middle();
        }
        delay_ms(100);
    }
}
