#include "sys.h"
#include "delay.h"
#include "led.h"
#include "uart1.h"
#include "mpu6050.h"
#include "control.h"
#include "encoder.h"
#include "motor.h"
#include "bluetooth.h"

int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
    led_init();                         /* 初始化LED灯 */
    uart1_init(115200);
    bt_init(9600);
    printf("hello world!\r\n");
    
    encoder_init();
    motor_init();
    MPU6050_Init();
    delay_ms(1000);
    control_init();

//    float pitch,roll,yaw=0;   //欧拉角
    while(1)
    { 
//        MPU_DMP_Get_Data(&pitch, &roll, &yaw);//得到俯仰角pitch
//        printf("pitch: %f roll:%f yaw:%f\r\n", pitch, roll, yaw);
//        delay_ms(200);
    }
}
