#include "stopwatch_helper.h"
#include "TimerInfo.h"
#include "float_helper.h"
#include <assert.h>

TIM_HandleTypeDef htim16;
TIM_HandleTypeDef htim17;

static void Init_Timer16_StopwatchCoarse();
static void Init_Timer17_StopwatchFine();

void InitStopWatchHelper()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        Init_Timer16_StopwatchCoarse();
        Init_Timer17_StopwatchFine();
        IsInitialized = true;
    }
}

/*
 * Configure Timer TIM16.
 * No interrupt routine required, only the counter register is queried.
 */
static void Init_Timer16_StopwatchCoarse()
{
    __TIM16_CLK_ENABLE();

    htim16.Instance           = TIM16;
    htim16.Init.Period        = 49999;
    htim16.Init.Prescaler     = 6399;
    htim16.Init.ClockDivision = 0;
    htim16.Init.CounterMode   = TIM_COUNTERMODE_UP;
    HAL_TIM_Base_Init(&htim16);

    __HAL_TIM_ENABLE(&htim16);

    float tickFreq_MHz;
    float tickTime_us;
    float overflowFreq_MHz;
    float overflowTime_us;

    GetTimerInfo(MHZ_AND_US, htim16.Init.Prescaler, htim16.Init.Period, &tickFreq_MHz, &tickTime_us,
                 &overflowFreq_MHz, &overflowTime_us);

    float epsilon = 1.0e-05f;
    assert(FloatsAreClose(tickFreq_MHz, 0.01, epsilon));
    assert(FloatsAreClose(tickTime_us, 100., epsilon));
    assert(FloatsAreClose(overflowFreq_MHz, 0.2 * 1e-6, epsilon));
    assert(FloatsAreClose(overflowTime_us, 5000000, epsilon));
    UNUSED(epsilon);
}

/*
 * Configure Timer TIM17.
 * No interrupt routine is required, only the counter register is queried.
 */
static void Init_Timer17_StopwatchFine()
{
    __TIM17_CLK_ENABLE();

    htim17.Instance           = TIM17;
    htim17.Init.Period        = 49999;
    htim17.Init.Prescaler     = 63;
    htim17.Init.ClockDivision = 0;
    htim17.Init.CounterMode   = TIM_COUNTERMODE_UP;
    HAL_TIM_Base_Init(&htim17);

    __HAL_TIM_ENABLE(&htim17);

    float tickFreq_MHz;
    float tickTime_us;
    float overflowFreq_MHz;
    float overflowTime_us;
    GetTimerInfo(MHZ_AND_US, htim17.Init.Prescaler, htim17.Init.Period, &tickFreq_MHz, &tickTime_us,
                 &overflowFreq_MHz, &overflowTime_us);

    float epsilon = 1.0e-05f;
    assert(FloatsAreClose(tickFreq_MHz, 1., epsilon));
    assert(FloatsAreClose(tickTime_us, 1., epsilon));
    assert(FloatsAreClose(overflowFreq_MHz, 20 * 1e-6, epsilon));
    assert(FloatsAreClose(overflowTime_us, 50000, epsilon));
    UNUSED(epsilon);
}
