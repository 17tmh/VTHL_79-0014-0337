#ifndef TIMERINFO_H_
#define TIMERINFO_H_

#include <inttypes.h>

typedef enum Units_t_tag
{
    MHZ_AND_US,
    KHZ_AND_MS,
} Units_t;

void GetTimerInfo(Units_t units, uint32_t prescaler, uint32_t period, float* tickFreq,
                  float* tickTime, float* overflowFreq, float* overflowTime);

#endif /* TIMERINFO_H_ */
