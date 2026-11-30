#include "stm32f4xx.h"
#include <stdint.h>

#ifndef ADC_H_
#define ADC_H_

void PA1_ADC1_init (void);
void Start_Conversion (void);
uint32_t ADC_Read (void);

#endif /* ADC_H_ */
