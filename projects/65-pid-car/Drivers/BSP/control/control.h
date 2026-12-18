#ifndef __CONTROL_H__
#define __CONTROL_H__

#include "sys.h"

void control_init(void);
int balance_UP(float Angle,float Mechanical_balance,float Gyro);
int velocity(int Encoder_Left,int Encoder_Right,int Target_Speed);
int Turn_UP(int gyro_Z, int RC);
void pwm_limit(void);
void run_control(void);

#endif
