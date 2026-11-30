#include "stm32f4xx.h"


#define GPIOCEN	(1U<<2)
#define GPIOAEN	(1U<<0)

#define PIN5	(1U<<5)
#define LED_PIN	PIN5

#define PIN13	(1U<<13)
#define BTN_PIN	PIN13



#define PIN21	(1U<<21)
#define LED_PIN_OFF	PIN21



int main(void) {
	RCC->AHB1ENR |= GPIOCEN;
	GPIOC->MODER &=~ (1U<<26);
	GPIOC->MODER &=~ (1U<<27);

	RCC->AHB1ENR |= GPIOAEN;
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &=~ (1U<<11);

	while(1) {
		if (!(GPIOC->IDR &= BTN_PIN)) {
		GPIOA->BSRR = LED_PIN;  //Led ON
		}
		else {
		GPIOA->BSRR = LED_PIN_OFF;  //Led OFF
		}

	}
}
