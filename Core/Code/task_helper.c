#include "task_helper.h"
#include "TimerInfo.h"
#include "float_helper.h"
#include <assert.h>
#include "stm32g0xx_hal.h"
#include "main.h"

static TIM_HandleTypeDef htim14;
static void (*CallbackTask1)();

static void Init_Timer14_Task1_200us();

void InitTaskHelper()
{
    Init_Timer14_Task1_200us();
}

void StartTask1(void (*callback)())
{
    CallbackTask1 = callback;
    HAL_TIM_Base_Start_IT(&htim14);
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

    /* USER CODE END TIM14_Init 2 */
}
