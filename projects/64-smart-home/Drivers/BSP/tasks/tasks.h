#ifndef __TASKS_H__
#define __TASKS_H__

#include "sys.h"

void timer_isr(void);
void task_light_control(void);
void task_gas_alarm(void);
void task_env_upload(void);

#endif
