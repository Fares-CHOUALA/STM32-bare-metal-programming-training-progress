#include<UART.h>
#define GPIOAEN	(1U<<0)
#define USART2EN	(1U<<17)

#define SYS_FREQ	16000000
#define APB1_CLK	SYS_FREQ

#define UART_BAUDRATE	115200

#define CR1_TE		(1U<<3)
#define CR1_UE		(1U<<13)

#define CR1_RE		(1U<<2)


#define SR_TXE		(1U<<7)
#define SR_RXNE		(1U<<5)


static void uart_set_baudrate (USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t Baudrate);
static uint16_t compute_uart_bd(uint32_t PeriphClk, uint32_t Baudrate);
void uart2_write (int ch);

int __io_putchar(int ch) {
	uart2_write(ch);
	return ch;
}

void UART2_RXTX_init (void) {
	//1-Configure UART GPIO pin
	//1-1 Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;
	//1-2 Set PA2 to alternate function mode
	GPIOA->MODER |= (1U<<5);
	GPIOA->MODER &=~ (1U<<4);
	//1-3 Set PA2 alternate function to USART_TX (AF7)
	GPIOA->AFR[0] |=0x00000700;
	GPIOA->AFR[0] &=~ (1U<<11);

//	GPIOA->AFR[0] |= (1U << 8);
//	GPIOA->AFR[0] |= (1U << 9);
//	GPIOA->AFR[0] |= (1U << 10);
//	GPIOA->AFR[0] &= ~(1U << 11);

	//2-Configuring USART module
	//2-1 Enable clock access to USART2
	RCC->APB1ENR |= USART2EN;
	//2-2 Configure UART baud rate
	uart_set_baudrate(USART2, APB1_CLK ,UART_BAUDRATE );
	//2-3 Configure the transfer direction
	USART2->CR1 = CR1_TE;
	//2-4 Enable the UART module
	USART2->CR1 |= CR1_UE;

	//3 Set PA3 to alternate function mode
	GPIOA->MODER |= (1U<<7);
	GPIOA->MODER &=~ (1U<<6);
	//3-1 Set PA3 alternate function to USART_RX (AF7)
	GPIOA->AFR[0] |=0x00007000;
	GPIOA->AFR[0] &=~ (1U<<15);




	//3-2 Configure the transfer direction
	USART2->CR1 |= (CR1_TE | CR1_RE);

}



void UART2_TX_init (void) {
	//1-Configure UART GPIO pin
	//1-1 Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;
	//1-2 Set PA2 to alternate function mode
	GPIOA->MODER |= (1U<<5);
	GPIOA->MODER &=~ (1U<<4);
	//1-3 Set PA2 alternate function to USART_TX (AF7)
	GPIOA->AFR[0] |=0x00000700;
	GPIOA->AFR[0] &=~ (1U<<11);

//	GPIOA->AFR[0] |= (1U << 8);
//	GPIOA->AFR[0] |= (1U << 9);
//	GPIOA->AFR[0] |= (1U << 10);
//	GPIOA->AFR[0] &= ~(1U << 11);

	//2-Configuring USART module
	//2-1 Enable clock access to USART2
	RCC->APB1ENR |= USART2EN;
	//2-2 Configure UART baud rate
	uart_set_baudrate(USART2, APB1_CLK ,UART_BAUDRATE );
	//2-3 Configure the transfer direction
	USART2->CR1 = CR1_TE;
	//2-4 Enable the UART module
	USART2->CR1 |= CR1_UE;
}


char uart2_read (void) {
	//1- Make sure receive data register is not empty
	while (!(USART2->SR & SR_RXNE)){}
	//2- Read from transmit data register
	return USART2->DR;
}

void uart2_write (int ch) {

	//1- Make sure transmit data register is empty
	while (!(USART2->SR & SR_TXE)){}
	//2- Write to transmit data register
	USART2->DR = ch & 0xFF; //Because we only want to transmit 8 bits
	//3-
}

static void uart_set_baudrate (USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t Baudrate) {
	USARTx->BRR = compute_uart_bd(PeriphClk, Baudrate);
}

static uint16_t compute_uart_bd(uint32_t PeriphClk, uint32_t Baudrate) {
	return (PeriphClk + (Baudrate/2)) / Baudrate ;
}
