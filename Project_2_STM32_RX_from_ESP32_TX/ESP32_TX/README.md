ESP-IDF template app
====================

This is a template application to be used with [Espressif IoT Development Framework](https://github.com/espressif/esp-idf).

Please check [ESP-IDF docs](https://docs.espressif.com/projects/esp-idf/en/latest/get-started/index.html) for getting started instructions.

*Code in this repository is in the Public Domain (or CC0 licensed, at your option.)
Unless required by applicable law or agreed to in writing, this
software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
CONDITIONS OF ANY KIND, either express or implied.*

## Overview

This project is a simple ESP32 application that demonstrates how to receive data over UART using the ESP-IDF framework. It initializes `UART_NUM_1`, continuously checks for incoming data in the buffer, and logs any received data to the console using `ESP_LOGI`.

## Hardware Configuration

The application uses the following UART configuration:

*   **UART Port:** `UART_NUM_1`
*   **Baud Rate:** `115200`
*   **Data Bits:** 8 bits
*   **Parity:** None
*   **Stop Bits:** 1 bit
*   **Hardware Flow Control:** Disabled

### Pin Assignments

*   **RX Pin:** GPIO 18 (Receives data)
*   **TX Pin:** GPIO 17 (Transmits data - though not actively used for sending in this example)

## How It Works

1.  **Initialization:** The `app_main` function begins by configuring the UART parameters (baud rate, data bits, parity, etc.) using `uart_param_config`.
2.  **Pin Setup:** It assigns the specified RX and TX pins to `UART_NUM_1` via `uart_set_pin`. (Note: The code comments mention IO4/IO5/IO18/IO19, but the actual `#define` macros use IO18 for RX and IO17 for TX).
3.  **Driver Installation:** The UART driver is installed with a ring buffer size of 1024 bytes using `uart_driver_install`.
4.  **Main Loop:** An infinite `while(1)` loop continuously executes the following:
    *   Checks the length of data available in the UART buffer using `uart_get_buffered_data_len`.
    *   Caps the read length at a maximum of 128 bytes to fit the local data array.
    *   If data is available (`length > 0`), it reads the bytes using `uart_read_bytes` with a 20ms timeout.
    *   Null-terminates the received data and logs it as a string to the console using `ESP_LOGI`.
    *   If no data is available, it yields to the idle task with `vTaskDelay` for 10ms to prevent triggering the watchdog timer.
