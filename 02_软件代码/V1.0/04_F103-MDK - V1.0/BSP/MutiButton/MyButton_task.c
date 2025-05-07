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
#include "TimeData.h"
#include "AutoBright.h"


uint16_t COUNT_NUM = 0;

void BTN1_SINGLE_Handler(void *bnt)
{
    if (COUNT_NUM < 999)
        COUNT_NUM++;
    printf("BTN1_SINGLE_Handler\n");
}
void BTN1_DOUBLE_Handler(void *bnt)
{
    if (COUNT_NUM < 999)
        COUNT_NUM += 2;
    printf("BTN1_DOUBLE_Handler\n");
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
BTN2_mode_t btn2_mode = BTN2_MODE_CLOCK;
// 时钟控制
TIME_focus_t time_focus = TIME_FOCUS_NONE;
uint16_t time_focus_temp;
// 秒表控制
time_t clock_timestamp[3] = {0, 0, 0};
uint32_t clock_timesave[3] = {0, 0, 0};
uint8_t clock_en[3] = {0, 0, 0};
uint8_t clock_focus = 0; // 1 - CLOCK_MAX

void BTN2_SINGLE_Handler(void *bnt)
{
    // 时钟模式下 单击 切换设置对象
    if (btn2_mode == BTN2_MODE_TIME)
    {
        time_focus++;
        if (time_focus >= TIME_FOCUS_MAX)
        {
            time_focus = TIME_FOCUS_YEAR;
        }
        switch (time_focus)
        {
        case TIME_FOCUS_YEAR:
            if (time_focus_temp != TData_time.second) // 设置秒
            {
                TData_time.second = time_focus_temp;
                ds3231_basic_set_time(&TData_time);
            }
            time_focus_temp = TData_time.year;
            break;
        // case TIME_FOCUS_WEEK:
        //     if (time_focus_temp != TData_time.year) // 设置年
        //     {
        //         TData_time.year = time_focus_temp;
        //         ds3231_basic_set_time(&TData_time);
        //     }
        //     time_focus_temp = TData_time.week;
        //     break;
        case TIME_FOCUS_MONTH:
            // if (time_focus_temp != TData_time.week) // 设置星期
            // {
            //     TData_time.week = time_focus_temp;
            //     ds3231_basic_set_time(&TData_time);
            // }
            if (time_focus_temp != TData_time.year) // 设置年
            {
                TData_time.year = time_focus_temp;
                TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
                ds3231_basic_set_time(&TData_time);
            }
            time_focus_temp = TData_time.month;
            break;
        case TIME_FOCUS_DAY:
            if (time_focus_temp != TData_time.month) // 设置月
            {
                TData_time.month = time_focus_temp;
                TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
                ds3231_basic_set_time(&TData_time);
            }
            time_focus_temp = TData_time.date;
            break;
        case TIME_FOCUS_HOUR:
            if (time_focus_temp != TData_time.date) // 设置日
            {
                TData_time.date = time_focus_temp;
                TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
                ds3231_basic_set_time(&TData_time);
            }
            time_focus_temp = TData_time.hour;
            break;
        case TIME_FOCUS_MINUTE:
            if (time_focus_temp != TData_time.hour) // 设置时
            {
                TData_time.hour = time_focus_temp;
                ds3231_basic_set_time(&TData_time);
            }
            time_focus_temp = TData_time.minute;
            break;
        case TIME_FOCUS_SECOND:
            if (time_focus_temp != TData_time.minute) // 设置分
            {
                TData_time.minute = time_focus_temp;
                ds3231_basic_set_time(&TData_time);
            }
            time_focus_temp = TData_time.second;
            break;

        default:
            break;
        }
    }

    // 秒表模式下 单击 切换秒表对象
    if (btn2_mode == BTN2_MODE_CLOCK)
    {
        clock_focus++;
        if (clock_focus >= CLOCK_MAX)
        {
            clock_focus = 0;
        }
    }
}

void BTN2_LONG_PRESS_Handler(void *bnt)
{
    if (btn2_mode == BTN2_MODE_CLOCK)
    {
        btn2_mode = BTN2_MODE_TIME;
        time_focus = TIME_FOCUS_YEAR;
        time_focus_temp = TData_time.year;
    }
    else
    {
        btn2_mode = BTN2_MODE_CLOCK;
        time_focus = TIME_FOCUS_NONE;
    }
}

void BTN2_DOUBLE_Handler(void *bnt)
{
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
    uint8_t temp_max_day;
    if (btn2_mode == BTN2_MODE_TIME)
    {
        if (now_event == LONG_PRESS_HOLD)
        {
            t++;
            if (t > 40)
            {
                t = 0;
            }
            else
                return;
        }
        if (btn2_mode == BTN2_MODE_TIME)
        {
            switch (time_focus)
            {
            case TIME_FOCUS_YEAR:
                if (time_focus_temp < 2100)
                    time_focus_temp++;
                if (TData_time.date > (temp_max_day = get_maxDay(time_focus_temp, TData_time.year)))
                {
                    TData_time.date = temp_max_day;
                }
                TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
                break;
            // case TIME_FOCUS_WEEK:
            //     time_focus_temp++;
            //     if (time_focus_temp > 7)
            //         time_focus_temp = 1;
            //     break;
            case TIME_FOCUS_MONTH:
                time_focus_temp++;
                if (time_focus_temp > 12)
                    time_focus_temp = 1;
                if (TData_time.date > (temp_max_day = get_maxDay(time_focus_temp, TData_time.year)))
                {
                    TData_time.date = temp_max_day;
                }
                TData_time.week = calculateWeekday(TData_time.date, TData_time.month, TData_time.year);
                break;
            case TIME_FOCUS_DAY:
                time_focus_temp++;
                if (time_focus_temp > get_maxDay(TData_time.month, TData_time.year))
                    time_focus_temp = 1;
                TData_time.week = calculateWeekday(time_focus_temp, TData_time.month, TData_time.year);
                break;
            case TIME_FOCUS_HOUR:
                time_focus_temp++;
                if (time_focus_temp > 23)
                    time_focus_temp = 0;
                break;
            case TIME_FOCUS_MINUTE:
                time_focus_temp++;
                if (time_focus_temp > 59)
                    time_focus_temp = 0;
                break;
            case TIME_FOCUS_SECOND:
                time_focus_temp++;
                if (time_focus_temp > 59)
                    time_focus_temp = 0;
                break;

            default:
                break;
            }
        }
    }
    if (btn2_mode == BTN2_MODE_CLOCK)
    {
        if (now_event == SINGLE_CLICK)
        {
            // 启动
            if (clock_en[clock_focus] == 0)
            {
                clock_en[clock_focus] = 1;
                ds3231_basic_get_timestamp(&(clock_timestamp[clock_focus]));
            }
            else // 停止
            {
                clock_en[clock_focus] = 0;
                time_t timestamp_temp;
                ds3231_basic_get_timestamp(&timestamp_temp);
                clock_timesave[clock_focus] = timestamp_temp - clock_timestamp[clock_focus];
            }
        }
        if (now_event == LONG_PRESS_HOLD)
        {
            clock_timestamp[clock_focus] = 0;
            clock_timesave[clock_focus] = 0;
            clock_en[clock_focus] = 0;
        }
    }
}

void BTN4_SINGLE_Handler(void *bnt)
{
    PressEvent now_event;
    static uint16_t t = 0;
    now_event = get_button_event(bnt);
    if (now_event == LONG_PRESS_HOLD)
    {
        t++;
        if (t > 40)
        {
            t = 0;
        }
        else
            return;
    }

    if (btn2_mode == BTN2_MODE_TIME)
    {
        switch (time_focus)
        {
        case TIME_FOCUS_YEAR:
            if (time_focus_temp > 2000)
                time_focus_temp--;
            break;
        // case TIME_FOCUS_WEEK:
        //     time_focus_temp--;
        //     if (time_focus_temp == 0)
        //         time_focus_temp = 7;
        //     break;
        case TIME_FOCUS_MONTH:
            time_focus_temp--;
            if (time_focus_temp == 0)
                time_focus_temp = 12;
            break;
        case TIME_FOCUS_DAY:
            time_focus_temp--;
            if (time_focus_temp == 0)
                time_focus_temp = 31;
            break;
        case TIME_FOCUS_HOUR:
            time_focus_temp--;
            if (time_focus_temp == 0)
                time_focus_temp = 23;
            break;
        case TIME_FOCUS_MINUTE:
            time_focus_temp--;
            if (time_focus_temp == 0)
                time_focus_temp = 59;
            break;
        case TIME_FOCUS_SECOND:
            if (time_focus_temp == 0)
                time_focus_temp = 59;
            else
                time_focus_temp--;
            break;

        default:
            break;
        }
    }
}

// void BTN5_SINGLE_Handler(void *bnt)
// {
//     LED_Toggle(&LED_PC13);
// }

void BTN_Bright_SINGLE_Handler(void *bnt)
{
    button_id_t id = (button_id_t)(((struct Button *)bnt)->button_id);
    switch (id)
    {
    case BUTTON_ID_OK:
    printf("AutoBright_state:%d\n", AutoBright_state);
        AutoBright_state++;
        if (AutoBright_state >= AUTOBRIGHT_STATE_MAX)
            AutoBright_state = (AutoBright_state_t)0;
        break;
    case BUTTON_ID_UP:
        if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
        {
            if (auto_bright_param < 0.3)
                auto_bright_param += 0.05;
        }
        if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
        {
            if (Bright_value < 99.5)
                Bright_value += 0.5;
        }
        break;
    case BUTTON_ID_DN:
        if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
        {
            if (auto_bright_param > 0.08)
                auto_bright_param -= 0.05;
        }
        if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
        {
            if (Bright_value > 0.6)
                Bright_value -= 0.5;
        }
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
            if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
            {
                if (auto_bright_param < 0.3)
                    auto_bright_param += 0.005;
            }
            if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
            {
                if (Bright_value < 99.5)
                    Bright_value += 0.5;
            }
            break;
        case BUTTON_ID_DN:
            if (AutoBright_state == AUTOBRIGHT_STATE_AUTO)
            {
                if (auto_bright_param > 0.08)
                    auto_bright_param -= 0.005;
            }
            if (AutoBright_state == AUTOBRIGHT_STATE_ABSOLUTE)
            {
                if (Bright_value > 0.6)
                    Bright_value -= 0.5;
            }
            break;
        }
    }
}

