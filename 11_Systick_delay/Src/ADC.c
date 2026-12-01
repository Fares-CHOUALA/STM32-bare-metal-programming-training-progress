
#include <ADC.h>
#define ADC1EN		(1U<<8)
#define GPIOAEN		(1U<<0)
#define ADC_CH1		(1U<<0)
#define ADC_SEQ_LEN_1		0x00
#define AD_ON		(1U<<0)
#define SWSTART		(1U<<30) //Start conversion
#define EOC		(1U<<1) //This bit in Status Register (SR) is set when the conversion is complete
#define CONT		(1U<<1)






void PA1_ADC1_init (void) {

	// 1- Configuring the GPIOA (Because PA1 is the pin for the channel 1 of the ADC1)

	//Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;
	//Set PA1 to analog mode
	GPIOA->MODER |= (1U<<3);
	GPIOA->MODER |= (1U<<2);



	//2- Configure the ADC peripheral

	//Enable clock access to ADC1
	RCC->APB2ENR |= ADC1EN;



	//3-Configuring ADC parameters

	//Conversion sequence start (from reference manual, search for sequence register 3 -SQR3-)
	ADC1->SQR3 = ADC_CH1;
	//Conversion sequence length
	ADC1->SQR1 = ADC_SEQ_LEN_1;
	//Enable ADC module
	ADC1->CR2 |= AD_ON;
}


void Start_Conversion (void) {
	//Enable continuous conversion
	ADC1->CR2 |= CONT;
	//Start ADC conversion
	ADC1->CR2 |= SWSTART;
}

uint32_t ADC_Read (void) {
	//Wait for the conversion to be complete
	while(!(ADC1->SR & EOC)) {}
	//Read converted result
	return (ADC1->DR);
}
