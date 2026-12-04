
/*
 * File: change_password.c
 * Project: Car Black Box
 */

#include <xc.h>
#include <string.h>

#include "main.h"
#include "change_password.h"
#include "external_eeprom.h"

/* Password configuration */
#define PASSWORD_ADDR      100
#define PASSWORD_LENGTH    4

/* Change password states */
#define ENTER_NEW_PASSWORD     0
#define CONFIRM_PASSWORD       1
#define DISPLAY_RESULT         2

/* Password buffers */
static char new_password[PASSWORD_LENGTH + 1];
static char confirm_password[PASSWORD_LENGTH + 1];

/* State variables */
static unsigned char state;
static unsigned char index;
static unsigned char result;


/* Initialize change password operation */
void init_change_password(void)
{
    unsigned char i;

    index = 0;
    state = ENTER_NEW_PASSWORD;
    result = 0;

    for (i = 0; i < PASSWORD_LENGTH + 1; i++)
    {
        new_password[i] = '\0';
        confirm_password[i] = '\0';
    }

    clcd_print("Enter New Pass", LINE1(0));
    clcd_print("                ", LINE2(0));
}


/* Save password into external EEPROM */
static void save_password(void)
{
    unsigned char i;

    for (i = 0; i < PASSWORD_LENGTH; i++)
    {
        write_external_eeprom(PASSWORD_ADDR + i,
                              new_password[i]);
    }
}


/* Handle password entry */
unsigned char change_password(unsigned char key)
{
    unsigned char i;

    /* Cancel and return to menu */
    if (key == SW5)
    {
        return 1;
    }

    /* State 0: Enter new password */
    if (state == ENTER_NEW_PASSWORD)
    {
        if (key == SW1 || key == SW2)
        {
            if (key == SW1)
            {
                new_password[index] = '1';
            }
            else
            {
                new_password[index] = '0';
            }

            clcd_putch('*', LINE2(6 + index));

            index++;

            /* Four digits entered */
            if (index == PASSWORD_LENGTH)
            {
                new_password[index] = '\0';

                index = 0;
                state = CONFIRM_PASSWORD;

                clcd_print("Re-enter Pass", LINE1(0));
                clcd_print("                ", LINE2(0));
            }
        }
    }

    /* State 1: Confirm new password */
    else if (state == CONFIRM_PASSWORD)
    {
        if (key == SW1 || key == SW2)
        {
            if (key == SW1)
            {
                confirm_password[index] = '1';
            }
            else
            {
                confirm_password[index] = '0';
            }

            clcd_putch('*', LINE2(6 + index));

            index++;

            /* Four confirmation digits entered */
            if (index == PASSWORD_LENGTH)
            {
                confirm_password[index] = '\0';

                if (strcmp(new_password,
                           confirm_password) == 0)
                {
                    save_password();

                    clcd_print("Password Changed", LINE1(0));
                    clcd_print("Successfully", LINE2(0));
                }
                else
                {
                    clcd_print("Password Failed", LINE1(0));
                    clcd_print("Mismatch", LINE2(0));
                }

                state = DISPLAY_RESULT;
                result = 1;
            }
        }
    }

    /* State 2: Show result and return to menu */
    else if (state == DISPLAY_RESULT)
    {
        return 1;
    }

    /* Wait before returning to menu after result */
    if (result)
    {
        __delay_ms(1500);
        return 1;
    }

    return 0;
}