void MyButton_task_init(void)
{
    button_attach(&btn[BUTTON_ID_1], SINGLE_CLICK, BTN1_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_1], DOUBLE_CLICK, BTN1_DOUBLE_Handler);
    button_attach(&btn[BUTTON_ID_1], LONG_PRESS_START, BTN1_LONG_PRESS_Handler);

    button_attach(&btn[BUTTON_ID_2], SINGLE_CLICK, BTN2_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_2], LONG_PRESS_START, BTN2_LONG_PRESS_Handler);
    button_attach(&btn[BUTTON_ID_2], DOUBLE_CLICK, BTN2_DOUBLE_Handler);

    button_attach(&btn[BUTTON_ID_3], SINGLE_CLICK, BTN3_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_3], LONG_PRESS_HOLD, BTN3_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_4], SINGLE_CLICK, BTN4_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_4], LONG_PRESS_HOLD, BTN4_SINGLE_Handler);
    // button_attach(&btn[BUTTON_ID_5], SINGLE_CLICK, BTN5_SINGLE_Handler);

    button_attach(&btn[BUTTON_ID_OK], SINGLE_CLICK, BTN_Bright_SINGLE_Handler);
    // button_attach(&btn[BUTTON_ID_OK], LONG_PRESS_START, BTN_Bright_LONG_HOLD_Handler);
    button_attach(&btn[BUTTON_ID_UP], SINGLE_CLICK, BTN_Bright_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_UP], LONG_PRESS_HOLD, BTN_Bright_LONG_HOLD_Handler);
    button_attach(&btn[BUTTON_ID_DN], SINGLE_CLICK, BTN_Bright_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_DN], LONG_PRESS_HOLD, BTN_Bright_LONG_HOLD_Handler);
}

void MyButton_task(void *p)
{
    while (1)
    {
        button_ticks();
        // vTaskDelay(5);
    }
}
