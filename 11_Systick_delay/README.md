# STM32 SysTick – Developing a Millisecond Delay Driver

## Overview

This project introduces the ARM Cortex-M SysTick timer and its use for generating software delays on the STM32F446RE microcontroller.

A custom SysTick driver is implemented to generate millisecond-based delays without relying on software delay loops.

The application uses the SysTick timer to control the onboard LED (LD2) connected to GPIOA pin PA5, keeping it ON for 2 seconds and OFF for 500 milliseconds. UART is used to display the LED status on a PC terminal.

## Hardware

- **Microcontroller:** STM32F446RE
- **Development Board:** STM32 Nucleo-F446RE
- **LED:** Onboard LD2 (PA5)
- **Communication:** UART2 (PA2 – TX)

## Project Structure

- `main.c` – GPIO configuration, UART initialization, and LED control application.
- `Systick.c` – SysTick timer driver implementation.
- `Systick.h` – SysTick driver function declaration.
- `UART.c` / `UART.h` – UART communication driver.

## Implementation Details

### 1. SysTick Timer Configuration

The SysTick timer is a built-in 24-bit down-counter available in the ARM Cortex-M processor.

The driver configures the following registers:

- **LOAD:** Sets the reload value used to determine the timer period.
- **VAL:** Clears the current counter value before starting the timer.
- **CTRL:** Enables the SysTick counter and selects the processor clock as its clock source.

The reload value is configured to generate an approximately 1 ms timer period, assuming a 16 MHz processor clock.

### 2. Millisecond Delay Function

The `systickDelayMs(int delay)` function generates a delay based on the SysTick timer.

Its operation follows these steps:

1. Configure the reload value.
2. Reset the current counter value.
3. Enable SysTick using the processor clock.
4. Poll the COUNTFLAG bit until the timer reaches zero.
5. Repeat the process for the requested number of milliseconds.
6. Disable the SysTick timer after completing the delay.

This implementation uses polling rather than SysTick interrupts.

### 3. Main Application – LED Control

The main application independently implements the following sequence:

- Initialize UART2 for serial communication.
- Enable the GPIOA peripheral clock.
- Configure PA5 as an output.
- Turn ON the LED for 2 seconds.
- Display the LED status through UART.
- Turn OFF the LED for 500 milliseconds.
- Display the LED status through UART.
- Repeat the sequence indefinitely.

## Key Concepts Learned

- ARM Cortex-M SysTick timer architecture.
- SysTick LOAD, VAL, and CTRL registers.
- Timer clock source configuration.
- COUNTFLAG polling mechanism.
- Generating millisecond-based delays.
- Implementing a reusable hardware timer driver.
- Integrating SysTick with GPIO and UART peripherals.
- Understanding the difference between polling-based timing and interrupt-based timing.

## Learning Approach

The SysTick driver was first attempted independently, then implemented and refined by following the course instructor's explanations.

The `main.c` application was developed independently, applying the previously acquired GPIO and UART knowledge together with the new SysTick delay driver.

## Acknowledgements

This project is part of the Udemy course **Embedded Systems Bare-Metal Programming Ground Up™ (STM32)** by **Israel Gbati (BHM Engineering Academy)**.

The implementation and exercises are part of my personal learning journey in Embedded C and STM32 bare-metal programming.