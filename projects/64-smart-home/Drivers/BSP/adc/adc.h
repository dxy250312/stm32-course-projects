#ifndef __ADC_H__
#define __ADC_H__

#include "sys.h"

void adc_dma_init(void);
void adc_result_get(uint16_t *result);

#endif
