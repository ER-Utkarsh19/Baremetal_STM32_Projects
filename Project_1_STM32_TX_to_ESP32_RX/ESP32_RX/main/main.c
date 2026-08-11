#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_log.h"
#include <string.h>

#define UART_TX_PORT           UART_NUM_1
#define UART_RX_PIN            18
#define UART_TX_PIN            17
#define UART_BAUD_RATE         115200
#define UART_RING_BUFF_SIZE    1024

static const char *TAG = "UART_TX";

void app_main(void)
{
    uart_config_t uart_config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_param_config(UART_TX_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_TX_PORT, UART_TX_PIN, UART_RX_PIN,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_driver_install(UART_TX_PORT, UART_RING_BUFF_SIZE, UART_RING_BUFF_SIZE, 0, NULL, 0));

    ESP_LOGI(TAG, "UART TX initialized");

    bool send_one = true;

    while (1) {
        const char *test_data = send_one ? "1" : "0";
//const char* Test_data = "Hi from Esp32 S3. \n";

        uart_write_bytes(UART_TX_PORT, test_data, strlen(test_data));
        ESP_LOGI(TAG, "Sent: %s", test_data);

        send_one = !send_one;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}