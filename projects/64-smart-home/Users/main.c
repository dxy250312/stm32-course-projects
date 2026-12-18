#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "beep.h"
#include "keyboard.h"
#include "lock.h"
#include "oled.h"
#include "w25q128.h"
#include "password.h"
#include "timer.h"
#include "tasks.h"
#include "adc.h"
#include "fan.h"
#include "bluetooth.h"
#include "voice.h"
#include "esp8266.h"
#include "onenet.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    uart1_init(115200);
    beep_init();
    keyboard_init();
    lock_init();
    oled_init();
    led_init();
    password_init();
    
    esp8266_init(115200);
    printf("MQTT init...\r\n");
    mqtt_init();
    
    printf("MQTT连接...\r\n");
    mqtt_connect(MQTT_ClientID, MQTT_UserName, MQTT_PassWord);
    
    timer_init(5000 - 1, 7200 - 1);
    adc_dma_init();
    fan_init();
    bt_init(9600);
    voice_init();
    printf("hello world!\r\n");
    password_check();

    uint8_t key_last = 0;
    while(1)
    { 
        oled_show_input();
        key_last = password_get_input();
        if(key_last == POUND_KEY)
        {
            if(password_compare() == TRUE)
                password_input_right_action();
            else
                password_input_wrong_action();
        }
        else if(key_last == STAR_KEY)
        {
            oled_show_old();
            password_get_input();
            if(password_compare() == TRUE)
                password_old_right_action();
            else
                password_old_wrong_action();
        }
    }
}
