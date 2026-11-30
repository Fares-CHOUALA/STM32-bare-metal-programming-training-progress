# STM32 GPIO – LED Toggle Using C Structures

## Overview

This project demonstrates how to control the onboard LED of the STM32 Nucleo-F446RE using **direct memory access through C structures**.

Building on the previous exercise, which accessed peripheral registers using explicit memory addresses, this implementation introduces C structures to represent the RCC and GPIO register layouts.

The objective is to understand how structures, pointers and memory offsets can be used to access hardware registers in a more readable and organized way.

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

### 2. Peripheral Base Addresses

The peripheral base addresses are defined using the STM32 memory map:

```c
#define PERIPH_BASE  (0x40000000UL)
#define AHB1_OFFSET  (0x00020000UL)
#define AHB1_BASE    (PERIPH_BASE + AHB1_OFFSET)

#define GPIOA_OFFSET (0x00000000UL)
#define GPIOA_BASE   (AHB1_BASE + GPIOA_OFFSET)

#define RCC_OFFSET   (0x00003800UL)
#define RCC_BASE     (AHB1_BASE + RCC_OFFSET)
```

### 3. Mapping Registers with C Structures

Instead of defining an individual pointer for every register, C structures are used to reproduce the register layout.

**RCC structure:**

```c
typedef struct
{
    __IO uint32_t DUMMY[12];
    __IO uint32_t AHB1ENR;
} RCC_TypeDef;
```

**GPIO structure:**

```c
typedef struct
{
    __IO uint32_t MODER;
    __IO uint32_t DUMMY[4];
    __IO uint32_t ODR;
} GPIO_TypeDef;
```

The dummy arrays represent unused register offsets and ensure that the required registers are located at their correct memory addresses.

The `__IO` macro is defined as `volatile` to prevent inappropriate compiler optimizations when accessing hardware registers.

### 4. Accessing Peripheral Registers

The structures are mapped to their corresponding peripheral base addresses through pointers:

```c
#define RCC  ((RCC_TypeDef*)RCC_BASE)
#define GPIOA ((GPIO_TypeDef*)GPIOA_BASE)
```

This allows peripheral registers to be accessed using the `->` operator.

For example:

```c
RCC->AHB1ENR |= GPIOAEN;
GPIOA->MODER |= (1U << 10);
GPIOA->MODER &= ~(1U << 11);
```

### 5. Configuring and Toggling the LED

The GPIOA clock is enabled through the RCC AHB1 peripheral clock enable register.

PA5 is configured as an output by setting its MODER bits to `01`.

The LED is then toggled by manipulating bit 5 of the GPIO output data register:

```c
GPIOA->ODR ^= LED_PIN;
```

A software delay loop is used between toggles to make the blinking visible.

## Key Concepts

- STM32 peripheral memory mapping
- C structures representing hardware registers
- Pointer-based peripheral access
- Register offsets and memory alignment
- `volatile` keyword
- RCC clock configuration
- GPIO output configuration
- Bitwise register manipulation

## Learning Objectives

- Understand how C structures can represent peripheral register layouts.
- Calculate register offsets using the STM32 memory map.
- Access hardware registers through pointers and the `->` operator.
- Improve code readability compared with manually defining individual register pointers.
- Understand the relationship between software data structures and hardware memory addresses.

## Comparison with the Previous Exercise

| Previous project | Current project |
|---|---|
| Individual register pointers | C structures representing peripheral registers |
| Explicit register addresses | Register access through structure members |
| Direct memory access | Structured peripheral access |

Both implementations perform the same operation: blinking the onboard LED connected to PA5.

## Acknowledgements

This exercise is part of my learning journey based on the Udemy course *Embedded Systems Bare-Metal Programming Ground Up™ (STM32)* by **Israel Gbati / BHM Engineering Academy**.