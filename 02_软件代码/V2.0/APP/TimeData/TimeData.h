#ifndef __TIMEDATA__
#define __TIMEDATA__

#include "driver_ds3231_basic.h"
#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>


typedef enum
{
    BTN2_MODE_TIME,
    BTN2_MODE_CLOCK,
} BTN2_mode_t;

typedef enum
{
    TIME_FOCUS_NONE = 0,
    TIME_FOCUS_YEAR,
    TIME_FOCUS_MONTH,
    TIME_FOCUS_DAY,
    TIME_FOCUS_HOUR,
    TIME_FOCUS_MINUTE,
    TIME_FOCUS_SECOND,
    TIME_FOCUS_MAX
} TIME_focus_t;

#define CLOCK_MAX 3

extern BTN2_mode_t btn2_mode;
extern TIME_focus_t time_focus;
extern uint16_t time_focus_temp;

extern uint16_t COUNT_NUM;

// 秒表控制
extern time_t clock_timestamp[3];
extern uint32_t clock_timesave[3];
extern uint8_t clock_en[3];
extern uint8_t clock_focus; // 1 - CLOCK_MAX

extern ds3231_time_t TData_time;

// 函数声明
bool isLeapYear(uint16_t year);
bool isRightDate(uint8_t day, uint8_t month, uint16_t year);
uint8_t get_maxDay(uint8_t month, uint16_t year);
uint8_t calculateWeekday(uint8_t day, uint8_t month, uint16_t year);

void TimeData_init(void);
void TimeData_task(void *p);



void TimeData_MODE_OK_SINGLE(void);
void TimeData_MODE_OK_LONG(void);
void TimeData_MODE_TIME_UP(void);
void TimeData_MODE_TIME_DN(void);
void TimeData_MODE_CLOCK_Single(void);
void TimeData_MODE_CLOCK_Long(void);

#endif
