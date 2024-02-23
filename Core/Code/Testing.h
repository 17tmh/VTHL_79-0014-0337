#ifndef TESTING_H_
#define TESTING_H_

#include "stopwatch.h"

void Testing_Init();

void test_StartStopwatchFine1();
void test_StopStopwatchFine1();
void test_ResetStopwatchFine1();
void test_StartStopwatchCoarse1();
void test_StopStopwatchCoarse1();
void test_ResetStopwatchCoarse1();

void test_pin0_on();
void test_pin0_off();
void test_pin0_toggle();

void test_pin1_on();
void test_pin1_off();
void test_pin1_toggle();

#endif /* TESTING_H_ */
