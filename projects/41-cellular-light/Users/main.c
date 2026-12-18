#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "e840.h"
#include "string.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    e840_init(115200);
    printf("hello world!\r\n");

    char recv_data[E840_RX_BUF_SIZE];
    while(1)
    { 
        e840_receive_data(recv_data);
        if(strstr(recv_data, "ON") != NULL)
            led1_on();
        else if(strstr(recv_data, "OFF") != NULL)
            led1_off();
        
        delay_ms(10);
//        esp8266_test();
//        delay_ms(500);
    }
}
