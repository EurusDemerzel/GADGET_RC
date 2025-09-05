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
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
#define servo_Pin GPIO_PIN_10
#define servo_GPIO_Port GPIOB
#define Right_1_Pin GPIO_PIN_14
#define Right_1_GPIO_Port GPIOB
#define Right_2_Pin GPIO_PIN_15
#define Right_2_GPIO_Port GPIOB
#define Right_3_Pin GPIO_PIN_8
#define Right_3_GPIO_Port GPIOD
#define Right_4_Pin GPIO_PIN_9
#define Right_4_GPIO_Port GPIOD
#define Right_5_Pin GPIO_PIN_10
#define Right_5_GPIO_Port GPIOD
#define Front_1_Pin GPIO_PIN_11
#define Front_1_GPIO_Port GPIOD
#define Front_2_Pin GPIO_PIN_14
#define Front_2_GPIO_Port GPIOD
#define Front_3_Pin GPIO_PIN_15
#define Front_3_GPIO_Port GPIOD
#define Front_4_Pin GPIO_PIN_2
#define Front_4_GPIO_Port GPIOG
#define Front_5_Pin GPIO_PIN_3
#define Front_5_GPIO_Port GPIOG
#define Left_1_Pin GPIO_PIN_4
#define Left_1_GPIO_Port GPIOG
#define Left_2_Pin GPIO_PIN_5
#define Left_2_GPIO_Port GPIOG
#define Left_3_Pin GPIO_PIN_6
#define Left_3_GPIO_Port GPIOG
#define Left_4_Pin GPIO_PIN_7
#define Left_4_GPIO_Port GPIOG
#define Left_5_Pin GPIO_PIN_8
#define Left_5_GPIO_Port GPIOG

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
