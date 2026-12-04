
#include <xc.h>
#include "uart.h"

void init_uart(unsigned long baud)
{
    /* Configure UART pins */
    TRISC6 = 0;     // TX pin as output
    TRISC7 = 1;     // RX pin as input

    /* Configure asynchronous UART */
    SYNC = 0;       // Asynchronous mode
    BRGH = 1;       // High-speed baud rate

    /* Calculate baud rate */
    SPBRG = (unsigned char)
            ((FOSC / (16UL * baud)) - 1UL);

    /* Enable UART transmitter */
    TXEN = 1;

    /* Enable serial port */
    SPEN = 1;

    /* Enable continuous reception */
    CREN = 1;
}

unsigned char getchar(void)
{
    /* Wait until data is received */
    while (RCIF == 0)
    {
        continue;
    }

    /* Read received data */
    return RCREG;
}

void putchar(unsigned char data)
{
    /* Wait until transmit register is empty */
    while (TXIF == 0)
    {
        continue;
    }

    /* Load data into transmit register */
    TXREG = data;
}

void puts(const char *s)
{
    while (*s)
    {
        putchar(*s++);
    }
}
