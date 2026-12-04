#include <xc.h>
#include "main.h"

void init_digital_keypad(void)
{
    KEYPAD_PORT_DDR = KEYPAD_PORT_DDR | INPUT_LINES;
}

unsigned char read_digital_keypad(unsigned char mode)
{
    static unsigned char once = 1;
    unsigned char key;

    if (mode == LEVEL_DETECTION)
    {
        return KEYPAD_PORT & INPUT_LINES;
    }
    else
    {
        key = KEYPAD_PORT & INPUT_LINES;

        if ((key != ALL_RELEASED) && once)
        {
            __delay_ms(20);

            key = KEYPAD_PORT & INPUT_LINES;

            if (key != ALL_RELEASED)
            {
                once = 0;
                return key;
            }
        }
        else if (key == ALL_RELEASED)
        {
            __delay_ms(20);

            if ((KEYPAD_PORT & INPUT_LINES) == ALL_RELEASED)
            {
                once = 1;
            }
        }
    }

    return ALL_RELEASED;
}