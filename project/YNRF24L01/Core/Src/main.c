/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "key.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern uint8_t NRF24L01_TxPacket[];
extern uint8_t NRF24L01_RxPacket[];
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#include "OLED.h"
#include "NRF24L01.h"
#include "adc.h"
#include "tim.h"
  int16_t x,y;
  extern uint8_t NRFnum;
  uint16_t i;
  int k;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  NRF24L01_init();
  NRF24L01_init_2();
  HAL_ADC_Start(&hadc1);
  HAL_ADC_Start(&hadc2);
  OLED_Init();
  HAL_TIM_Base_Start_IT(&htim1);
  
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    //if(x!=0||y!=0)
    //{
    //  NRFnum=0;
    //}
    //else
    //{
    //if(NRFnum>=3000)
    //{
    // NRF24L01_PowerDown();
    // NRF24L01_PowerDown_2();
    // OLED_ShowString(3,3,"OVER"); 
    //}
    //}
 OLED_ShowNum(4,1,i,5);   
HAL_ADC_PollForConversion(&hadc1,HAL_MAX_DELAY);
uint32_t dr1=HAL_ADC_GetValue(&hadc1);
HAL_ADC_PollForConversion(&hadc2,HAL_MAX_DELAY);
uint32_t dr2=HAL_ADC_GetValue(&hadc2);

x=dead_zone(dr1);
y=dead_zone(dr2);
NRF24L01_TxPacket[0]=x;
NRF24L01_TxPacket[1]=y;
  if(dead_zone(dr1)||dead_zone(dr2))
  {
  NRF24L01_Send();
  if(NRF24L01_Receive_2()==1)
    {
  
    OLED_ShowSignedNum(1,1,(int8_t)NRF24L01_RxPacket[0],3);
    OLED_ShowChar(1,5,'%');
    OLED_ShowSignedNum(2,1,(int8_t)NRF24L01_RxPacket[1],3);
    OLED_ShowChar(2,5,'%');
     OLED_ShowString(3,3,"OK");
    }
    else
    {
      OLED_ShowString(3,3,"NO");
    }
  }
  if(dead_zone(dr1)==0&&dead_zone(dr2)==0)
  {
  
  NRF24L01_Send();
  if(NRF24L01_Receive_2()==1)
    {
    OLED_ShowSignedNum(1,1,(int8_t)NRF24L01_RxPacket[0],1);
    OLED_ShowChar(1,3,'%');
    OLED_ShowSignedNum(2,1,(int8_t)NRF24L01_RxPacket[1],1);
    OLED_ShowChar(2,3,'%');
    OLED_ShowChar(1,4,' ');
    OLED_ShowChar(1,5,' ');
    OLED_ShowChar(2,4,' ');
    OLED_ShowChar(2,5,' ');
     OLED_ShowString(3,3,"OK");
    }
    else
     {
      OLED_ShowString(3,3,"NO");
    }
  }
  if(x>0)
  {
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_2,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_1,GPIO_PIN_SET);
  }
  if(x<0)
  {
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_1,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_2,GPIO_PIN_SET);
  }
  if(y<0)
  {
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_0,GPIO_PIN_RESET);
     HAL_GPIO_WritePin(GPIOE,GPIO_PIN_3,GPIO_PIN_SET);
  }
  if(y>0)
  {
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_3,GPIO_PIN_RESET);
     HAL_GPIO_WritePin(GPIOE,GPIO_PIN_0,GPIO_PIN_SET);
  }
  if(x==0)
  {
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_2,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_1,GPIO_PIN_SET);
  }
  if(y==0)
  {
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_3,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE,GPIO_PIN_0,GPIO_PIN_SET);
  } 
  
  if(Key_GetNum()==1)
  {
   NRF24L01_init();
   NRF24L01_init_2();
   k++;
   OLED_ShowNum(3,8,k,2);
  
  /* USER CODE END 3 */
}
}
}
/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
if(htim==&htim1)
{
extern uint16_t i;
i++;

Key_Tick();
}
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();

  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
