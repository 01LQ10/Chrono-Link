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

#ifndef _MYBUTTON_H
#define _MYBUTTON_H

#include "main.h"
#include "multi_button.h"
#include "MyButton_task.h"

typedef enum
{
    BUTTON_ID_1 = 0,
    BUTTON_ID_2 = 1,
    BUTTON_ID_3 = 2,
    BUTTON_ID_4 = 3,
    BUTTON_ID_OK = 4,
    BUTTON_ID_UP = 5,
    BUTTON_ID_DN = 6
} button_id_t;

#define MyButton_ticks button_ticks

extern struct Button btn[8];

void MyButton_Init(void);
void MyButton_start(void);

#endif
