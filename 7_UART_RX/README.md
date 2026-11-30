# UART Reception – STM32F446RE

## Overview

This project demonstrates UART communication using the **USART2 peripheral** of the STM32F446RE microcontroller.

The application receives characters from a computer through UART, echoes each received character back to the terminal, and controls the onboard LED according to the received character.

## Hardware & Configuration

- **Development board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **Peripheral:** USART2
- **UART baud rate:** 115200
- **Peripheral clock assumed:** 16 MHz
- **Programming language:** Embedded C
- **IDE:** STM32CubeIDE

### Pin Configuration

| STM32 Pin | Alternate Function | Purpose |
|---|---|---|
| PA2 | AF7 – USART2_TX | UART transmission |
| PA3 | AF7 – USART2_RX | UART reception |
| PA5 | GPIO Output | Onboard LED (LD2) |

## Implementation

### 1. UART Initialization

The `UART2_RXTX_init()` function configures:

- GPIOA peripheral clock.
- PA2 and PA3 in alternate function mode.
- Alternate Function 7 for USART2.
- USART2 peripheral clock.
- Baud rate configuration through the USART2 BRR register.
- Transmitter and receiver enable bits (`TE` and `RE`).
- USART2 peripheral enable bit (`UE`).

### 2. Data Reception

The `uart2_read()` function waits until the RXNE flag is set in the USART2 status register.

Once data is available, the function reads the received character from the USART2 data register.

This implementation uses **polling (blocking reception)** rather than interrupts.

### 3. Data Transmission

The `uart2_write()` function waits until the TXE flag indicates that the transmit data register is empty.

It then writes the received character back to the UART interface.

This provides a simple character echo mechanism.

### 4. LED Control

The main loop implements the following behavior:

- Received character `Y`: turn the onboard LED ON.
- Any other received character: turn the onboard LED OFF.

The received character is also echoed back to the terminal.

## Main Loop

The application continuously performs the following operations:

1. Wait for a UART character.
2. Echo the received character.
3. Check whether the character is `Y`.
4. Update the LED state accordingly.

## Testing

The application was tested using a serial terminal (RealTerm).

The test consists of sending characters through the UART interface and observing both the terminal echo and the onboard LED behavior.

| Received Character | UART Echo | LED State |
|---|---|---|
| `Y` | `Y` | ON |
| Any other character | Same character | OFF |

## Key Concepts

- USART2 peripheral configuration
- GPIO alternate function configuration
- UART transmission and reception
- Baud rate calculation and BRR register
- Status flag polling (TXE and RXNE)
- Blocking communication
- GPIO output control
- Modular Embedded C programming

## Acknowledgements

This exercise is part of my learning journey based on the Udemy course *Embedded Systems Bare-Metal Programming Ground Up™ (STM32)* by **Israel Gbati / BHM Engineering Academy**.