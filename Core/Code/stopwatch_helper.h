/*
 *  Initialize timers/counters and supply access to their registers for the "stopwatch" module.
 *  Use always-inline-static functions to avoid CPU overhead by function calls.
 */

#ifndef STOPWATCH_HELPER_H_
#define STOPWATCH_HELPER_H_

#include <inttypes.h>
#include "stm32g0xx_hal.h"

extern TIM_HandleTypeDef htim16;
extern TIM_HandleTypeDef htim17;

void InitStopWatchHelper();

__attribute__((always_inline)) static inline uint32_t GetStopwatchFineReloadValue()
{
    return htim17.Init.Period;
}

__attribute__((always_inline)) static inline uint32_t GetStopwatchFineCounterReg()
{
    return htim17.Instance->CNT;
}

__attribute__((always_inline)) static inline uint32_t GetStopwatchCoarseReloadValue()
{
    return htim16.Init.Period;
}

__attribute__((always_inline)) static inline uint32_t GetStopwatchCoarseCounterReg()
{
    return htim16.Instance->CNT;
}

#endif /* STOPWATCH_HELPER_H_ */
