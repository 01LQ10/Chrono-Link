/**
 ******************************************************************************
 * @file    LED.h
 * @author  LQ
 * @version V3.0
 * @date    2024-11-12
 * @brief   GPIO����LED
 ******************************************************************************
 * @attention
 *
 ******************************************************************************
 */

#ifndef _MYBUTTON_TASK_H
#define _MYBUTTON_TASK_H

#include "main.h"
#include "driver_ds3231_basic.h"

typedef enum
{
    BTN2_MODE_TIME,
    BTN2_MODE_CLOCK,
} BTN2_mode_t;

typedef enum
{
    TIME_FOCUS_NONE = 0,
    TIME_FOCUS_YEAR,
    // TIME_FOCUS_WEEK,
    TIME_FOCUS_MONTH,
    TIME_FOCUS_DAY,
    TIME_FOCUS_HOUR,
    TIME_FOCUS_MINUTE,
    TIME_FOCUS_SECOND,
    TIME_FOCUS_MAX
}TIME_focus_t;

extern BTN2_mode_t btn2_mode;
extern TIME_focus_t time_focus;
extern uint16_t time_focus_temp;

extern uint16_t COUNT_NUM;

extern uint32_t clock_timestamp[3];
extern uint32_t clock_timesave[3];
extern uint8_t clock_en[3];

// 秒表控制
#define CLOCK_MAX 3
extern time_t clock_timestamp[3];
extern uint32_t clock_timesave[3];
extern uint8_t clock_en[3];
extern uint8_t clock_focus; // 1 - CLOCK_MAX

void MyButton_task_init(void);
void MyButton_task(void* p);

#endif
