#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "beep.h"
#include "exti.h"
#include "hcsr04.h"
#include "key.h"
#include "sg90.h"

#define OPEN 1
#define CLOSE 0

uint8_t dustbin_status = CLOSE;

void open_dustbin(void)
{
    if(dustbin_status == CLOSE)
    {
        sg90_angle_set(30);
        beep_on();
        led1_on();
        delay_ms(100);
        beep_off();
        led1_off();
        dustbin_status = OPEN;
    }
}

void close_dustbin(void)
{
    sg90_angle_set(0);
    beep_off();
    led1_off();
    dustbin_status = CLOSE;
}

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    beep_init();
    exti_init();
    hcsr04_init();
    key_init();
    sg90_init();
    printf("hello world!\r\n");

    uint8_t key_num = 0;
    while(1)
    { 
        key_num = key_scan();
        if(key_num == 1 || vibrate_flag_get() == TRUE || hcsr04_get_length() < 10)
        {
            open_dustbin();
            delay_ms(2000);
            vibrate_flag_set(FALSE);
        }
        else
            close_dustbin();
        delay_ms(10);
        
//        sg90_angle_set(0);
//        delay_ms(1000);
//        sg90_angle_set(20);
//        delay_ms(1000);
//        sg90_angle_set(40);
//        delay_ms(1000);
//        sg90_angle_set(90);
//        delay_ms(1000);
//        sg90_angle_set(180);
//        delay_ms(1000);

//        key_num = key_scan();           /* 扫描按键获取按下按键的值 */
//        if(key_num == 1)                /* 检测到按键1按下 */
//            led1_toggle();              /* 翻转LED1 */
//        
//        if(key_num == 2)                /* 检测到按键2按下 */
//            led2_toggle();              /* 翻转LED2 */

//        printf("dis: %.2f\r\n", hcsr04_get_length());
//        delay_ms(1000);
        
//        if(vibrate_flag_get() == TRUE)
//        {
//            //那么就点亮LED1两秒，然后熄灭
//            led1_on();
//            delay_ms(2000);
//            led1_off();
//            vibrate_flag_set(FALSE);
//        }
        
//        beep_on();
//        delay_ms(500);
//        beep_off();
//        delay_ms(500);
        
//        led1_on();
//        led2_off();
//        delay_ms(500);
//        led1_off();
//        led2_on();
//        delay_ms(500);
    }
}
