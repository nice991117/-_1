#ifndef _ADC_H
#define _ADC_H

#include <stdint.h>












void adc_init(void);
void adc_disable(void);
uint16_t GetADCValue(uint32_t ADC_Channel);
uint16_t Adc_CalBatRef(void);




#endif




