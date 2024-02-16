#ifndef CODE_ADC_H_
#define CODE_ADC_H_

#include <stdint.h>

extern uint32_t adcData[3];

void adc_init();

void adc_calibrate();

void adc0();
void adc1();
void adc2();

#endif /* CODE_ADC_H_ */
