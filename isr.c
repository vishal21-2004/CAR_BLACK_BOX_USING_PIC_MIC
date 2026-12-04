
#include <xc.h>

extern volatile unsigned char remaining_seconds;
extern volatile unsigned char timer2_ticks;

void __interrupt() isr(void)
{
    if (TMR2IF == 1)
    {
        timer2_ticks++;

        if (timer2_ticks >= 125)
        {
            timer2_ticks = 0;

            if (remaining_seconds > 0)
            {
                remaining_seconds--;
            }
        }

        TMR2IF = 0;
    }
}
    