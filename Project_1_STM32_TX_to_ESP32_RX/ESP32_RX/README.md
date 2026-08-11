ESP-IDF template app
====================

This is a template application to be used with [Espressif IoT Development Framework](https://github.com/espressif/esp-idf).

Please check [ESP-IDF docs](https://docs.espressif.com/projects/esp-idf/en/latest/get-started/index.html) for getting started instructions.

*Code in this repository is in the Public Domain (or CC0 licensed, at your option.)
Unless required by applicable law or agreed to in writing, this
software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
CONDITIONS OF ANY KIND, either express or implied.*

## Overview

This project is a simple ESP32 application that demonstrates how to transmit data over UART using the ESP-IDF framework. It initializes `UART_NUM_1` and continuously sends a toggling "1" or "0" string every second, logging the transmitted data to the console using `ESP_LOGI`.

## Hardware Configuration

The application uses the following UART configuration:

*   **UART Port:** `UART_NUM_1`
*   **Baud Rate:** `115200`
*   **Data Bits:** 8 bits
*   **Parity:** None
*   **Stop Bits:** 1 bit
*   **Hardware Flow Control:** Disabled

### Pin Assignments

*   **TX Pin:** GPIO 17 (Transmits data)
*   **RX Pin:** GPIO 18 (Receives data - configured but unused for receiving in this example)

## How It Works

1.  **Initialization:** The `app_main` function begins by configuring the UART parameters (baud rate, data bits, parity, etc.) using `uart_param_config`.
2.  **Pin Setup:** It assigns the specified TX and RX pins to `UART_NUM_1` via `uart_set_pin`.
3.  **Driver Installation:** The UART driver is installed with a ring buffer size of 1024 bytes for both TX and RX using `uart_driver_install`.
4.  **Main Loop:** An infinite `while(1)` loop continuously executes the following:
    *   Determines the string to send ("1" or "0") based on a boolean toggle flag.
    *   Transmits the string over UART using `uart_write_bytes`.
    *   Logs the sent string to the console using `ESP_LOGI`.
    *   Toggles the flag for the next iteration.
    *   Delays for 1000ms (1 second) using `vTaskDelay`.
