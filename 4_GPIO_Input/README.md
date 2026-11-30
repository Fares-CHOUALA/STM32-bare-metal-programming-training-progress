# STM32 GPIO – Push Button Input and LED Control

## Overview

This project demonstrates how to configure and read a GPIO input on the STM32F446RE microcontroller to detect the state of the onboard push button.

The program reads the button connected to GPIOC pin PC13 using the Input Data Register (IDR).

Depending on the button state, the onboard LED (LD2), connected to GPIOA pin PA5, is turned ON or OFF using the Bit Set/Reset Register (BSRR).

This exercise introduces GPIO input configuration and basic hardware interaction between an input device and an output device.

## Hardware

- **Board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **Input:** Onboard user push button (PC13)
- **Output:** Onboard LED LD2 (PA5)
- **IDE:** STM32CubeIDE
- **Language:** Embedded C

## Implementation

### 1. Enabling GPIO clocks

```c
#define GPIOCEN (1U << 2)
#define GPIOAEN (1U << 0)

RCC->AHB1ENR |= GPIOCEN;
RCC->AHB1ENR |= GPIOAEN;
```

Enables the peripheral clocks for GPIOC and GPIOA through the RCC AHB1 peripheral clock enable register.

### 2. Configuring PC13 as an input

```c
GPIOC->MODER &= ~(1U << 26);
GPIOC->MODER &= ~(1U << 27);
```

Each GPIO pin has two MODER bits controlling its operating mode.

Setting both bits to `00` configures PC13 as a General Purpose Input.

### 3. Configuring PA5 as an output

```c
GPIOA->MODER |= (1U << 10);
GPIOA->MODER &= ~(1U << 11);
```

Configures PA5 as a General Purpose Output to control the onboard LED.

### 4. Reading the push button using IDR

```c
if (!(GPIOC->IDR & BTN_PIN)) {
    // Button pressed
}
```

The Input Data Register (IDR) is used to read the current logic level of PC13.

On the Nucleo-F446RE board, the user button is active-low:

- PC13 = HIGH: Button released.
- PC13 = LOW: Button pressed.

The bitwise AND operation masks all bits except bit 13, allowing the program to check the button state.

### 5. Controlling the LED using BSRR

```c
GPIOA->BSRR = LED_PIN;      // LED ON
GPIOA->BSRR = LED_PIN_OFF;  // LED OFF
```

- Writing a `1` to BSRR bit 5 sets PA5 HIGH and turns the LED ON.
- Writing a `1` to BSRR bit 21 resets PA5 LOW and turns the LED OFF.

### 6. Main program behavior

The program continuously polls the button state inside an infinite loop:

1. Reads PC13 through the IDR register.
2. If the button is pressed, turns the LED ON.
3. Otherwise, turns the LED OFF.
4. Repeats continuously.

## Key Concepts Learned

- GPIO input and output configuration.
- RCC peripheral clock enable.
- GPIO MODER register.
- GPIO IDR (Input Data Register).
- GPIO BSRR (Bit Set/Reset Register).
- Active-low push buttons.
- Bit masking and bitwise operations.
- Polling-based input detection.
- Interfacing physical inputs with GPIO outputs.

## Learning Objectives

Understand how to configure a GPIO pin as an input, read its logic level through the IDR register, and use that information to control another GPIO pin.

This exercise introduces the fundamental concepts behind polling-based embedded systems.

## Acknowledgements

This exercise is part of the Udemy course **Embedded Systems Bare-Metal Programming Ground Up™ (STM32)** by Israel Gbati (BHM Engineering Academy).

The implementation and practical experiments are part of my personal learning journey.