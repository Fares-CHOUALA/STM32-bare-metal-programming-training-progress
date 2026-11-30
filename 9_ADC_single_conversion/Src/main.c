#include <stdint.h>
#include<stdio.h>
#include "stm32f4xx.h"
#include "ADC.h"
#include "UART.h"

uint32_t Sensor_Value;

int main(void) {

	UART2_TX_init();
	PA1_ADC1_init ();

	while(1) {
		Start_Conversion();
		Sensor_Value = ADC_Read ();
		printf("Sensor value is : %d \n\r", (int)Sensor_Value );

	}
}


