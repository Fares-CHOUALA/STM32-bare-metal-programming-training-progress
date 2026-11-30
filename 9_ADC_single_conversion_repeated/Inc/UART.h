
#ifndef UART_H_
#define UART_H_
#include <stdint.h>
#include "stm32f4xx.h"

void UART2_TX_init (void);
char uart2_read (void);
void UART2_RXTX_init (void);
void uart2_write (int ch);



#endif /* UART_H_ */
