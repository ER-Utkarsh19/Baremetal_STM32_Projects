#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_log.h"


#define UART_RX_PORT           UART_NUM_1
#define UART_RX_PIN            18
#define UART_TX_PIN            17
#define UART_BAUD_RATE         115200
#define UART_RING_BUFF_SIZE    1024

static const char *TAG = "UART_RX";


void app_main(void)
{
    uart_config_t  uart_config = {
		.baud_rate = UART_BAUD_RATE,
		.data_bits = UART_DATA_8_BITS,
		.parity = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
		.source_clk = UART_SCLK_DEFAULT,
		
	};
	
	ESP_ERROR_CHECK(uart_param_config(UART_NUM_1, &uart_config));

	// Set UART pins(TX: IO4, RX: IO5, RTS: IO18, CTS: IO19)
	// 2. assign pins
	ESP_ERROR_CHECK(uart_set_pin(UART_RX_PORT, UART_TX_PIN, UART_RX_PIN,
	                              UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
								  
	// Install UART driver using an event queue here
	ESP_ERROR_CHECK(uart_driver_install(UART_NUM_1, UART_RING_BUFF_SIZE, 0, 0, NULL, 0));
	
	ESP_LOGI(TAG, "UART RX initialized, waiting for data...");
	
	while(1){
	// Read data from UART.
	const uart_port_t uart_num = UART_NUM_1;
	uint8_t data[129];
	int length=0;
	ESP_ERROR_CHECK(uart_get_buffered_data_len(uart_num, (size_t*)&length));
	
   if(length>128) {
	length = 128;
   }
 if (length > 0) {
        int real_length = uart_read_bytes(uart_num, data, length, pdMS_TO_TICKS(20));
        if (real_length > 0) {
            data[real_length] = '\0';
            ESP_LOGI(TAG, "%s", data);
        }
    } else {
        vTaskDelay(pdMS_TO_TICKS(10));  // yield to IDLE0, let the watchdog reset
    }
 }
}
