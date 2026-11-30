# STM32 Bare-Metal Programming – Learning Progress

Hands-on learning journey in **Embedded C and bare-metal programming** using the STM32F446RE microcontroller.

This repository contains practical exercises developed while following the Udemy course *Embedded Systems Bare-Metal Programming Ground Up™ (STM32)* by **Israel Gbati (BHM Engineering Academy)**.

The goal is to understand how STM32 peripherals work at register level, configure them without relying entirely on high-level abstraction layers, and develop practical embedded programming skills.

## Hardware & Development Environment

- **Development board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **IDE:** STM32CubeIDE
- **Programming language:** C (Embedded C)
- **Debugging:** STM32CubeIDE Debugger

## Projects

### GPIO

| Project | Description |
|---|---|
| `0_LED_toggle_addr` | GPIO configuration using direct register addresses |
| `1_LED_toggle_addr_struct` | Peripheral register mapping using C structures |
| `2_GPIO_Output` | GPIO output configuration and LED control |
| `3_GPIO_bsrr` | GPIO output control using the BSRR register |
| `4_GPIO_Input` | Reading digital input states |

### UART

| Project | Description |
|---|---|
| `5_UART_TX` | UART data transmission |
| `6_UART_Printf` | Formatted output using `printf` over UART |
| `7_UART_Modular` | Modular UART driver implementation |
| `8_UART_RX` | UART data reception |

### ADC

| Project | Description |
|---|---|
| `9_ADC_single_conversion_once` | Triggering a single ADC conversion at startup |
| `9_ADC_single_conversion_repeated` | Repeatedly triggering single ADC conversions inside the main loop |
| `10_ADC_continuous_conversion` | ADC continuous conversion mode |

## Concepts & Skills

- STM32 memory map and peripheral register access
- RCC peripheral clock configuration
- GPIO input/output configuration
- Bitwise operations and register manipulation
- UART communication (transmission and reception)
- Modular embedded C programming
- ADC configuration and conversion modes

## Learning Approach

Each exercise involves studying the peripheral documentation, implementing the configuration in C, testing the behavior on the development board, and investigating unexpected results.

This repository is a work in progress. New exercises and peripherals will be added as my learning progresses.

## Acknowledgements

This learning journey is based on the Udemy course *Embedded Systems Bare-Metal Programming Ground Up™ (STM32)* by **Israel Gbati / BHM Engineering Academy**.

The original course content and teaching materials belong to their respective author. The code in this repository reflects my own practice and implementations.