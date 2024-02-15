#include "stopwatch.h"
#include "stopwatch_helper.h"
#include <assert.h>

#define STOPWATCH_T_OBJDIRVECTORENTRIES 6
uint8_t stopwatch_t_objdirvectorentries = STOPWATCH_T_OBJDIRVECTORENTRIES;

__attribute__((always_inline)) static inline void StopwatchReset(stopwatch_t* me,
                                                                 uint32_t     timerReloadValue);
__attribute__((always_inline)) static inline void
StopwatchStart(stopwatch_t* me, uint32_t timerCounterReg, uint32_t timerReloadValue);
__attribute__((always_inline)) static inline void
StopwatchStop(stopwatch_t* me, uint32_t timerCounterReg, uint32_t timerReloadValue);

void StopwatchFineReset(stopwatch_t* me)
{
    assert(me != NULL);
    StopwatchReset(me, GetStopwatchFineReloadValue());
}

void StopwatchFineStart(stopwatch_t* me)
{
    assert(me != NULL);
    StopwatchStart(me, GetStopwatchFineCounterReg(), GetStopwatchFineReloadValue());
}

void StopwatchFineStop(stopwatch_t* me)
{
    assert(me != NULL);
    StopwatchStop(me, GetStopwatchFineCounterReg(), GetStopwatchFineReloadValue());
}

void StopwatchCoarseReset(stopwatch_t* me)
{
    assert(me != NULL);
    StopwatchReset(me, GetStopwatchCoarseReloadValue());
}

void StopwatchCoarseStart(stopwatch_t* me)
{
    assert(me != NULL);
    StopwatchStart(me, GetStopwatchCoarseCounterReg(), GetStopwatchCoarseReloadValue());
}

void StopwatchCoarseStop(stopwatch_t* me)
{
    assert(me != NULL);
    StopwatchStop(me, GetStopwatchCoarseCounterReg(), GetStopwatchCoarseReloadValue());
}

static void StopwatchReset(stopwatch_t* me, uint32_t timerReloadValue)
{
    me->roundMin         = timerReloadValue;
    me->roundMax         = 0;
    me->periodMin        = timerReloadValue;
    me->periodMax        = 0;
    me->isFirstStartCall = true;
}

__attribute__((always_inline)) static inline void
StopwatchStart(stopwatch_t* me, uint32_t timerCounterReg, uint32_t timerReloadValue)
{
    me->counterStartOld = me->counterStart;
    me->counterStart    = timerCounterReg;

    if (me->counterStart >= me->counterStartOld)
    {
        // Attention: The equality case is handled here, but that's just interpretation.
        me->periodLatest = me->counterStart - me->counterStartOld;
    }
    else
    {
        me->periodLatest = (me->counterStart + timerReloadValue + 1) - me->counterStartOld;
    }

    assert(me->periodLatest <= timerReloadValue);

    if (me->isFirstStartCall)
    {
        // Don't set max value on first call since counterStartOld is not initialized yet.
        me->isFirstStartCall = false;
    }
    else
    {
        if (me->periodLatest < me->periodMin)
        {
            me->periodMin = me->periodLatest;
        }
        if (me->periodLatest > me->periodMax)
        {
            me->periodMax = me->periodLatest;
        }
    }
}

__attribute__((always_inline)) static inline void
StopwatchStop(stopwatch_t* me, uint32_t timerCounterReg, uint32_t timerReloadValue)
{
    uint32_t counterStop;
    counterStop = timerCounterReg;

    if (counterStop >= me->counterStart)
    {
        // Attention: The equality case is handled here, but that's just interpretation.
        me->roundLatest = counterStop - me->counterStart;
    }
    else
    {
        me->roundLatest = (counterStop + timerReloadValue + 1) - me->counterStart;
    }

    assert(me->roundLatest <= timerReloadValue);

    if (me->roundLatest < me->roundMin)
    {
        me->roundMin = me->roundLatest;
    }
    if (me->roundLatest > me->roundMax)
    {
        me->roundMax = me->roundLatest;
    }
}
