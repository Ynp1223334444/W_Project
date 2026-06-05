/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#define mot1_sin_Pin GPIO_PIN_0
#define mot1_sin_GPIO_Port GPIOC
#define mot1_sinC1_Pin GPIO_PIN_1
#define mot1_sinC1_GPIO_Port GPIOC
#define Motor1_s_PWM_Pin GPIO_PIN_0
#define Motor1_s_PWM_GPIO_Port GPIOA
#define motor2_sPWM_Pin GPIO_PIN_1
#define motor2_sPWM_GPIO_Port GPIOA
#define Mot1_sEncoder_Pin GPIO_PIN_6
#define Mot1_sEncoder_GPIO_Port GPIOA
#define Mot1_sEncoderA7_Pin GPIO_PIN_7
#define Mot1_sEncoderA7_GPIO_Port GPIOA
#define mort2_sin_Pin GPIO_PIN_4
#define mort2_sin_GPIO_Port GPIOC
#define mot2_sin_Pin GPIO_PIN_5
#define mot2_sin_GPIO_Port GPIOC
#define mot2_sencoder_Pin GPIO_PIN_9
#define mot2_sencoder_GPIO_Port GPIOE
#define mot2_sencoderE11_Pin GPIO_PIN_11
#define mot2_sencoderE11_GPIO_Port GPIOE
#define Bsp_Encoder_Pin GPIO_PIN_12
#define Bsp_Encoder_GPIO_Port GPIOD
#define bsp_Encoder_Pin GPIO_PIN_13
#define bsp_Encoder_GPIO_Port GPIOD
#define key_Pin GPIO_PIN_1
#define key_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
