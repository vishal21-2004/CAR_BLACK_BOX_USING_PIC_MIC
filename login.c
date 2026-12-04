
/*
 * File: login.c
 * Project: Car Black Box
 *
 * Purpose:
 * This file handles password authentication.
 * It reads the password from external EEPROM,
 * accepts password input through SW1 and SW2,
 * verifies the password and blocks the user
 * for 30 seconds after 3 incorrect attempts.
 */

#include <xc.h>
#include <string.h>

#include "main.h"
#include "login.h"
#include "external_eeprom.h"

/* Login configuration */
#define PASSWORD_LENGTH  4
#define MAX_ATTEMPTS     3
#define PASSWORD_ADDR    100

/* Stores the original password read from EEPROM */
static char original_pass[PASSWORD_LENGTH + 1];

/* Stores the password entered by the user */
static char user_pass[PASSWORD_LENGTH + 1];

/* Tracks the current password position */
static unsigned char i = 0;

/* Counts the number of incorrect password attempts */
static unsigned char attempts = 0;

/* Indicates whether a fresh password entry is required */
static unsigned char new_entry = 0;

/* Variables shared with the Timer2 ISR */
volatile unsigned char remaining_seconds = 0;
volatile unsigned char timer2_ticks = 0;

/* Private function declaration */
static void load_password(void);


/*
 * Function: display_login_screen()
 * Purpose: Clears the LCD and displays the password entry screen.
 */
static void display_login_screen(void)
{
    /* Clear both LCD lines */
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));

    /* Display password prompt and four input positions */
    clcd_print("Enter Password", LINE1(0));
    clcd_print("____", LINE2(6));
}


/*
 * Function: init_login()
 * Purpose: Initializes the login module before password entry.
 */
void init_login(void)
{
    /* Reset password index and incorrect attempt counter */
    i = 0;
    attempts = 0;
    new_entry = 0;

    /* Read the correct password from external EEPROM */
    load_password();

    /* Reset lockout countdown variables */
    remaining_seconds = 0;
    timer2_ticks = 0;

    /* Ensure Timer2 is stopped during login initialization */
    T2CONbits.TMR2ON = 0;

    /* Clear any previously entered password */
    memset(user_pass, '\0', sizeof(user_pass));

    /* Display the login screen */
    display_login_screen();
}


/*
 * Function: login()
 * Purpose:
 * Accepts keypad input, checks the entered password
 * and manages incorrect attempts and lockout.
 *
 * Return:
 * 1 - Password is correct.
 * 0 - Password is incorrect or entry is incomplete.
 */
unsigned char login(unsigned char key)
{
    unsigned char remaining;

    /* Check whether the maximum incorrect attempts are reached */
    if (attempts >= MAX_ATTEMPTS)
    {
        /* Display blocked message and remaining lockout time */
        clcd_print("User Blocked", LINE1(0));
        clcd_print("Seconds left:", LINE2(0));

        /* Convert remaining seconds into two ASCII digits */
        clcd_putch((remaining_seconds / 10) + '0', LINE2(13));
        clcd_putch((remaining_seconds % 10) + '0', LINE2(14));

        /* Check whether the 30-second lockout is completed */
        if (remaining_seconds == 0)
        {
            /* Stop Timer2 after countdown completion */
            T2CONbits.TMR2ON = 0;

            /* Reset login-related variables */
            attempts = 0;
            i = 0;
            new_entry = 0;
            timer2_ticks = 0;

            /* Clear the previous password */
            memset(user_pass, '\0', sizeof(user_pass));

            /* Allow the user to enter the password again */
            display_login_screen();
        }

        /* Do not allow password entry while blocked */
        return 0;
    }

    /* Accept password input only from SW1 and SW2 */
    if (key == SW1 || key == SW2)
    {
        /* Start a fresh entry after an incorrect password */
        if (new_entry)
        {
            i = 0;

            /* Clear the previous password */
            memset(user_pass, '\0', sizeof(user_pass));

            /* Display a fresh password entry screen */
            display_login_screen();

            /* Clear the fresh-entry flag */
            new_entry = 0;
        }

        /* Accept only four password characters */
        if (i < PASSWORD_LENGTH)
        {
            if (key == SW1)
            {
                /* SW1 represents binary digit 1 */
                user_pass[i] = '1';
            }
            else
            {
                /* SW2 represents binary digit 0 */
                user_pass[i] = '0';
            }

            /* Display '*' instead of the actual password digit */
            clcd_putch('*', LINE2(6 + i));

            /* Move to the next password position */
            i++;
        }
    }

    /* Verify password after all four characters are entered */
    if (i == PASSWORD_LENGTH)
    {
        /* Add null terminator to make user_pass a valid C string */
        user_pass[i] = '\0';

        /* Compare entered password with the original password */
        if (strcmp(original_pass, user_pass) == 0)
        {
            /* Password matches: display success message */
            clcd_print("Password correct", LINE1(0));
            clcd_print("                ", LINE2(0));

            /* Inform main.c that login is successful */
            return 1;
        }
        else
        {
            /* Password does not match: increase incorrect attempts */
            attempts++;

            /* Reset password index and clear entered password */
            i = 0;
            memset(user_pass, '\0', sizeof(user_pass));

            /* Check whether more attempts are available */
            if (attempts < MAX_ATTEMPTS)
            {
                /* Calculate the number of remaining attempts */
                remaining = MAX_ATTEMPTS - attempts;

                /* Display incorrect password message */
                clcd_print("Wrong password", LINE1(0));
                clcd_print("                ", LINE2(0));

                /* Display remaining attempts */
                clcd_print("Attempt left : ", LINE2(0));
                clcd_putch(remaining + '0', LINE2(15));

                /* Request a fresh password entry on the next key */
                new_entry = 1;
            }
            else
            {
                /* Three incorrect attempts: start 30-second lockout */
                remaining_seconds = 30;
                timer2_ticks = 0;

                /* Stop Timer2 before resetting its registers */
                T2CONbits.TMR2ON = 0;
                TMR2 = 0;
                TMR2IF = 0;

                /* Start Timer2 to generate the lockout countdown */
                T2CONbits.TMR2ON = 1;

                /* Display blocked message */
                clcd_print("User Blocked", LINE1(0));
                clcd_print("Seconds left:30", LINE2(0));
            }
        }
    }

    /* Return 0 when authentication is not successful */
    return 0;
}


/*
 * Function: load_password()
 * Purpose:
 * Reads the original password from EEPROM.
 * If EEPROM contains invalid data, writes default password 1010.
 */
static void load_password(void)
{
    unsigned char i;
    unsigned char valid = 1;

    /* Read four password characters from EEPROM */
    for (i = 0; i < PASSWORD_LENGTH; i++)
    {
        original_pass[i] = read_external_eeprom(PASSWORD_ADDR + i);

        /* Password must contain only '0' or '1' */
        if (original_pass[i] != '0' &&
            original_pass[i] != '1')
        {
            /* Mark password as invalid */
            valid = 0;
        }
    }

    /* Add null terminator to form a valid C string */
    original_pass[PASSWORD_LENGTH] = '\0';

    /* If EEPROM data is invalid, initialize default password */
    if (valid == 0)
    {
        /* Set default password to 1010 */
        strcpy(original_pass, "1010");

        /* Write default password into EEPROM */
        for (i = 0; i < PASSWORD_LENGTH; i++)
        {
            write_external_eeprom(PASSWORD_ADDR + i,
                                  original_pass[i]);
        }
    }
}
