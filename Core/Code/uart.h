#ifndef CODE_UART_H_
#define CODE_UART_H_

#include <stdint.h>

void uart_init(void);
void uart_transmit_buffer(uint8_t buffer[]);
void uart_write();

#endif /* CODE_UART_H_ */
