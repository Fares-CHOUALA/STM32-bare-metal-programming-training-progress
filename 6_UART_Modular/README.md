# STM32 UART – Modular Driver Implementation

## Overview

This project demonstrates how to implement UART2 communication on the STM32F446RE using a modular software architecture.

Building on the previous UART transmission exercise, the code is now organized into three separate files:

- `main.c`: Contains the main application logic.
- `UART.c`: Implements the UART2 initialization and transmission functions.
- `UART.h`: Declares the UART driver functions and provides the interface between source files.

The program initializes USART2 and continuously sends text messages to a PC serial terminal using the standard C `printf()` function.

UART transmission is implemented through direct register-level programming, without using STM32 HAL drivers.

## Hardware and Software

- **Board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **UART Peripheral:** USART2
- **TX Pin:** PA2 (Alternate Function AF7)
- **Baud Rate:** 115200
- **Terminal:** RealTerm
- **IDE:** STM32CubeIDE
- **Language:** Embedded C

## Project Structure

```text
7_UART_Modular/
│
├── Inc/
│   └── UART.h
│
├── Src/
│   ├── main.c
│   └── UART.c
│
└── README.md
```

*The exact folder structure may depend on the STM32CubeIDE project configuration.*

## Implementation

### 1. Modular code organization

The UART driver is separated from the main application.

This approach provides:

- **Code reusability:** The UART driver can be reused in other projects.
