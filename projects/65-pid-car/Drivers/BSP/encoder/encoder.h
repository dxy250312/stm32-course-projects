#ifndef __ENCODER_H__
#define __ENCODER_H__

#include "sys.h"

void encoder_init(void);
int16_t encoder_left_get(void);
int16_t encoder_right_get(void);

#endif
