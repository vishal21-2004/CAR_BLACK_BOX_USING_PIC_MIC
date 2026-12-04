
#include <xc.h>

void init_timer2(void)
{
    // Stop Timer2
    T2CON = 0x00;

    // Prescaler 1:16
    T2CKPS0 = 1;
    T2CKPS1 = 1;

    // Postscaler 1:10
    TOUTPS0 = 1;
    TOUTPS1 = 0;
    TOUTPS2 = 0;
    TOUTPS3 = 1;

    // Period register
    PR2 = 249;

    // Clear timer register and flag
    TMR2 = 0;
    TMR2IF = 0;

    // Enable Timer2 interrupt
    TMR2IE = 1;

    // Enable interrupts
    PEIE = 1;
    GIE = 1;

    // Timer2 initially OFF
    TMR2ON = 0;
}
