# STM32 GPIO – LED Control Using the BSRR Register

## Overview

This project demonstrates how to control an STM32 GPIO output using the **Bit Set/Reset Register (BSRR)**.

Building on the previous GPIO exercises, this implementation uses the BSRR register to explicitly set and reset the output state of GPIOA pin PA5.

The onboard LED (LD2) connected to PA5 is turned ON and OFF repeatedly using direct register access.

## Hardware

- **Board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **LED:** Onboard LD2
- **GPIO Pin:** PA5
- **IDE:** STM32CubeIDE
- **Language:** Embedded C

## Implementation

### 1. Including the STM32 device header

```c
#include "stm32f4xx.h"
```

Provides predefined peripheral addresses and register structures, allowing direct access to STM32 hardware registers.

### 2. Enabling the GPIOA clock

```c
#define GPIOAEN (1U << 0)

RCC->AHB1ENR |= GPIOAEN;
```

Enables the GPIOA peripheral clock through the RCC AHB1 peripheral clock enable register.

### 3. Configuring PA5 as an output

```c
GPIOA->MODER |= (1U << 10);
GPIOA->MODER &= ~(1U << 11);
```

Configures the two MODER bits corresponding to PA5:

- MODER5[1] = 0
- MODER5[0] = 1

This selects General Purpose Output mode.

### 4. Turning the LED ON using BSRR

```c
#define LED_PIN (1U << 5)

GPIOA->BSRR = LED_PIN;
```

Writing a `1` to bit 5 of BSRR sets GPIOA pin PA5 HIGH, turning the LED ON.

### 5. Turning the LED OFF using BSRR

```c
#define LED_PIN_OFF (1U << 21)

GPIOA->BSRR = LED_PIN_OFF;
```

The upper 16 bits of BSRR are used to reset GPIO pins.

Bit 21 corresponds to the reset bit for pin PA5 (21 = 16 + 5). Writing a `1` to this bit resets PA5 to LOW, turning the LED OFF.

### 6. LED blinking sequence

The main loop alternates between:

1. Setting PA5 HIGH using BSRR.
2. Waiting through a software delay loop.
3. Resetting PA5 LOW using BSRR.
4. Waiting again before repeating the sequence.

## Why Use BSRR Instead of ODR?

The BSRR register provides a direct way to set or reset individual GPIO pins without performing a read-modify-write operation on ODR.

| ODR | BSRR |
|---|---|
| Can toggle a pin using XOR | Explicitly sets or resets a pin |
| Often requires read-modify-write operations | Write-only set/reset commands |
| Useful for reading or controlling output state | Useful for atomic GPIO bit manipulation |

BSRR is particularly useful when modifying individual GPIO pins, especially when multiple pins may be accessed by different parts of a program or interrupt handlers.

## Key Concepts Learned

- STM32 GPIO configuration.
