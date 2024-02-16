#include "default_task.h"

#include "adc.h"
#include "testing.h"
#include <stdbool.h>

void default_task()
{
    /* USER CODE BEGIN TIM14_IRQn 0 */
    static bool firstRun = true;

    if (firstRun)
    {
        test_ResetStopwatchFine1();
        firstRun = false;
    }

    test_pin0_toggle();

    /* USER CODE END TIM14_IRQn 0 */
    //   HAL_TIM_IRQHandler(&htim14);
    /* USER CODE BEGIN TIM14_IRQn 1 */

    test_pin1_toggle();
    test_StartStopwatchFine1();
    adc0();
    adc1();
    adc2();
    test_pin1_toggle();
    test_StopStopwatchFine1();

    /* USER CODE END TIM14_IRQn 1 */
}
