/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
// #include "FreeRTOS.h"
// #include "task.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define KEY_1_Pin GPIO_PIN_13
#define KEY_1_GPIO_Port GPIOC
#define KEY_4_Pin GPIO_PIN_0
#define KEY_4_GPIO_Port GPIOA
#define KEY_3_Pin GPIO_PIN_1
#define KEY_3_GPIO_Port GPIOA
#define KEY_2_Pin GPIO_PIN_2
#define KEY_2_GPIO_Port GPIOA
#define ADC_TEMT6000_Pin GPIO_PIN_3
#define ADC_TEMT6000_GPIO_Port GPIOA
#define ADC_BAT_Pin GPIO_PIN_4
#define ADC_BAT_GPIO_Port GPIOA
#define POW_CT_Pin GPIO_PIN_0
#define POW_CT_GPIO_Port GPIOB
#define KEY_POW_Pin GPIO_PIN_1
#define KEY_POW_GPIO_Port GPIOB
#define RF_D3_Pin GPIO_PIN_12
#define RF_D3_GPIO_Port GPIOB
#define RF_D2_Pin GPIO_PIN_13
#define RF_D2_GPIO_Port GPIOB
#define RF_D1_Pin GPIO_PIN_14
#define RF_D1_GPIO_Port GPIOB
#define RF_D0_Pin GPIO_PIN_15
#define RF_D0_GPIO_Port GPIOB
#define KEY_DN_Pin GPIO_PIN_11
#define KEY_DN_GPIO_Port GPIOA
#define KEY_OK_Pin GPIO_PIN_12
#define KEY_OK_GPIO_Port GPIOA
#define KEY_UP_Pin GPIO_PIN_3
#define KEY_UP_GPIO_Port GPIOB
#define LCD_RS_Pin GPIO_PIN_4
#define LCD_RS_GPIO_Port GPIOB
#define LCD_CS_Pin GPIO_PIN_5
#define LCD_CS_GPIO_Port GPIOB
#define LCD_RST_Pin GPIO_PIN_6
#define LCD_RST_GPIO_Port GPIOB
#define LCD_LED_Pin GPIO_PIN_7
#define LCD_LED_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
