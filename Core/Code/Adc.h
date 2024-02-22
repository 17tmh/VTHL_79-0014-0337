#ifndef CODE_ADC_H_
#define CODE_ADC_H_

#include <stdint.h>
#include <stdbool.h>

void     Adc_Init();
void     Adc_Run();
uint32_t Adc_GetAin0();
uint32_t Adc_GetAin1();
uint32_t Adc_GetAin2();
bool Adc_Ain0IsNew();
bool Adc_Ain1IsNew();
bool Adc_Ain2IsNew();

#endif /* CODE_ADC_H_ */
