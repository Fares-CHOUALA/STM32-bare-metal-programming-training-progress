#include <stdint.h>
#include <stdio.h>
#include "UART.h"
#include "Systick.h"

#define GPIOAEN		(1U<<0)
#define GPIOA_5		(1<<5)
#define LED_ON		GPIOA_5

int main(void) {

	UART2_TX_init();

	RCC->AHB1ENR |=	GPIOAEN;
	GPIOA->MODER |= (1<<10);
	GPIOA->MODER &= ~(1<<11);



	while(1) {

		GPIOA->ODR |= LED_ON;
		printf("LED on for 2 seconds\n\r"  );
		systickDelayMs(2000);

		GPIOA->ODR &=~ LED_ON;
		printf("LED off for 0.5 seconds\n\r"  );
		systickDelayMs(500);

	}
}


