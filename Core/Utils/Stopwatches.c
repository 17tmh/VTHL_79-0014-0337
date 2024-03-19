#include "Testing.h"
#include "stm32g0xx_hal.h"
#include "stopwatch_helper.h"

static stopwatch_t test_stopwatchFine1;
static stopwatch_t test_stopwatchCoarse1;

void Testing_Init()
{
    InitStopWatchHelper();
}

void Testing_StartStopwatchFine1()
{
    StopwatchFineStart(&test_stopwatchFine1);
}

void Testing_StopStopwatchFine1()
{
    StopwatchFineStop(&test_stopwatchFine1);
}

void Testing_ResetStopwatchFine1()
{
    StopwatchFineReset(&test_stopwatchFine1);
}

void Testing_StartStopwatchCoarse1()
{
    StopwatchCoarseStart(&test_stopwatchCoarse1);
}

void Testing_StopStopwatchCoarse1()
{
    StopwatchCoarseStop(&test_stopwatchCoarse1);
}

void Testing_ResetStopwatchCoarse1()
{
    StopwatchCoarseReset(&test_stopwatchCoarse1);
}
