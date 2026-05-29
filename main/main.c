#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/uart.h"
#include "driver/gpio.h"

#define UART_PORT_NUM  UART_NUM_2
#define UART_TX_PIN    GPIO_NUM_17
#define UART_RX_PIN    GPIO_NUM_16
#define UART_BUF_SIZE  1024

void uart_init(void)
{
    uart_config_t uart_config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

uart_param_config(UART_PORT_NUM, &uart_config);
uart_set_pin(UART_PORT_NUM,UART_TX_PIN,UART_RX_PIN,UART_PIN_NO_CHANGE,UART_PIN_NO_CHANGE);
uart_driver_install(UART_PORT_NUM, UART_BUF_SIZE,0,0,NULL,0);
}

void app_main(void)
{
    uart_init();

    while (1)
    {
        const char *message = "Hello, Arduino!\n";
        uart_write_bytes(UART_PORT_NUM, message, strlen(message));
        printf("Sent: %s", message);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}