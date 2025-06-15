#ifndef __TEMT6000_H__
#define __TEMT6000_H__

#include "main.h"
#include "adc.h"

#define TEMT6000_ADC_BIT 12

void TEMT6000_init(void);
void TEMT6000_deinit(void);
uint8_t TEMT6000_read_raw(uint16_t *raw);
uint8_t TEMT6000_read_fliter(float *fliter);
uint8_t TEMT6000_read_test(uint8_t time);

#endif
