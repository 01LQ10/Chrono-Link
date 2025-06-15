/**
 ******************************************************************************
 * @file    MyKEY.c
 * @author  LQ
 * @version V1.0
 * @date    2024-12-16
 * @brief   ����״̬��
 ******************************************************************************
 * @attention
 *
 ******************************************************************************
 */

#include "MyButton.h"
#include "main.h"

struct Button btn[MyButton_NUM];

uint8_t BUTN_GPIO_read(uint8_t id)
{
    // return (uint8_t)HAL_GPIO_ReadPin(KEY_1_GPIO_Port, KEY_1_Pin);
    switch (id)
    {
    case BUTTON_ID_1:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_1_GPIO_Port, KEY_1_Pin);
    case BUTTON_ID_2:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_2_GPIO_Port, KEY_2_Pin);
    case BUTTON_ID_3:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_3_GPIO_Port, KEY_3_Pin);
    case BUTTON_ID_4:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_4_GPIO_Port, KEY_4_Pin);
    case BUTTON_ID_OK:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_OK_GPIO_Port, KEY_OK_Pin);
    case BUTTON_ID_UP:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_UP_GPIO_Port, KEY_UP_Pin);
    case BUTTON_ID_DN:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_DN_GPIO_Port, KEY_DN_Pin);
    case BUTTON_ID_D0:
        return (uint8_t)HAL_GPIO_ReadPin(RF_D0_GPIO_Port, RF_D0_Pin);
    case BUTTON_ID_D1:
        return (uint8_t)HAL_GPIO_ReadPin(RF_D1_GPIO_Port, RF_D1_Pin);
    case BUTTON_ID_D2:
        return (uint8_t)HAL_GPIO_ReadPin(RF_D2_GPIO_Port, RF_D2_Pin);
    case BUTTON_ID_D3:
        return (uint8_t)HAL_GPIO_ReadPin(RF_D3_GPIO_Port, RF_D3_Pin);
        
    case BUTTON_ID_PW:
        return (uint8_t)HAL_GPIO_ReadPin(KEY_POW_GPIO_Port, KEY_POW_Pin);
    default:
        break;
    }
    return 255;
}

void BUTN_GPIO_init(void)
{
    // GPIO_InitTypeDef GPIO_InitStruct = {0};

    /*Configure GPIO pin : PtPin */
    // GPIO_InitStruct.Pin = KEY_1_Pin;
    // GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStruct.Pull = GPIO_PULLUP;
    // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    // HAL_GPIO_Init(KEY_1_GPIO_Port, &GPIO_InitStruct);
}

void MyButton_start(void)
{
    button_start(&btn[BUTTON_ID_1]);
    button_start(&btn[BUTTON_ID_2]);
    button_start(&btn[BUTTON_ID_3]);
    button_start(&btn[BUTTON_ID_4]);
    button_start(&btn[BUTTON_ID_OK]);
    button_start(&btn[BUTTON_ID_UP]);
    button_start(&btn[BUTTON_ID_DN]);
    button_start(&btn[BUTTON_ID_D0]);
    button_start(&btn[BUTTON_ID_D1]);
    button_start(&btn[BUTTON_ID_D2]);
    button_start(&btn[BUTTON_ID_D3]);
    button_start(&btn[BUTTON_ID_PW]);
}

void MyButton_Init(void)
{
    BUTN_GPIO_init();
    button_init(&btn[BUTTON_ID_1], BUTN_GPIO_read, 0, BUTTON_ID_1);
    button_init(&btn[BUTTON_ID_2], BUTN_GPIO_read, 0, BUTTON_ID_2);
    button_init(&btn[BUTTON_ID_3], BUTN_GPIO_read, 0, BUTTON_ID_3);
    button_init(&btn[BUTTON_ID_4], BUTN_GPIO_read, 0, BUTTON_ID_4);
    button_init(&btn[BUTTON_ID_OK], BUTN_GPIO_read, 0, BUTTON_ID_OK);
    button_init(&btn[BUTTON_ID_UP], BUTN_GPIO_read, 0, BUTTON_ID_UP);
    button_init(&btn[BUTTON_ID_DN], BUTN_GPIO_read, 0, BUTTON_ID_DN);
    button_init(&btn[BUTTON_ID_D0], BUTN_GPIO_read, 1, BUTTON_ID_D0);
    button_init(&btn[BUTTON_ID_D1], BUTN_GPIO_read, 1, BUTTON_ID_D1);
    button_init(&btn[BUTTON_ID_D2], BUTN_GPIO_read, 1, BUTTON_ID_D2);
    button_init(&btn[BUTTON_ID_D3], BUTN_GPIO_read, 1, BUTTON_ID_D3);
    button_init(&btn[BUTTON_ID_PW], BUTN_GPIO_read, 0, BUTTON_ID_PW);

    MyButton_task_init();

    MyButton_start();

    printf("BUTN Init OK\n");
}
