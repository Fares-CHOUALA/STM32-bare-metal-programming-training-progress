# STM32 UART – Sending Messages to a PC Terminal Using printf()

## Overview

This project demonstrates how to configure and use the USART2 peripheral of the STM32F446RE microcontroller to transmit text messages to a PC terminal.

The UART communication is implemented using direct register-level programming, without relying on STM32 HAL drivers.

A custom `__io_putchar()` function redirects the standard C `printf()` output to the UART transmitter, making it possible to display formatted messages directly in a serial terminal.

The program continuously sends a message through USART2.

## Hardware and Software

- **Board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **UART Peripheral:** USART2
- **TX Pin:** PA2 (Alternate Function AF7)
- **Baud Rate:** 115200
- **Data Format:** 8-bit data, default parity and stop-bit configuration
- **Terminal:** RealTerm
- **IDE:** STM32CubeIDE
- **Language:** Embedded C

## Implementation

### 1. Configuring the UART GPIO pin

```c
RCC->AHB1ENR |= GPIOAEN;

GPIOA->MODER |= (1U << 5);
GPIOA->MODER &= ~(1U << 4);

GPIOA->AFR[0] |= 0x00000700;
```

Enables the GPIOA clock and configures PA2 in Alternate Function mode.

Alternate