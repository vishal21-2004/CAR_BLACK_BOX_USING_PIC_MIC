
/*
 * File: dashboard.c
 */

#include <xc.h>
#include "main.h"

unsigned char clock_reg[3];
char speed[3] = {0};

char *event[] = {
    "ON", "GN", "G1", "G2", "G3", "G4", "GR", "C "
};

int pos = 0;
unsigned int adc_val;

void dashboard(unsigned char key)
{
    unsigned char new_event = 0;

    clcd_print(" TIME     EV  SP", LINE1(0));

    // Display time
    get_time(clock_reg);
    display_time(clock_reg);

    clcd_print("  ", LINE2(8));

    // Handle gear events
    if (key == SW1)
    {
        if (pos == 7)
            pos = 1;

        if (pos < 6)
        {
            pos++;
            new_event = 1;
        }
    }
    else if (key == SW2)
    {
        if (pos == 7)
            pos = 1;

        if (pos > 1)
        {
            pos--;
            new_event = 1;
        }
    }
    else if (key == SW3)
    {
        pos = 7;
        new_event = 1;
    }

    // Display event
    clcd_print(event[pos], LINE2(10));

    // Read ADC and convert into speed (00-99)
    adc_val = (read_adc(CHANNEL0) * 99UL) / 1023;

    speed[0] = (char)((adc_val / 10) % 10 + '0');
    speed[1] = (char)(adc_val % 10 + '0');
    speed[2] = '\0';

    // Display speed
    clcd_print(speed, LINE2(14));

    // Store only when a new event occurs
    if (new_event)
    {
        store_event(clock_reg, event[pos], speed);
    }
}
