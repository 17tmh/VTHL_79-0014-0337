#ifndef CODE_ADC_H_
#define CODE_ADC_H_

#include <stdint.h>

void     adc_init();
void     adc_calibrate();
void     adc_run();
uint32_t adc_get_ain0();
uint32_t adc_get_ain1();
uint32_t adc_get_ain2();

#endif /* CODE_ADC_H_ */
