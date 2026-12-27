#ifndef UART_LOG_HPP
#define UART_LOG_HPP

/* USART1 (PA9 TX, PA10 RX), 115200 8N1, to the ST-LINK virtual COM port. */
bool uartLogInit();

/* Blocking printf, up to 95 characters. Safe to call from several tasks, not from interrupts. */
void uartLog(const char* format, ...) __attribute__((format(printf, 1, 2)));

#endif
