# STM32 ADC – Repeated Single Conversion

## Overview

This project demonstrates how to configure and use the Analog-to-Digital Converter (ADC1) on the STM32F446RE microcontroller to repeatedly perform single analog-to-digital conversions.

Building on the previous *Single Conversion (Once)* exercise, the main difference is that the `Start_Conversion()` function is now called inside the infinite loop.

Instead of performing only one conversion, the program triggers a new single conversion during every iteration, waits for its completion, retrieves the digital result, and displays it on a PC serial terminal using USART2 and `printf()`.

Each conversion is individually triggered through software. The ADC is not configured in continuous conversion mode.

## Hardware and Software

- **Board:** STM32 Nucleo-F446RE
- **Microcontroller:** STM32F446RE
- **ADC Peripheral:** ADC1
- **Analog Input:** PA1 (ADC1 Channel 1)
- **ADC Resolution:** 12 bits
- **UART Peripheral:** USART2
- **UART TX Pin:** PA2 (Alternate Function AF7)
- **UART Baud Rate:** 115200
- **IDE:** STM32CubeIDE
- **Language:** Embedded C
- **Terminal:** RealTerm

## Project Structure

- `main.c`: Application logic and repeated conversion sequence.
- `ADC.c`: ADC initialization and conversion functions.
- `ADC.h`: ADC driver declarations.
- `UART.c`: UART2 initialization and transmission implementation.
- `UART.h`: UART driver declarations.

## Implementation

### 1. Initializing ADC1 and USART2

The program initializes USART2 for serial communication and configures PA1 as an analog input connected to ADC1 Channel 1.

ADC1 is configured for a regular conversion sequence containing one channel.

### 2. Triggering a single conversion

```c
Start_Conversion();
```

The function sets the SWSTART bit in ADC1's CR2 register to trigger a software-controlled conversion.

Unlike the previous exercise, this function is called inside the infinite loop, allowing a new conversion to start during every iteration.

### 3. Waiting for conversion completion

```c
while (!(ADC1->SR & EOC)) {}
```

The ADC driver polls the End Of Conversion (EOC) flag in the status register.

The program waits until the current conversion is complete before proceeding.

### 4. Reading the ADC result

```c
Sensor_Value = ADC_Read();
```

Once the EOC flag is set, the conversion result is retrieved from ADC1's data register (DR).

Reading the data register clears the EOC flag, allowing the next conversion to be detected correctly.

### 5. Displaying the result through UART2

```c
printf("Sensor value is : %d \n\r", (int)Sensor_Value);
```

The conversion result is transmitted to the PC serial terminal through USART2.

The UART driver redirects `printf()` output using `__io_putchar()`.

## Conversion Sequence

The program follows this sequence continuously:

1. Initialize USART2 and ADC1.
2. Configure PA1 as an analog input.
3. Trigger a single ADC conversion using SWSTART.
4. Wait for the EOC flag.
5. Read the conversion result from ADC1->DR.
6. Display the result through UART2.
7. Trigger another single conversion.
8. Repeat the process indefinitely.

## Understanding Repeated Single Conversion

The main characteristic of this implementation is that each ADC conversion is explicitly triggered by software.

For every iteration of the infinite loop:

- A new conversion is started.
- The program waits for the conversion to complete.
- The digital result is retrieved.
- The result is displayed through UART2.

This process is repeated indefinitely.

**Important distinction:** This is not ADC Continuous Conversion Mode. Each conversion is individually started using SWSTART, rather than allowing the ADC hardware to automatically restart conversions.

## ADC Resolution

The STM32F446RE ADC uses a 12-bit resolution, producing digital values between 0 and 4095.

- **0:** Approximately 0 V.
- **4095:** Approximately the ADC reference voltage.

The measured value can change depending on the analog voltage applied to PA1.

## Key Concepts Learned

- ADC1 initialization and configuration.
- GPIO analog input configuration.
- Software-triggered ADC conversions.
- SWSTART control bit.
- End Of Conversion (EOC) flag.
- ADC data register (DR).
- Polling-based conversion completion.
- Repeated single-sample acquisition.
- Difference between single conversion and continuous conversion modes.
- UART communication and `printf()` redirection.
- Modular Embedded C programming.

## Learning Objectives

Understand how to repeatedly perform individually triggered ADC conversions using software, monitor conversion completion through polling, retrieve digital samples, and transmit the results through UART communication.

## Acknowledgements

This exercise is part of the Udemy course **Embedded Systems Bare-Metal Programming Ground Up™ (STM32)** by Israel Gbati (BHM Engineering Academy).

The implementation and practical experiments are part of my personal learning journey.