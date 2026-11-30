#include <stdint.h>
#include<stdio.h>
#include "stm32f4xx.h"
#include "UART.h"


#define GPIOAEN		(1U<<0)
#define PA5			(1U<<5)
#define LED_PIN		PA5



char key;

int main(void) {

	//1-Enable Clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;
	//Set PA5 to output pin
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &=~ (1U<<11);
	//2-Initialise Rx and Tx
	UART2_RXTX_init();

	while(1) {
		key = uart2_read();
		uart2_write(key);
		if (key == 'Y') {
			GPIOA->ODR = LED_PIN;
		}
		else GPIOA->ODR &=~ LED_PIN;

	}
}


