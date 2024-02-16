#include "adc.h"
#include "stm32g0xx_hal.h"

uint32_t adcData[3];

extern ADC_HandleTypeDef hadc1;

void adc0()
{
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        adcData[0] = HAL_ADC_GetValue(&hadc1);
    }
}

void adc1()
{
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        adcData[1] = HAL_ADC_GetValue(&hadc1);
    }
}

void adc2()
{
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        adcData[2] = HAL_ADC_GetValue(&hadc1);
    }
}
