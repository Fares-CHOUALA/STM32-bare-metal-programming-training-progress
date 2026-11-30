#include <stdint.h>
#include<stdio.h>
#include "stm32f4xx.h"
#include "UART.h"








int main(void) {

	UART2_TX_init();
	while(1) {
		printf("Fares Chouala xD ....\n\r");
	}
}


