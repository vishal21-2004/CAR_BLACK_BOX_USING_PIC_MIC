
/*
 * File: uart.h
 */

#ifndef UART_H
#define UART_H

#include "config.h"

/* UART initialization */
void init_uart(unsigned long baud);

/* UART receive and transmit functions */
unsigned char getchar(void);
void putchar(unsigned char data);
void puts(const char *s);

#endif
