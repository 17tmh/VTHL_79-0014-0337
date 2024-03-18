#ifndef RS2ADC_H_
#define RS2ADC_H_

#include <stdint.h>
#include <stdbool.h>

void Hs2Adc_Init();
void Hs2Adc_DeInit();
bool Hs2Adc_IsInitialized();
void Hs2Adc_Update();

uint32_t Hs2Adc_GetAin0();
uint32_t Hs2Adc_GetAin1();
uint32_t Hs2Adc_GetAin2();

bool Hs2Adc_Ain0IsNew();
bool Hs2Adc_Ain1IsNew();
bool Hs2Adc_Ain2IsNew();

#endif /* RS2ADC_H_ */
