/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#define button1_Pin GPIO_PIN_13
#define button1_GPIO_Port GPIOC
#define button2_Pin GPIO_PIN_14
#define button2_GPIO_Port GPIOC
#define button3_Pin GPIO_PIN_15
#define button3_GPIO_Port GPIOC
#define d_Pin GPIO_PIN_3
#define d_GPIO_Port GPIOA
#define e_Pin GPIO_PIN_4
#define e_GPIO_Port GPIOA
#define f_Pin GPIO_PIN_5
#define f_GPIO_Port GPIOA
#define g_Pin GPIO_PIN_6
#define g_GPIO_Port GPIOA
#define a1_Pin GPIO_PIN_0
#define a1_GPIO_Port GPIOB
#define b1_Pin GPIO_PIN_1
#define b1_GPIO_Port GPIOB
#define c1_Pin GPIO_PIN_2
#define c1_GPIO_Port GPIOB
#define c3_Pin GPIO_PIN_10
#define c3_GPIO_Port GPIOB
#define d3_Pin GPIO_PIN_11
#define d3_GPIO_Port GPIOB
#define a4_Pin GPIO_PIN_12
#define a4_GPIO_Port GPIOB
#define b4_Pin GPIO_PIN_13
#define b4_GPIO_Port GPIOB
#define c4_Pin GPIO_PIN_14
#define c4_GPIO_Port GPIOB
#define d4_Pin GPIO_PIN_15
#define d4_GPIO_Port GPIOB
#define ledred_Pin GPIO_PIN_8
#define ledred_GPIO_Port GPIOA
#define ledyellow_Pin GPIO_PIN_9
#define ledyellow_GPIO_Port GPIOA
#define ledgreen_Pin GPIO_PIN_10
#define ledgreen_GPIO_Port GPIOA
#define ledred1_Pin GPIO_PIN_11
#define ledred1_GPIO_Port GPIOA
#define ledyellow1_Pin GPIO_PIN_12
#define ledyellow1_GPIO_Port GPIOA
#define ledgreen1_Pin GPIO_PIN_13
#define ledgreen1_GPIO_Port GPIOA
#define d1_Pin GPIO_PIN_3
#define d1_GPIO_Port GPIOB
#define a2_Pin GPIO_PIN_4
#define a2_GPIO_Port GPIOB
#define b2_Pin GPIO_PIN_5
#define b2_GPIO_Port GPIOB
#define c2_Pin GPIO_PIN_6
#define c2_GPIO_Port GPIOB
#define d2_Pin GPIO_PIN_7
#define d2_GPIO_Port GPIOB
#define a3_Pin GPIO_PIN_8
#define a3_GPIO_Port GPIOB
#define b3_Pin GPIO_PIN_9
#define b3_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
