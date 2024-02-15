#include "OverUnderFlow.h"
#include <assert.h>
#include <stdbool.h>

static uint32_t GetSteps(uint32_t maxValue);
static uint32_t GetAbsInPositivDirection(uint32_t maxValue, uint32_t from, uint32_t to);
static uint32_t GetAbsInNegativeDirection(uint32_t maxValue, uint32_t from, uint32_t to);
static bool     AbsInNegativeDirectionIsShorter(uint32_t maxValue, uint32_t oldValue,
                                                uint32_t newValue);
static bool     AbsInPositiveDirectionIsShorter(uint32_t maxValue, uint32_t oldValue,
                                                uint32_t newValue);

int32_t GetCorrectedDiff(uint32_t maxValue, uint32_t oldValue, uint32_t newValue)
{
    assert(oldValue <= maxValue);
    assert(oldValue <= maxValue);

    int32_t               diff            = newValue - oldValue;
    ou_detection_result_t detectionResult = OU_Detect(maxValue, oldValue, newValue);
    switch (detectionResult)
    {
    case OU_DETECT_UNDERFLOW:
        return diff - GetSteps(maxValue);
    case OU_DETECT_OVERFLOW:
        return diff + GetSteps(maxValue);
    default:
        assert(detectionResult == OU_DETECT_NONE);
        return diff;
    }
}

ou_detection_result_t OU_Detect(uint32_t maxValue, uint32_t oldValue, uint32_t newValue)
{
    assert(oldValue <= maxValue);
    assert(oldValue <= maxValue);

    int32_t diff = newValue - oldValue;
    if (diff > 0)
    {
        if (AbsInNegativeDirectionIsShorter(maxValue, oldValue, newValue))
            return OU_DETECT_UNDERFLOW;
    }
    else if (diff < 0)
    {
        if (AbsInPositiveDirectionIsShorter(maxValue, oldValue, newValue))
            return OU_DETECT_OVERFLOW;
    }

    return OU_DETECT_NONE;
}

__attribute__((always_inline)) static inline uint32_t GetSteps(uint32_t maxValue)
{
    return maxValue + 1;
}

__attribute__((always_inline)) static inline uint32_t
GetAbsInPositivDirection(uint32_t maxValue, uint32_t from, uint32_t to)
{
    if (to >= from)
        return to - from;
    else
        return GetSteps(maxValue) - (from - to);
}

__attribute__((always_inline)) static inline uint32_t
GetAbsInNegativeDirection(uint32_t maxValue, uint32_t from, uint32_t to)
{
    if (to >= from)
        return GetSteps(maxValue) - (to - from);
    else
        return from - to;
}

__attribute__((always_inline)) static inline bool
AbsInNegativeDirectionIsShorter(uint32_t maxValue, uint32_t oldValue, uint32_t newValue)
{
    return GetAbsInNegativeDirection(maxValue, oldValue, newValue) <
           GetAbsInPositivDirection(maxValue, oldValue, newValue);
}

__attribute__((always_inline)) static inline bool
AbsInPositiveDirectionIsShorter(uint32_t maxValue, uint32_t oldValue, uint32_t newValue)
{
    return GetAbsInPositivDirection(maxValue, oldValue, newValue) <
           GetAbsInNegativeDirection(maxValue, oldValue, newValue);
}