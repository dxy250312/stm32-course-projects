#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "motor.h"
#include "bluetooth.h"
#include "speed.h"
#include "oled.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    motor_init();
    bt_init(9600);
    speed_init();
    oled_init();
    printf("hello world!\r\n");

    motor_go_forward();
    while(1)
    { 
    }
}
