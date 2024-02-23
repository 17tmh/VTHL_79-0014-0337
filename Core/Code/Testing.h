#ifndef TESTING_H_
#define TESTING_H_

#include "stopwatch.h"

void Testing_Init();

void Testing_StartStopwatchFine1();
void Testing_StopStopwatchFine1();
void Testing_ResetStopwatchFine1();
void Testing_StartStopwatchCoarse1();
void Testing_StopStopwatchCoarse1();
void Testing_ResetStopwatchCoarse1();

void Testing_Pin0_Set();
void Testing_Pin0_Reset();
void Testing_Pin0_Toggle();

void Testing_Pin1_On();
void Testing_Pin1_Off();
void Testing_Pin1_Toggle();

#endif /* TESTING_H_ */
