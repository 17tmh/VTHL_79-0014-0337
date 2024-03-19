#include "Stopwatches.h"
#include "stopwatch_helper.h"

static stopwatch_t StopwatchFine1;
static stopwatch_t StopwatchCoarse1;

void Stopwatches_Init()
{
    InitStopWatchHelper();
}

void Stopwatches_Fine1_Start()
{
    StopwatchFineStart(&StopwatchFine1);
}

void Stopwatches_Fine1_Stop()
{
    StopwatchFineStop(&StopwatchFine1);
}

void Stopwatches_Fine1_Reset()
{
    StopwatchFineReset(&StopwatchFine1);
}

void Stopwatches_Coarse1_Start()
{
    StopwatchCoarseStart(&StopwatchCoarse1);
}

void Stopwatches_Coarse1_Stop()
{
    StopwatchCoarseStop(&StopwatchCoarse1);
}

void Stopwatches_Coarse1_Reset()
{
    StopwatchCoarseReset(&StopwatchCoarse1);
}
