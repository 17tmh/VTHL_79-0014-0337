#include "Hs2TaskHelper.h"
#include "TimerInfo.h"
#include "float_helper.h"
#include <assert.h>
#include "stm32g0xx_hal.h"
#include "Error.h"

static bool IsInitialized;
static bool IsRunning;

static TIM_HandleTypeDef htim14;
static void (*CallbackTask1)();

static void Init_Timer14_Task1_200us();

void Hs2TaskHelper_Init()
{
    if (IsInitialized)
    {
        return;
    }

    Init_Timer14_Task1_200us();
    IsInitialized = true;
}

void Hs2TaskHelper_DeInit()
{
    if (!IsInitialized)
    {
        return;
    }

    if (IsRunning)
    {
        Hs2TaskHelper_Stop();
    }

    HAL_TIM_Base_DeInit(&htim14);
    IsInitialized = false;
}

void Hs2TaskHelper_Start(void (*callback)())
{
    if (IsRunning)
    {
        return;
    }

    IsRunning     = true;
    CallbackTask1 = callback;
    HAL_TIM_Base_Start_IT(&htim14);
}

void Hs2TaskHelper_Stop()
{
    if (!IsRunning)
    {
        return;
    }

    HAL_TIM_Base_Stop_IT(&htim14);
    CallbackTask1 = NULL;
    IsRunning     = false;
}

bool Hs2TaskHelper_IsInitialized()
{
    return IsInitialized;
}

bool Hs2TaskHelper_IsRunning()
{
    return IsRunning;
}

void TIM14_IRQHandler()
{
    /* Execute TASK 1 */
    assert(CallbackTask1 != NULL);
    CallbackTask1();

    /* Clear update interrupt flag. */
    HAL_TIM_IRQHandler(&htim14);
}

static void Init_Timer14_Task1_200us()
{
    /* USER CODE BEGIN TIM14_Init 0 */

    /* USER CODE END TIM14_Init 0 */

    /* USER CODE BEGIN TIM14_Init 1 */

    /* USER CODE END TIM14_Init 1 */
    htim14.Instance               = TIM14;
    htim14.Init.Prescaler         = 63;
    htim14.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim14.Init.Period            = 199;
    htim14.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN TIM14_Init 2 */

    float tickFreq_MHz;
    float tickTime_us;
    float overflowFreq_MHz;
    float overflowTime_us;

    GetTimerInfo(MHZ_AND_US, htim14.Init.Prescaler, htim14.Init.Period, &tickFreq_MHz, &tickTime_us,
                 &overflowFreq_MHz, &overflowTime_us);

    float epsilon = 1.0e-05f;
    assert(FloatsAreClose(tickFreq_MHz, 1.0, epsilon));
    assert(FloatsAreClose(tickTime_us, 1.0, epsilon));
    assert(FloatsAreClose(overflowFreq_MHz, 5. * 1e-3, epsilon));
    assert(FloatsAreClose(overflowTime_us, 200., epsilon));
    UNUSED(epsilon);

    /* USER CODE END TIM14_Init 2 */
}

/**
 * @brief TIM_Base MSP Initialization
 * This function configures the hardware resources used in this example
 * @param htim_base: TIM_Base handle pointer
 * @retval None
 */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* htim_base)
{
    if (htim_base->Instance == TIM14)
    {
        /* USER CODE BEGIN TIM14_MspInit 0 */

        /* USER CODE END TIM14_MspInit 0 */
        /* Peripheral clock enable */
        __HAL_RCC_TIM14_CLK_ENABLE();
        /* TIM14 interrupt Init */
        HAL_NVIC_SetPriority(TIM14_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(TIM14_IRQn);
        /* USER CODE BEGIN TIM14_MspInit 1 */

        /* USER CODE END TIM14_MspInit 1 */
    }
}

/**
 * @brief TIM_Base MSP De-Initialization
 * This function freeze the hardware resources used in this example
 * @param htim_base: TIM_Base handle pointer
 * @retval None
 */
void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* htim_base)
{
    if (htim_base->Instance == TIM14)
    {
        /* USER CODE BEGIN TIM14_MspDeInit 0 */

        /* USER CODE END TIM14_MspDeInit 0 */
        /* Peripheral clock disable */
        __HAL_RCC_TIM14_CLK_DISABLE();

        /* TIM14 interrupt DeInit */
        HAL_NVIC_DisableIRQ(TIM14_IRQn);
        /* USER CODE BEGIN TIM14_MspDeInit 1 */

        /* USER CODE END TIM14_MspDeInit 1 */
    }
}
