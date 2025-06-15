/**
 ******************************************************************************
 * @file    MyKEY.c
 * @author  LQ
 * @version V1.0
 * @date    2024-12-16
 * @brief
 ******************************************************************************
 * @attention
 *
 ******************************************************************************
 */

#include "MyButton_task.h"
#include "MyButton.h"
#include <stdio.h>
#include "driver_uc1604_basic.h"
#include "TimeData.h"
#include "AutoBright.h"
#include "Power.h"

uint16_t COUNT_NUM = 0;

void BTN1_SINGLE_Handler(void *bnt)
{
    // printf("btn_1\n");
    if (COUNT_NUM < 99)
        COUNT_NUM++;
}
void BTN1_LONG_PRESS_Handler(void *bnt)
{
    COUNT_NUM = 0;
}

/** BTN2 功能描述
 * 长按切换 秒表控制 和 时钟设置 模式
 * 时钟模式下 单机切换设置对象 年月日 时分秒；双击保存时间
 * 秒表模式下 单机进行秒表切换
 */

void BTN2_SINGLE_Handler(void *bnt)
{
    TimeData_MODE_OK_SINGLE();
}

void BTN2_LONG_PRESS_Handler(void *bnt)
{
    TimeData_MODE_OK_LONG();
}

/** BTN3
 *
 *
 */
void BTN3_SINGLE_Handler(void *bnt)
{
    PressEvent now_event;
    now_event = get_button_event(bnt);

    static uint16_t t = 0;

    if (btn2_mode == BTN2_MODE_TIME)
    {
        if (now_event == LONG_PRESS_HOLD)
        {
            t++;
            if (t > 20)
            {
                t = 0;
            }
            else
                return;
        }
        TimeData_MODE_TIME_UP();
    }

    if (btn2_mode == BTN2_MODE_CLOCK)
    {
        if (now_event == SINGLE_CLICK)
        {
            TimeData_MODE_CLOCK_Single();
        }
        if (now_event == LONG_PRESS_HOLD)
        {
            TimeData_MODE_CLOCK_Long();
        }
    }
}

void BTN4_SINGLE_Handler(void *bnt)
{
    // printf("btn_4\n");
    PressEvent now_event;
    static uint16_t t = 0;
    now_event = get_button_event(bnt);
    if (now_event == LONG_PRESS_HOLD)
    {
        t++;
        if (t > 20)
        {
            t = 0;
        }
        else
            return;
    }

    if (btn2_mode == BTN2_MODE_TIME)
    {
        TimeData_MODE_TIME_DN();
    }
}

void BTN_Bright_SINGLE_Handler(void *bnt)
{
    button_id_t id = (button_id_t)(((struct Button *)bnt)->button_id);
    switch (id)
    {
    case BUTTON_ID_OK:
        AutoBright_OK_Single();
        break;
    case BUTTON_ID_UP:
        AutoBright_UP_Single();
        break;
    case BUTTON_ID_DN:
        AutoBright_DN_Single();
        break;
    }
}

void BTN_Bright_LONG_HOLD_Handler(void *bnt)
{
    static uint8_t count = 0;
    count++;
    if (count > 15)
    {
        count = 0;
        button_id_t id = (button_id_t)(((struct Button *)bnt)->button_id);
        switch (id)
        {
        case BUTTON_ID_UP:
            AutoBright_UP_Long();
            break;
        case BUTTON_ID_DN:
            AutoBright_DN_Long();
            break;
        }
        // printf("L:%f\n", Bright_value);
    }
}

void BTN_D0_SINGLE_Handler(void *bnt)
{
    // printf("btn_D0\n");
    // 计时的启停
    TimeData_MODE_CLOCK_Single();
}
void BTN_D1_SINGLE_Handler(void *bnt)
{
    // printf("btn_D1\n");
    // 计数
    BTN1_SINGLE_Handler(NULL);
}
void BTN_D2_SINGLE_Handler(void *bnt)
{
    // printf("btn_D2\n");
    // 切换秒表
    clock_focus++;
    if (clock_focus >= CLOCK_MAX)
    {
        clock_focus = 0;
    }
}
void BTN_D3_SINGLE_Handler(void *bnt)
{
    // printf("btn_D3\n");
    // 亮度模式
    AutoBright_OK_Single();
}

void BTN_PW_LONG_Handler(void *bnt)
{
    // printf("btn_PW\n");
    uc1604_gram_clear(&LCD_handle);
    uc1604_clear_screen(&LCD_handle);
    Power_off();
}

void MyButton_task_init(void)
{
    button_attach(&btn[BUTTON_ID_1], PRESS_DOWN, BTN1_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_1], LONG_PRESS_START, BTN1_LONG_PRESS_Handler);

    button_attach(&btn[BUTTON_ID_2], SINGLE_CLICK, BTN2_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_2], LONG_PRESS_START, BTN2_LONG_PRESS_Handler);
    // button_attach(&btn[BUTTON_ID_2], DOUBLE_CLICK, BTN2_DOUBLE_Handler);

    button_attach(&btn[BUTTON_ID_3], SINGLE_CLICK, BTN3_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_3], LONG_PRESS_HOLD, BTN3_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_4], SINGLE_CLICK, BTN4_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_4], LONG_PRESS_HOLD, BTN4_SINGLE_Handler);

    button_attach(&btn[BUTTON_ID_OK], SINGLE_CLICK, BTN_Bright_SINGLE_Handler);
    // button_attach(&btn[BUTTON_ID_OK], LONG_PRESS_START, BTN_Bright_LONG_HOLD_Handler);
    button_attach(&btn[BUTTON_ID_UP], PRESS_DOWN, BTN_Bright_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_UP], LONG_PRESS_HOLD, BTN_Bright_LONG_HOLD_Handler);
    button_attach(&btn[BUTTON_ID_DN], PRESS_DOWN, BTN_Bright_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_DN], LONG_PRESS_HOLD, BTN_Bright_LONG_HOLD_Handler);

    button_attach(&btn[BUTTON_ID_D0], PRESS_DOWN, BTN_D0_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_D1], PRESS_DOWN, BTN_D1_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_D2], PRESS_DOWN, BTN_D2_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_D3], PRESS_DOWN, BTN_D3_SINGLE_Handler);

    button_attach(&btn[BUTTON_ID_PW], LONG_PRESS_START, BTN_PW_LONG_Handler);
}

void MyButton_task(uint16_t t)
{
    if (t % TICKS_INTERVAL == 0)
        button_ticks();
}
