#ifndef __TIMEDATA__
#define __TIMEDATA__


#include "driver_ds3231_basic.h"
#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>

extern ds3231_time_t TData_time;

// 函数声明
bool isLeapYear(uint16_t year);
bool isRightDate(uint8_t day, uint8_t month, uint16_t year);
uint8_t get_maxDay(uint8_t month, uint16_t year);
uint8_t calculateWeekday(uint8_t day, uint8_t month, uint16_t year);

void TimeData_init(void);
void TimeData_task(void *p);

#endif
