#ifndef SI_H
#define SI_H

#include "pico/stdlib.h"
#include "hardware/uart.h"

// === Public API ===

void si_init(uart_inst_t *uart, uint rx_pin, uint tx_pin, uint baud);
void si_set_fifo(uart_inst_t *uart, bool enabled);
void si_set_timeout(uart_inst_t *uart, uint timeout_ms);
char* si_read(uart_inst_t *uart);                 // return NULL if nothing
void si_send(uart_inst_t *uart, const char *data);

#endif
