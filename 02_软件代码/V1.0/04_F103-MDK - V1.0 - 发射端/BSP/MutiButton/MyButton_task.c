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
#include "driver_nrf24l01_send_receive_test.h"

uint8_t str[32];

typedef enum
{
    NRF_EVENT_SWITCH = '0',
    NRF_EVENT_START_STOP = '1',
    NRF_EVENT_CLEAR = '2',
} NRF_EVENT_t;

/* 秒表切换 */
void BTN1_SINGLE_Handler(void *bnt)
{
    str[0] = NRF_EVENT_SWITCH;
    NRF24L01_SEND(str, 32);
    printf("BTN1_SINGLE_Handler\n");
}
void BTN1_DOUBLE_Handler(void *bnt)
{
    printf("BTN1_DOUBLE_Handler\n");
}
void BTN1_LONG_PRESS_Handler(void *bnt)
{
}

/* 启动暂停 归零 */
void BTN2_SINGLE_Handler(void *bnt)
{
    str[0] = NRF_EVENT_START_STOP;
    NRF24L01_SEND(str, 32);
}

void BTN2_LONG_PRESS_Handler(void *bnt)
{
    str[0] = NRF_EVENT_CLEAR;
    NRF24L01_SEND(str, 32);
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
}

void BTN4_SINGLE_Handler(void *bnt)
{
}

void MyButton_task_init(void)
{
    button_attach(&btn[BUTTON_ID_1], SINGLE_CLICK, BTN1_SINGLE_Handler);
    // button_attach(&btn[BUTTON_ID_1], DOUBLE_CLICK, BTN1_DOUBLE_Handler);
    // button_attach(&btn[BUTTON_ID_1], LONG_PRESS_START, BTN1_LONG_PRESS_Handler);

    button_attach(&btn[BUTTON_ID_2], SINGLE_CLICK, BTN2_SINGLE_Handler);
    button_attach(&btn[BUTTON_ID_2], LONG_PRESS_START, BTN2_LONG_PRESS_Handler);
    // button_attach(&btn[BUTTON_ID_2], DOUBLE_CLICK, BTN2_DOUBLE_Handler);

    //    button_attach(&btn[BUTTON_ID_3], SINGLE_CLICK, BTN3_SINGLE_Handler);
    //    button_attach(&btn[BUTTON_ID_3], LONG_PRESS_HOLD, BTN3_SINGLE_Handler);
    //    button_attach(&btn[BUTTON_ID_4], SINGLE_CLICK, BTN4_SINGLE_Handler);
    //    button_attach(&btn[BUTTON_ID_4], LONG_PRESS_HOLD, BTN4_SINGLE_Handler);
}

void MyButton_task(void *p)
{
    while (1)
    {
        button_ticks();
        vTaskDelay(5);
    }
}
