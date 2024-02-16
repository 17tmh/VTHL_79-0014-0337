#include "TimerInfo.h"
#include <assert.h>
#include "stm32g0xx_hal.h"

void GetTimerInfo(Units_t units, uint32_t prescaler, uint32_t period, float* tickFreq,
                  float* tickTime, float* overflowFreq, float* overflowTime)
{
    float busFreq = 1.0;

    if (units == MHZ_AND_US)
    {
        busFreq *= 1.0e-6;
    }
    else
    {
        assert(units == KHZ_AND_MS);
        busFreq *= 1.0e-3;
    }

    busFreq *= HAL_RCC_GetPCLK1Freq();

    *tickFreq     = busFreq / (prescaler + 1);
    *tickTime     = 1. / *tickFreq;
    *overflowFreq = *tickFreq / (period + 1);
    *overflowTime = 1. / *overflowFreq;
}
