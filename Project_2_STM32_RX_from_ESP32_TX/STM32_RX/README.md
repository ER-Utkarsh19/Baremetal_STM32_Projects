# STM32 Modular USART RX/TX LED Control

## Overview

This project is a bare-metal STM32F407 application that demonstrates bidirectional USART communication (RX and TX) using a modular code structure. It initializes `USART2` to both receive and transmit data. The primary functionality is to read incoming characters over the serial port and control the onboard Orange LED (PD13) based on the received input: sending a `'1'` turns the LED on, while sending any other character turns it off.

## Hardware Configuration

The application uses the following hardware and USART configuration on the STM32F407 Discovery board:

*   **Microcontroller:** STM32F407VGTX
*   **USART Peripheral:** `USART2`
*   **Baud Rate:** `115200`
*   **System Clock (APB1):** 16 MHz

### Pin Assignments

*   **TX Pin:** PA2 (Configured for Alternate Function 7 - AF07)
*   **RX Pin:** PA3 (Configured for Alternate Function 7 - AF07)
*   **LED Pin:** PD13 (Orange LED, configured as General Purpose Output)

## Code Structure

The project is structured modularly to separate application logic from peripheral drivers:

*   **`Src/main.c`**: Contains the main application loop. It initializes the GPIO for the LED and calls the USART initialization function. In its infinite loop, it polls for incoming data using `usart2_read()`. If the character `'1'` is received, it sets PD13 high (LED ON); otherwise, it sets it low (LED OFF).
*   **`Src/usart.c`**: Contains the low-level bare-metal driver for USART2.
    *   `usart2_rxtx_init()`: Enables the GPIOA and USART2 clocks, configures PA2 (TX) and PA3 (RX) as alternate functions, sets the baud rate, and enables both the transmission (TE) and reception (RE) bits in the control register.
    *   `usart2_read()`: A blocking function that waits for the RXNE (Read Data Register Not Empty) flag and returns the received byte from the data register (DR).
    *   `usart_write()`: The lower-level hardware function that waits for the TXE (Transmit Data Register Empty) flag and writes a single character to the data register.
    *   `__io_putchar()`: Retargets standard `printf()` to output to `USART2`.
*   **`Inc/usart.h`**: The header file exposing the USART initialization and read/write functions to the main application.


