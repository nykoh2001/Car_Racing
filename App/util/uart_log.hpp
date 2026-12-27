#ifndef UART_LOG_HPP
#define UART_LOG_HPP

#include <stdint.h>

/* USART1 (PA9 TX, PA10 RX), 115200 8N1, to the ST-LINK virtual COM port. */
bool uartLogInit();

/* printf of up to 95 characters. Only copies into a buffer that the USART1 interrupt
 * sends, so a task never waits for the UART. A line that does not fit is dropped.
 * Not for interrupts with a priority of 0..4, which the critical section does not stop. */
void uartLog(const char* format, ...) __attribute__((format(printf, 1, 2)));

uint32_t uartLogDrops();

/* For fatal errors with interrupts off: sends the buffer and then 'text' by polling. */
void uartLogPanic(const char* text);

#endif
