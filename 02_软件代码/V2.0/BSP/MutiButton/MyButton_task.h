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
#include "TimeData.h"


void MyButton_task_init(void);
void MyButton_task(uint16_t t);

#endif
