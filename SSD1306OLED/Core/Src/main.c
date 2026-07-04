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
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "SSD1306I2C.h"
#include "fonts.h"
#include "SSD1306.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
SSD1306_Typedef SSD1306;
SSD1306_Status_t status = SSD1306_OK;
FontDef Font_7x10;
uint32_t last_tick = 0;
uint8_t counter = 0;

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
  MX_DMA_Init();
  MX_I2C2_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  
  /* Bind hardware interfaces first */
  SSD1306_Init_Driver(&SSD1306, &hi2c2, SSD1306_I2C_ADDRESS);

  /* --- Initialization Sequence from Datasheet --- */
  /* 1. Set MUX Ratio (A8h, 3Fh) */
  SSD1306_Set_MultiplexRatio(&SSD1306, SSD1306_MUX_RATIO_64);
  
  /* 2. Set Display Offset (D3h, 00h). Uses DMA, so we wait if busy */
  while(SSD1306_Set_DisplayOffset(&SSD1306, 0) == SSD1306_BUSY);
  
  /* 3. Set Display Start Line (40h). Uses DMA, so we wait if busy */
  while(SSD1306_Set_DisplayStartLine(&SSD1306, 0) == SSD1306_BUSY);
  
  /* 4. Set Segment re-map (A0h) - Normal mapping */
  SSD1306_Set_HorizontalFlip(&SSD1306, SSD1306_CMD_SET_SEG_REMAP_NORMAL);
  
  /* 5. Set COM Output Scan Direction (C0h) - Normal direction */
  SSD1306_Set_VerticalFlip(&SSD1306, SSD1306_CMD_SET_COM_SCAN_NORMAL);
  
  /* 6. Set COM Pins hardware configuration (DAh, 12h) - Alternative, no remap */
  SSD1306_Set_ComPinsConfig(&SSD1306, SSD1306_COM_PINS_ALT_NO_REMAP);
  
  /* 7. Set Contrast Control (81h, 7Fh) */
  SSD1306_Set_Contrast(&SSD1306, SSD1306_CONTRAST_DEFAULT);
  
  /* 8. Disable Entire Display On (A4h) - Resume RAM content */
  SSD1306_Set_EntireDisplayResume(&SSD1306);
  
  /* 9. Set Normal Display (A6h) */
  SSD1306_Set_NormalDisplay(&SSD1306);
  
  /* 10. Set Osc Frequency (D5h, 80h) - Divide ratio 0, Freq 8 */
  SSD1306_Set_DivideRatioAndFreq(&SSD1306, 0, 8);

  /* 11. Set Pre-charge Period (D9h, 22h) - Phase 1 = 2, Phase 2 = 2 */
  SSD1306_Set_PrechargePeriod(&SSD1306, 2, 2);

  /* 12. Set VCOMH Deselect Level (DBh, 20h) - ~0.77 x VCC */
  SSD1306_Set_VCOMH(&SSD1306, SSD1306_VCOMH_0_77_VCC);
  
  /* 13. Enable charge pump regulator (8Dh, 14h) */
  SSD1306_Set_ChargePump(&SSD1306);
  
  /* 14. Display On (AFh) */
  SSD1306_Set_DisplayON(&SSD1306);

  /* --- Driver Level Setup --- */
  SSD1306_Set_AddressingMode(&SSD1306, SSD1306_ADDR_MODE_HORIZ);
  SSD1306_Set_ColumnAddress(&SSD1306, 0, 127);
  SSD1306_Set_PageAddress(&SSD1306, 0, 7);
  
  SSD1306_Font11x18Init(&SSD1306, &Font_7x10);

  /* Start the hardware timer for automatic frame refreshing */
  HAL_TIM_Base_Start_IT(&htim4);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    if (HAL_GetTick() - last_tick > 100)
    {
      last_tick = HAL_GetTick();
      if (counter < 64 && SSD1306_Set_DisplayStartLine(&SSD1306, counter) == SSD1306_OK)
      {
        SSD1306_Set_DisplayStartLine(&SSD1306, counter);
       // SSD1306_Refresh_Screen(&SSD1306);
        counter++;
      }
      else if (counter >= 64)
      {
        counter = 0;
      }
    }

    /* USER CODE END 3 */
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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM4)
  {
  // SSD1306_Refresh_Screen(&SSD1306);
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
