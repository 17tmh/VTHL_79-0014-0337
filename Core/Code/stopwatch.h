/*
 * Use the type stopwatch_t to measure times in your code using a timer/counter.
 *
 * 1. "round" = time between Start() and Stop()
 * 2. "period" = time between Start() and the previous Start()
 *
 * - roundLatest/periodLatest gives the last measured value
 * - roundMin/periodMin gives the shortest measured value
 * - roundMax/periodMax gives the longest measured value
 *
 * The module provides for the use of two different timers/counters:
 * 1. Fine
 *    - StopwatchFineStart / StopwatchFineStop / StopwatchFineReset
 *    - Timer-Tick: 1us
 *    - Maximum timespan: 50ms
 * 2. Coarse
 *    - StopwatchCoarseStart / StopwatchCoarseStop / StopwatchCoarseReset
 *    - Timer-Tick: 100us = 0.1ms
 *    - Maximum timespan: 5000ms = 5s
 *
 * You have to supply access to the timers/counters via "stopwatch_helper.h" which is included by
 * "stopwatch.c".
 */

#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <stdint.h>
#include <stdbool.h>

typedef struct stopwatch_t_tag
{
    /* Public results for a stopwatch instance. */
    uint32_t roundLatest;
    uint32_t roundMin;
    uint32_t roundMax;
    uint32_t periodLatest;
    uint32_t periodMin;
    uint32_t periodMax;
    /* For internal use only. */
    uint32_t counterStart;
    uint32_t counterStartOld;
    bool     isFirstStartCall;
} stopwatch_t;

extern uint8_t stopwatch_t_objdirvectorentries;

/* Timer-Tick = 1us, Maximum timespan = 50ms */
void StopwatchFineReset(stopwatch_t* me);
void StopwatchFineStart(stopwatch_t* me);
void StopwatchFineStop(stopwatch_t* me);

/* Timer-Tick = 100us = 0.1ms, Maximum timespan = 5000ms = 5s */
void StopwatchCoarseReset(stopwatch_t* me);
void StopwatchCoarseStart(stopwatch_t* me);
void StopwatchCoarseStop(stopwatch_t* me);

#endif /* STOPWATCH_H */
