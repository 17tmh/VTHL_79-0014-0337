#ifndef OVERUNDERFLOW_H_
#define OVERUNDERFLOW_H_

#include <stdint.h>

typedef enum ou_detection_result_t_tag
{
    OU_DETECT_NONE,
    OU_DETECT_OVERFLOW,
    OU_DETECT_UNDERFLOW,
} ou_detection_result_t;

ou_detection_result_t OU_Detect(uint32_t maxValue, uint32_t oldValue, uint32_t newValue);
int32_t               GetCorrectedDiff(uint32_t maxValue, uint32_t oldValue, uint32_t newValue);

#endif /* OVERUNDERFLOW_H_ */