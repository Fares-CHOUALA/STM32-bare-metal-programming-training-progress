# STM32 ADC – Single Conversion (Once)

## Overview

This project demonstrates how to configure and use the Analog-to-Digital Converter (ADC1) on the STM32F446RE microcontroller to perform a single analog-to-digital conversion.

The ADC conversion is triggered exactly once before entering the main infinite loop. Once the conversion is complete, the digital result is retrieved and displayed on a PC serial terminal using USART2 and `printf()`.

No additional conversions are triggered. The program performs one measurement and then waits indefinitely for another conversion that is never requested.

This exercise introduces ADC initialization, software-triggered conversion, conversion completion detection, and UART-based debugging.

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

- `main.c`: Application logic and conversion sequence.
- `ADC.c`: ADC initialization and conversion functions.
- `ADC.h`: ADC driver declarations.
- `UART.c`: UART2 initialization and transmission implementation.
- `UART.h`: UART driver declarations.

## Implementation

### 1. Configuring PA1 as an analog input

PA1 is configured in Analog mode and connected to ADC1 Channel 1.

### 2. Initializing ADC1

The ADC driver:
- Enables the ADC1 peripheral clock.
- Selects Channel 1 through the regular sequence register (SQR3).
- Configures a sequence length of one conversion through SQR1.
- Enables ADC1 through the ADON bit.

### 3. Triggering the conversion once

```c
PA1_ADC1_init();
Start_Conversion();
```

`Start_Conversion()` sets the SWSTART bit in ADC1's CR2 register, triggering one software-controlled conversion.

It is called only once, before entering the infinite loop.

### 4. Waiting for conversion completion

```c
while (!(ADC1->SR & EOC)) {}
```

The ADC driver polls the End Of Conversion (EOC) flag in the status register (SR).

Execution continues only when the conversion is complete.

### 5. Retrieving the conversion result

```c
return ADC1->DR;
```

Once EOC is set, the conversion result is retrieved from the ADC data register (DR). Reading DR clears the EOC flag.

### 6. Displaying the result through UART2

```c
Sensor_Value = ADC_Read();
printf("Sensor value is : %d \n\r", (int)Sensor_Value);
```

The conversion result is displayed once on the PC serial terminal through USART2.

## Conversion Sequence

1. Initialize USART2.
2. Configure PA1 as an analog input.
3. Initialize ADC1.
4. Trigger exactly one conversion using SWSTART.
5. Wait for the EOC flag.
6. Read the ADC conversion result.
7. Display the result through UART2.
8. Wait indefinitely without triggering another conversion.

## Single Conversion Behavior

The main objective of this exercise is to understand how to perform a single ADC conversion rather than continuous sampling.

`Start_Conversion()` is called only once, outside the infinite loop.

After the first conversion:
- The EOC flag indicates that the conversion is complete.
- The ADC result is retrieved from the data register.
- The result is displayed once through UART2.
- The next call to `ADC_Read()` waits indefinitely because no new conversion is triggered.

Therefore, the program performs one measurement and displays one result. It does not continuously sample the analog input.

## ADC Resolution

The STM32F446RE ADC uses a 12-bit resolution, producing digital values from 0 to 4095.

- **0:** Approximately 0 V.
- **4095:** Approximately the ADC reference voltage.

## Key Concepts Learned

- ADC1 initialization and configuration.
- GPIO analog input configuration.
- Regular conversion sequence.
- Software-triggered conversion using SWSTART.
- End Of Conversion (EOC) flag.
- ADC data register (DR).
- Polling-based conversion completion.
- Single-sample acquisition.
- UART communication and `printf()` redirection.
- Modular Embedded C programming.

## Learning Objectives

Understand the complete process of performing one ADC conversion: configuring the peripheral, triggering the conversion, detecting its completion, retrieving the digital result, and displaying it through UART communication.

## Acknowledgements

This exercise is part of the Udemy course **Embedded Systems Bare-Metal Programming Ground Up™ (STM32)** by Israel Gbati (BHM Engineering Academy).

The implementation and practical experiments are part of my personal learning journey.