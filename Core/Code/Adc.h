#ifndef CODE_ADC_H_
#define CODE_ADC_H_

#include <stdint.h>
#include <stdbool.h>

void     adc_init();
void     adc_run();
uint32_t adc_get_ain0();
uint32_t adc_get_ain1();
uint32_t adc_get_ain2();
bool adc_ain0_isNew();
bool adc_ain1_isNew();
bool adc_ain2_isNew();

#endif /* CODE_ADC_H_ */
