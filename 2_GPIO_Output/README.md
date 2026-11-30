# STM32 GPIO – LED Toggle Using CMSIS Header

## Overview

This project demonstrates how to configure and control a GPIO pin on the STM32F446RE microcontroller using the STM32 device header file (`stm32f4xx.h`).

Unlike the previous exercises, where peripheral addresses and register structures were manually defined, this implementation uses the register definitions provided by STMicroelectronics.

The onboard LED (LD2) connected to GPIOA pin PA5 is configured as an output and toggled continuously.

## Hardware

- **Board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **LED:** Onboard LD2
- **GPIO Pin:** PA5
- **IDE:** STM32CubeIDE
- **Language:** Embedded C

## Implementation

### 1. Using the STM32 device header

```c
#include "stm32f4xx.h"
```

This header provides predefined peripheral structures and addresses, allowing direct access to hardware registers through expressions such as `RCC->AHB1ENR` and `GPIOA->MODER`.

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

### 4. Toggling the LED

```c
GPIOA->ODR ^= LED_PIN;
```

Uses the XOR operation to invert the state of PA5 on each iteration:

- If the LED is OFF, it turns ON.
- If the LED is ON, it turns OFF.

A software delay loop is used to make the blinking visible.

## Key Concepts Learned

- Using STM32 CMSIS device headers.
- Accessing peripheral registers through predefined C structures.
- RCC peripheral clock configuration.
- GPIO output configuration using MODER.
- GPIO output control using ODR.
- Bitwise operations (`|=`, `&=`, `^=`).
- Embedded C register-level programming.

## Learning Objectives

Understand how STM32 peripheral registers can be accessed using the device header provided by ST, while maintaining direct control over the hardware at register level.

## Acknowledgements

This exercise is part of the Udemy course **Embedded Systems Bare-Metal Programming Ground Up™ (STM32)** by Israel Gbati (BHM Engineering Academy).

The implementation and practical experiments are part of my personal learning journey.