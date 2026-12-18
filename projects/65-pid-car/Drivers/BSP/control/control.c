#include "control.h"
#include "mpu6050.h"
#include "motor.h"
#include "encoder.h"
#include "bluetooth.h"

float pitch,roll,yaw;
short gyrox, gyroy, gyroz;
int motor1, motor2;
int encoder_left, encoder_right;

int balance_pwm, velocity_pwm, turn_pwm;

float Mechanical_angle = -5.2;
float target_speed = 0;
float turn_speed = 0;

float balance_KP = 320;
float balance_KD = 1.1;

float velocity_KP = 90;     // 60, 70, 90, 100
float velocity_KI = 0.45;

float Turn_KP = -30;
float Turn_Kd = -0.3;

void control_init(void)
{
    GPIO_InitTypeDef gpio_initstruct;
    //打开时钟
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    //调用GPIO初始化函数
    gpio_initstruct.Pin = GPIO_PIN_5;
    gpio_initstruct.Mode = GPIO_MODE_IT_RISING;   
    gpio_initstruct.Pull = GPIO_PULLUP;           
    HAL_GPIO_Init(GPIOB, &gpio_initstruct);
    
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 2, 2);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}

void EXTI9_5_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_5);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin == GPIO_PIN_5)
    {
        MPU_DMP_Get_Data(&pitch, &roll, &yaw);
        MPU_Get_Gyroscope(&gyrox, &gyroy, &gyroz);
        
        encoder_left = encoder_left_get();
        encoder_right = -encoder_right_get();
        
        run_control();
        
        balance_pwm = balance_UP(pitch, Mechanical_angle, gyroy);
        velocity_pwm = velocity(encoder_left, encoder_right,target_speed);
        turn_pwm = Turn_UP(gyroz, turn_speed);
        
        motor1 = balance_pwm + velocity_pwm + turn_pwm;
        motor2 = balance_pwm + velocity_pwm - turn_pwm;
        
        pwm_limit();
        
        motor_pwm_set(motor1, motor2);
        
//        static uint8_t i = 0;
//        if(i == 50)
//        {
//            printf("pitch: %f roll:%f yaw:%f\r\n", pitch, roll, yaw);
//            i = 0;
//        }
//        i++;
    }
}

void pwm_limit(void)
{
    if(motor1 < -7000)  motor1 = -7000;
    if(motor1 > 7000)   motor1 = 7000;
    if(motor2 < -7000)  motor2 = -7000;
    if(motor2 > 7000)   motor2 = 7000;
}

void run_control(void)
{
    switch(bt_value_get())
    {
        case 0:             //刹车
            target_speed = 0;
            turn_speed = 0;
            break;
        
        case 1:             //前进
            target_speed += 1;
            break;
        
        case 2:             //后退
            target_speed -= 1;
            break;
        
        case 3:             //左转
            turn_speed -= 30;
            break;
        
        case 4:             //右转
            turn_speed += 30;
            break;
        
        default:
            break;
    }
}

/**************************************************************************
函数功能：直立PD控制
入口参数：角度、机械平衡角度（机械中值）、角速度
返回  值：直立控制PWM
**************************************************************************/
int balance_UP(float Angle,float Mechanical_balance,float Gyro)
{  
    float Bias;
    int balance;
    Bias = Angle - Mechanical_balance;              //===求出平衡的角度中值和机械相关
    balance=balance_KP*Bias+balance_KD*Gyro;        //===计算平衡控制的电机PWM  PD控制   kp是P系数 kd是D系数 
    return balance;
}

/**************************************************************************
函数功能：速度PI控制
入口参数：电机编码器的值
返回  值：速度控制PWM
**************************************************************************/
int velocity(int Encoder_Left,int Encoder_Right,int Target_Speed)
{  
    static float Velocity,Encoder_Least,Encoder;
    static float Encoder_Integral;
    //=============速度PI控制器=======================//
    Encoder_Least =(Encoder_Left+Encoder_Right)-Target_Speed;                   //===获取最新速度偏差==测量速度（左右编码器之和）-目标速度 
    Encoder *= 0.8;                                                             //===一阶低通滤波器       
    Encoder += Encoder_Least*0.2;                                               //===一阶低通滤波器    
    Encoder_Integral +=Encoder;                                                 //===积分出位移 积分时间：10ms
    Encoder_Integral=Encoder_Integral - Target_Speed;                           //===接收遥控器数据，控制前进后退
    if(Encoder_Integral>10000)      Encoder_Integral=10000;                     //===积分限幅
    if(Encoder_Integral<-10000)     Encoder_Integral=-10000;                    //===积分限幅
    Velocity=Encoder*velocity_KP+Encoder_Integral*velocity_KI;                  //===速度控制
    if(pitch<-40||pitch>40)         Encoder_Integral=0;                         //===电机关闭后清除积分
    return Velocity;
}

/**************************************************************************
函数功能：转向PD控制
入口参数：电机编码器的值、Z轴角速度
返回  值：转向控制PWM
**************************************************************************/
int Turn_UP(int gyro_Z, int RC)
{
    int PWM_out;
    
    /*转向约束*/
    if(RC==0) Turn_Kd=-0.3;//若无左右转向指令，则开启转向约束
    else Turn_Kd=0;//若左右转向指令接收到，则去掉转向约束
    
    PWM_out=Turn_Kd*gyro_Z + Turn_KP*RC;
    return PWM_out;
}
