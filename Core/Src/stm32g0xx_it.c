/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32g0xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stm32g0xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "adc.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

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
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

static uint32_t GetBreakTime();
static void turn_100V_on(uint32_t output);
static void turn_24V_on(uint32_t output);
static void turn_off(uint32_t output);
static void Write_4567();

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern TIM_HandleTypeDef htim14;
/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M0+ Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
  while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVC_IRQn 0 */

  /* USER CODE END SVC_IRQn 0 */
  /* USER CODE BEGIN SVC_IRQn 1 */

  /* USER CODE END SVC_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32G0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32g0xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles TIM14 global interrupt.
  */
void TIM14_IRQHandler(void)
{
  /* USER CODE BEGIN TIM14_IRQn 0 */

  HAL_GPIO_TogglePin(TEST0_GPIO_Port, TEST0_Pin);

#define ISR_FACTOR 5 // because this ISR is called 5 times per millisecond
#define MILLISECONDS_100V 4
#define MILLISECONDS_24V 21
#define SLOTS_100V (MILLISECONDS_100V*ISR_FACTOR)
#define SLOTS_24V (MILLISECONDS_24V*ISR_FACTOR)

  static uint32_t slotCounter = 0;
  static uint32_t output = 0;
  static uint32_t lastSlot;
  
  if(slotCounter == 0)
  {
	turn_off(0);
	turn_off(1);
	turn_off(2);
	turn_off(3);

	uint32_t time_break = GetBreakTime() * ISR_FACTOR;
  	lastSlot = SLOTS_100V + SLOTS_24V + time_break - 1;

  	turn_100V_on(output);
  }
  else if (slotCounter == SLOTS_100V)
  {
  	turn_24V_on(output);
  }
  else if (slotCounter == SLOTS_100V + SLOTS_24V)
  {
	  // Get here only if break-time is > 0
	  turn_off(output);
  }
  
  if(slotCounter == lastSlot)
  {
  	slotCounter = 0;
  	// Update output
  	output++;
  	if(output == 4)
  	{
  		output = 0;
  	}
  }
  else
  {
  	slotCounter++;
  }

  Write_4567();

  /* USER CODE END TIM14_IRQn 0 */
  HAL_TIM_IRQHandler(&htim14);
  /* USER CODE BEGIN TIM14_IRQn 1 */

  HAL_GPIO_TogglePin(TEST1_GPIO_Port, TEST1_Pin);
  adc0();
  adc1();
  adc2();
  HAL_GPIO_TogglePin(TEST1_GPIO_Port, TEST1_Pin);

  /* USER CODE END TIM14_IRQn 1 */
}

/* USER CODE BEGIN 1 */


static void Write_4567()
{
	if(HAL_GPIO_ReadPin(DOUT0_GPIO_Port, DOUT0_Pin) || HAL_GPIO_ReadPin(DIN2_GPIO_Port, DIN2_Pin))
	{
		HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, SET);
	}
	else
	{
		HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, RESET);
	}

	if(HAL_GPIO_ReadPin(DOUT1_GPIO_Port, DOUT1_Pin) || HAL_GPIO_ReadPin(DIN3_GPIO_Port, DIN3_Pin))
	{
		HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, SET);
	}
	else
	{
		HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, RESET);
	}

	if(HAL_GPIO_ReadPin(DOUT2_GPIO_Port, DOUT2_Pin) || HAL_GPIO_ReadPin(DIN4_GPIO_Port, DIN4_Pin))
	{
		HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, SET);
	}
	else
	{
		HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, RESET);
	}

	if(HAL_GPIO_ReadPin(DOUT3_GPIO_Port, DOUT3_Pin) || HAL_GPIO_ReadPin(DIN5_GPIO_Port, DIN5_Pin))
	{
		HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, SET);
	}
	else
	{
		HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, RESET);
	}
}

static uint32_t GetBreakTime()
{
#define MIN 0
#define MAX 50

	  float m = (MAX - MIN) / (4000. - 100.);
	  float y_0 = -100. *m;

	  uint32_t AdcValue = adcData[0];
	  if(AdcValue < 100)
  	  {
		  AdcValue = 100;
  	  }
	  else if(AdcValue > 4000)
	  {
		  AdcValue = 4000;
	  }

	  return (uint32_t) AdcValue*m + y_0;
}

static void turn_100V_on(uint32_t output)
{
	switch(output)
	{
	case 0:
			  HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, SET);
			  HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, SET);
		break;
	case 1:
			  HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, SET);
			  HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, SET);
		break;
	case 2:
			  HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, SET);
			  HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, SET);
		break;
	case 3:
			  HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, SET);
			  HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, SET);
		break;
	default:
		asm("bkpt");
	}
}

static void turn_24V_on(uint32_t output)
{
	switch(output)
	{
	case 0:
		  HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, SET);
	      HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, RESET);
		break;
	case 1:
		  HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, SET);
		  HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, RESET);
		break;
	case 2:
	      HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, SET);
		  HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, RESET);
		break;
	case 3:
		  HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, SET);
		  HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, RESET);
		break;
	default:
		asm("bkpt");
	}
}

static void turn_off(uint32_t output)
{
	switch(output)
	{
	case 0:
		  HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, RESET);
	      HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, RESET);
		break;
	case 1:
		  HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, RESET);
		  HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, RESET);
		break;
	case 2:
	      HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, RESET);
		  HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, RESET);
		break;
	case 3:
		  HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, RESET);
		  HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, RESET);
		break;
	default:
		asm("bkpt");
	}
}

/* USER CODE END 1 */
