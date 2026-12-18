#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "sys.h"

void motor_init(void);
void motor_pwm_set(int16_t motor1, int16_t motor2);

#endif
