# STM32 Modular USART Transmission Project

## Overview

This project is a bare-metal implementation for the STM32F407 microcontroller (typically the Discovery board) that demonstrates how to transmit data over USART using a modular code structure. It initializes `USART2`, retargets the standard C library's `printf()` function to send data over the physical USART TX pin, and continuously transmits a hello message.

## Hardware Configuration

The application uses the following hardware and USART configuration:

*   **Microcontroller:** STM32F407VGTX
*   **USART Peripheral:** `USART2`
*   **Baud Rate:** `115200`
*   **System Clock (APB1):** 16 MHz

### Pin Assignments

*   **TX Pin:** PA2 (Configured for Alternate Function 7 - AF07)

## Code Structure

The project is structured modularly to separate application logic from peripheral drivers:

*   **`Src/main.c`**: Contains the main application loop. It initializes the USART transmission and uses standard `printf()` to continuously send `"Hello From stm32f407 disc board \n"` with a delay in between.
*   **`Src/usart.c`**: Contains the low-level bare-metal driver for USART2.
    *   `usart2_tx_init()`: Enables the GPIOA and USART2 clocks, configures PA2 as an alternate function, sets the baud rate, and enables the transmission.
    *   `usart_write()`: The lower-level hardware function that waits for the TXE (Transmit Data Register Empty) flag and writes a single character to the data register (DR).
    *   `__io_putchar()`: A crucial function that "hijacks" the standard C `printf()` output stream and redirects every formatted character into the custom `usart_write()` function.
*   **`Inc/usart.h`**: The header file exposing the `usart2_tx_init()` function to the main application.

## How It Works (Printf Retargeting)

A key feature of this project is **Printf Retargeting**:
1. When `printf()` is called, the C standard library formats the string into characters.
2. It attempts to send these characters to the standard output using the weak default function `__io_putchar()`.
3. Because we have defined our own `__io_putchar()` in `usart.c`, it overrides the default behavior.
4. Each character is funneled directly into the `USART2` hardware data register via `usart_write()`, effectively linking the standard C library to the STM32's physical wiring.
