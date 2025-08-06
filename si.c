/*
MIT License

Copyright (c) 2025 Sayan Basu Mazumder

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the “Software”), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/


#include "si.h"
#include <string.h>
#include <stdio.h>

#define SI_MAX_LEN 128 //max length for input string 

char buffer[SI_MAX_LEN];
int inde = 0;

uint time = 20; // time limit for receiving the data from uart


typedef struct {
    bool active;
    uint timeout_ms;       
    bool fifo_enabled;
} SiPortState;


static SiPortState si_ports[2] = {
    { .active = false, .timeout_ms = 0, .fifo_enabled = true },
    { .active = false, .timeout_ms = 0, .fifo_enabled = true }
};

static int _get_uart_index(uart_inst_t *uart) {
    return (uart == uart0) ? 0 : 1;
}

void si_init(uart_inst_t *uart, uint rx_pin, uint tx_pin, uint baud) {
    int idx = _get_uart_index(uart);
    si_ports[idx].active = true;

    uart_init(uart, baud);
    gpio_set_function(rx_pin, GPIO_FUNC_UART);
    gpio_set_function(tx_pin, GPIO_FUNC_UART);

    uart_set_fifo_enabled(uart, si_ports[idx].fifo_enabled);
}

void si_set_fifo(uart_inst_t *uart, bool enabled) {
    int idx = _get_uart_index(uart);
    si_ports[idx].fifo_enabled = enabled;
    uart_set_fifo_enabled(uart, enabled);
}

void si_set_timeout(uart_inst_t *uart, uint timeout_ms) {
    int idx = _get_uart_index(uart);
    si_ports[idx].timeout_ms = timeout_ms;  
}

char* si_read(uart_inst_t *uart) {
    int idx = _get_uart_index(uart);
    if (!si_ports[idx].active) return NULL;

    static char si_buffer[SI_MAX_LEN];  
    int i = 0;
    uint32_t start = to_ms_since_boot(get_absolute_time());


    while (i < SI_MAX_LEN - 1) {
        if (uart_is_readable(uart)) {
            char ch = uart_getc(uart);

            if (ch != '\n' && ch != '\r') {
                si_buffer[i++] = ch;
            } else {
                break;
            }
        }
        if (to_ms_since_boot(get_absolute_time()) - start > time) {
                break;
        }
    }

    si_buffer[i] = '\0';
    return si_buffer;
}


void si_send(uart_inst_t *uart, const char *data) {
    uart_puts(uart, data);
}
