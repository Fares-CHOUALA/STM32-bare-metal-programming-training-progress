# STM32 ADC – Continuous Conversion Mode

## Overview

This project demonstrates how to configure the ADC1 peripheral of the STM32F446RE microcontroller to operate in **Continuous Conversion Mode**.

Building on the previous ADC exercises, this implementation introduces the CONT bit in the ADC control register (CR2).

Unlike Repeated Single Conversion Mode, where each conversion must be explicitly triggered by software using `SWSTART`, Continuous Conversion Mode allows the ADC hardware to automatically start a new conversion as soon as the previous one is completed.

The `Start_Conversion()` function is called only once, before entering the infinite loop. The ADC then continuously samples the analog input without requiring additional software triggers.

Each conversion result is retrieved and displayed on a PC serial terminal using USART2 and `printf()`.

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

- `main.c`: Application logic and ADC acquisition.
- `ADC.c`: ADC initialization and conversion functions.
- `ADC.h`: ADC driver declarations.
- `UART.c`: UART2 initialization and transmission implementation.
- `UART.h`: UART driver declarations.

## Implementation

### 1. Initializing ADC1

The ADC driver performs the following operations:

- Enables the ADC1 peripheral clock.
- Configures PA1 as an analog input.
- Selects ADC1 Channel 1 through the regular sequence register (SQR3).
- Configures a conversion sequence length of one through SQR1.
- Enables ADC1 through the ADON bit in CR2.

### 2. Enabling Continuous Conversion Mode

The main difference in this exercise is the configuration of the CONT bit in the ADC control register (CR2).

```c id="2jqf7z"
ADC1->CR2 |= (1U << 1);
```

The CONT bit enables Continuous Conversion Mode.

When this bit is set, the ADC automatically starts a new conversion after completing the previous one.

### 3. Starting the conversion once

```c id="7f9v0c"
Start_Conversion();
```

The SWSTART bit triggers the first conversion through software.

This function is called only once, before entering the infinite loop.

After the first conversion, the ADC hardware automatically continues the conversion sequence because Continuous Conversion Mode is enabled.

### 4. Reading conversion results

```c id="5e3kq4"
Sensor_Value = ADC_Read();
```

The ADC driver waits for the End Of Conversion (EOC) flag in the status register (SR).

Once the conversion is complete, the result is retrieved from the ADC data register (DR).

Since continuous conversion is enabled, the ADC continues sampling while the application retrieves and processes the results.

### 5. Displaying results through UART2

```c id="6x2mqp"
printf("Sensor value is : %d \n\r", (int)Sensor_Value);
```

Each retrieved ADC result is transmitted to the PC serial terminal through USART2.

The UART driver redirects `printf()` output using `__io_putchar()`.

## Conversion Sequence

The program follows this sequence:

1. Initialize USART2 and ADC1.
2. Configure PA1 as an analog input.
3. Enable Continuous Conversion Mode by setting the CONT bit in CR2.
4. Trigger the first conversion using SWSTART.
5. Enter the infinite loop.
6. Wait for the EOC flag.
7. Read the ADC conversion result.
8. Display the result through UART2.
9. The ADC automatically starts the next conversion.
10. Repeat the reading and display process indefinitely.

## Understanding Continuous Conversion Mode

The main characteristic of this implementation is that conversion triggering is handled automatically by the ADC hardware after the initial software trigger.

The `Start_Conversion()` function does not need to be called repeatedly.

The difference is:

- **Single Conversion (Once):** One conversion is triggered and completed.
- **Repeated Single Conversion:** Software triggers a new conversion during each loop iteration.
- **Continuous Conversion:** Software triggers the first conversion, and the ADC automatically starts subsequent conversions.

This mode is useful for applications requiring continuous analog signal acquisition.

## ADC Resolution

The STM32F446RE ADC uses a 12-bit resolution, producing digital values between 0 and 4095.

- **0:** Approximately 0 V.
- **4095:** Approximately the ADC reference voltage.

The measured value depends on the analog voltage applied to PA1.

## Key Concepts Learned

- ADC1 initialization and configuration.
- GPIO analog input configuration.
- ADC control register (CR2).
- CONT bit and Continuous Conversion Mode.
- SWSTART software trigger.
- End Of Conversion (EOC) flag.
- ADC data register (DR).
- Hardware-controlled repeated conversions.
- Polling-based ADC result retrieval.
- UART communication and `printf()` redirection.
- Modular Embedded C programming.

## Learning Objectives

Understand how to configure the STM32 ADC peripheral for Continuous Conversion Mode, use the CONT bit to enable automatic repeated conversions, trigger the initial conversion through software, and retrieve successive ADC results.

## Acknowledgements

This exercise is part of the Udemy course **Embedded Systems Bare-Metal Programming Ground Up™ (STM32)** by Israel Gbati (BHM Engineering Academy).

The implementation and practical experiments are part of my personal learning journey.