/* UART Echo Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_board_manager_includes.h"
#include "sdkconfig.h"
#include "esp_log.h"

/**
 * This is an example which echos any data it receives on the RS232 port back to the sender,
 * with hardware flow control turned off. It does not use UART driver event queue.
 *
 * The port, pins and line settings come from the `uart_232` peripheral in
 * board_peripherals.yaml; the board manager installs the UART driver.
 */

// Peripheral name in board_peripherals.yaml
#define RS232_UART_PERIPH_NAME  "uart_232"
#define ECHO_TASK_STACK_SIZE    (CONFIG_EXAMPLE_TASK_STACK_SIZE)

static const char *TAG = "UART TEST";

#define BUF_SIZE (1024)

static void echo_task(void *arg)
{
    const uart_port_t uart_num = *(const uart_port_t *)arg;

    // Configure a temporary buffer for the incoming data
    uint8_t *data = (uint8_t *) malloc(BUF_SIZE);
    assert(data);

    while (1) {
        // Read data from the UART
        int len = uart_read_bytes(uart_num, data, (BUF_SIZE - 1), 20 / portTICK_PERIOD_MS);
        // Write data back to the UART
        uart_write_bytes(uart_num, (const char *) data, len);
        if (len) {
            data[len] = '\0';
            ESP_LOGI(TAG, "Recv str: %s", (char *) data);
        }
    }
}

void app_main(void)
{
    periph_uart_handle_t *uart = NULL;
    ESP_ERROR_CHECK(esp_board_periph_ref_handle(RS232_UART_PERIPH_NAME, (void **)&uart));
    ESP_ERROR_CHECK(uart ? ESP_OK : ESP_ERR_INVALID_STATE);
    ESP_LOGI(TAG, "RS232 echo on UART%d", uart->uart_num);

    static uart_port_t s_uart_num;
    s_uart_num = uart->uart_num;
    xTaskCreate(echo_task, "uart_echo_task", ECHO_TASK_STACK_SIZE, &s_uart_num, 10, NULL);
}
