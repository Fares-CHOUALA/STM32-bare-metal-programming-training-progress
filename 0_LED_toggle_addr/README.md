# STM32 GPIO – LED Toggle Using Direct Memory Addresses

## Overview

This project demonstrates how to control an onboard LED on the STM32 Nucleo-F446RE board using **direct memory-mapped register access**.

Instead of relying on STM32 HAL libraries or predefined peripheral structures, the GPIO and RCC registers are accessed directly through their memory addresses.

The objective is to understand the STM32 memory map and how software interacts with hardware peripherals at register level.

## Hardware & Development Environment

- **Development board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **Programming language:** Embedded C
- **IDE:** STM32CubeIDE
- **LED:** LD2 (connected to PA5)

## Implementation

### 1. Identifying the LED Pin

According to the Nucleo-F446RE user manual:

- LED: LD2
- GPIO Port: GPIOA
- GPIO Pin: PA5

### 2. Peripheral Memory Mapping

The project manually defines the base addresses of the main peripheral registers.

| Register / Peripheral | Address |
|---|---|
| Peripheral Base | `0x40000000` |
| AHB1 Base | `0x40020000` |
| GPIOA Base | `0x40020000` |
| RCC Base | `0x40023800` |
| RCC_AHB1ENR | `0x40023830` |
| GPIOA_MODER | `0x40020000` |
| GPIOA_ODR | `0x40020014` |

These addresses are derived from the STM32F446RE datasheet and reference manual.

### 3. Enabling the GPIOA Clock

Before accessing GPIOA, its peripheral clock must be enabled.

The `GPIOAEN` mask sets bit 0 of the `RCC_AHB1ENR` register:

```c
#define GPIOAEN (1U << 0)

RCC_AHB1ENR_BASE |= GPIOAEN;
```

### 4. Configuring PA5 as Output

The GPIOA_MODER register uses two bits to configure each GPIO pin.

For PA5, bits 10 and 11 must be set to `01` to select output mode:

```c
GPIOA_MODER_BASE |= (1U << 10);
GPIOA_MODER_BASE &= ~(1U << 11);
```

### 5. Toggling the LED

The LED is controlled through the GPIOA output data register (ODR).

```c
#define PA5 (1U << 5)
#define LED_PIN PA5

GPIOA_ODR_BASE ^= LED_PIN;
```

The XOR operation toggles bit 5:
- If PA5 is LOW, it becomes HIGH.
- If PA5 is HIGH, it becomes LOW.

A software delay loop is used between toggles to make the LED blinking visible.

## Key Concepts

- STM32 memory map
- Memory-mapped peripheral registers
- RCC peripheral clock enable
- GPIO register configuration
- Direct register access using pointers
- `volatile` keyword for hardware register access
- Bitwise operations (`|=`, `&=`, `^=`, `<<`)
- GPIO output control

## Learning Objectives

- Understand how STM32 peripherals are mapped into memory.
- Identify peripheral and register addresses using technical documentation.
- Enable peripheral clocks through RCC.
- Configure GPIO pins by manipulating register bits.
- Control hardware without relying on high-level driver libraries.

## Acknowledgements

This exercise is part of my learning journey based on the Udemy course *Embedded Systems Bare-Metal Programming Ground Up™ (STM32)* by **Israel Gbati / BHM Engineering Academy**.