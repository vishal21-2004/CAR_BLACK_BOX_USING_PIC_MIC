 
/*
 * File: menu.c
 * Project: Car Black Box
 */

#include <xc.h>
#include "main.h"
#include "menu.h"
#include "digital_keypad.h"
#include "external_eeprom.h"
#include "uart.h"
#include "ds1307.h"


#define MENU_COUNT  5
#define RECORD_SIZE 10

/* =====================================================
 * GLOBAL VARIABLES
 * ===================================================== */

/* Stores the total number of events saved in EEPROM */
extern unsigned int event_count;

/* Stores the currently selected menu option */
static unsigned char menu_pos = 0;

/* Indicates whether the user is viewing logs or menu */
static unsigned char view_mode = 0;

/* Stores the currently selected log number */
static unsigned int log_pos = 0;


/* Function declarations */
static void display_menu(void);
static void display_log(void);
static void view_log(unsigned char key);
static void download_log(void);

/* Set Time variables */
static unsigned char hours;
static unsigned char mins;
static unsigned char secs;

static unsigned char time_field = 0;
static unsigned char set_time_mode = 0;

/* Set Time function declarations */
static void init_set_time(void);
static void display_set_time(unsigned char blink);
static unsigned char set_time(unsigned char key);

/* =====================================================
 * MENU OPTIONS
 * ===================================================== */

/* List of available menu options */
static const char *menu_items[MENU_COUNT] =
{
    "View log",
    "Clear log",
    "Download log",
    "Set time",
    "Change password"
};


/* =====================================================
 * MENU DISPLAY LOGIC
 * ===================================================== */

/*
 * Displays two menu options on the CLCD.
 * The '*' symbol indicates the currently selected option.
 */
static void display_menu(void)
{
    /* Clear both LCD lines */
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));

    /* If the last option is selected */
    if (menu_pos == MENU_COUNT - 1)
    {
        clcd_print(menu_items[menu_pos - 1], LINE1(2));

        clcd_putch('*', LINE2(0));
        clcd_print(menu_items[menu_pos], LINE2(2));
    }
    else
    {
        /* Display selected option on the first line */
        clcd_putch('*', LINE1(0));
        clcd_print(menu_items[menu_pos], LINE1(2));

        /* Display next option on the second line */
        clcd_print(menu_items[menu_pos + 1], LINE2(2));
    }
}


/* =====================================================
 * MENU INITIALIZATION
 * ===================================================== */

/*
 * Initializes menu-related variables.
 * Called when entering the menu screen.
 */
void init_menu(void)
{
    menu_pos = 0;
    view_mode = 0;
    log_pos = 0;

    /* Display the first menu option */
    display_menu();
}


/* =====================================================
 * VIEW LOG DISPLAY LOGIC
 * ===================================================== */

/*
 * Reads one event record from external EEPROM
 * and displays it on the CLCD.
 *
 * EEPROM record format:
 * HH MM SS EV SP
 *
 * Total = 10 bytes
 */
static void display_log(void)
{
    unsigned char log[RECORD_SIZE];
    unsigned char address;
    unsigned char j;

    /* Display column headings */
    clcd_print("#  TIME   EV  SP", LINE1(0));

    /* Clear second LCD line */
    clcd_print("                ", LINE2(0));

    /* Check whether any records are available */
    if (event_count == 0)
    {
        clcd_print("No logs available", LINE1(0));
        clcd_print("                ", LINE2(0));
        return;
    }

    /* Calculate the starting EEPROM address */
    address = (unsigned char)(log_pos * RECORD_SIZE);

    /* Read all 10 bytes of the selected record */
    for (j = 0; j < RECORD_SIZE; j++)
    {
        log[j] = read_external_eeprom(address + j);
    }

    /* Display log number */
    clcd_putch((unsigned char)(log_pos + '0'), LINE2(0));

    /* Display time in HH:MM:SS format */
    clcd_putch(log[0], LINE2(2));
    clcd_putch(log[1], LINE2(3));
    clcd_putch(':', LINE2(4));

    clcd_putch(log[2], LINE2(5));
    clcd_putch(log[3], LINE2(6));
    clcd_putch(':', LINE2(7));

    clcd_putch(log[4], LINE2(8));
    clcd_putch(log[5], LINE2(9));

    /* Display event name */
    clcd_putch(log[6], LINE2(11));
    clcd_putch(log[7], LINE2(12));

    /* Display vehicle speed */
    clcd_putch(log[8], LINE2(14));
    clcd_putch(log[9], LINE2(15));
}


/* =====================================================
 * VIEW LOG NAVIGATION LOGIC
 * ===================================================== */

/*
 * SW1 -> Previous log
 * SW2 -> Next log
 * SW5 -> Return to main menu
 */
static void view_log(unsigned char key)
{
    if (key == SW1)
    {
        /* Move to previous log */
        if (log_pos > 0)
        {
            log_pos--;
            display_log();
        }
    }
    else if (key == SW2)
    {
        /* Move to next log */
        if (event_count > 0 && log_pos < event_count - 1)
        {
            log_pos++;
            display_log();
        }
    }
    else if (key == SW5)
    {
        /* Exit View Log and return to menu */
        view_mode = 0;
        display_menu();
    }
}


/* =====================================================
 * MAIN MENU SCROLLING AND SELECTION LOGIC
 * ===================================================== */

/*
 * SW1 -> Scroll up
 * SW2 -> Scroll down
 * SW4 -> Enter selected option
 * SW5 -> Return to dashboard
 *
 * Return values:
 * MENU_STAY -> Remain on current screen
 * MENU_BACK -> Return to dashboard
 * Other values -> Selected menu option
 */

/*
 * MAIN MENU SCROLLING AND SELECTION LOGIC
 *
 * SW1 -> Scroll up
 * SW2 -> Scroll down
 * SW4 -> Select menu option
 * SW5 -> Return to dashboard
 */


unsigned char menu(unsigned char key)
{
    /*
     * Check whether the user is currently viewing EEPROM logs.
     * If yes, handle keypad input using view_log().
     */
    if (view_mode)
    {
        view_log(key);
        return MENU_STAY;
    }

    /*
     * Check whether the user is currently setting RTC time.
     * If yes, handle keypad input using set_time().
     */
    if (set_time_mode)
    {
        return set_time(key);
    }

    /* =================================================
     * MENU SCROLLING LOGIC
     * ================================================= */

    /* SW1: Move selection to the previous menu option */
    if (key == SW1)
    {
        if (menu_pos > 0)
        {
            menu_pos--;
            display_menu();
        }
    }

    /* SW2: Move selection to the next menu option */
    else if (key == SW2)
    {
        if (menu_pos < MENU_COUNT - 1)
        {
            menu_pos++;
            display_menu();
        }
    }

    /* =================================================
     * MENU SELECTION LOGIC
     * ================================================= */

    /* SW4: Enter the selected menu option */
    else if (key == SW4)
    {
        /* Option 1: VIEW LOG */
        if (menu_pos == 0)
        {
            view_mode = 1;
            log_pos = 0;

            /* Display the first EEPROM record */
            display_log();

            return MENU_STAY;
        }

        /* Option 2: CLEAR LOG */
        else if (menu_pos == 1)
        {
            /* Clear previous LCD contents */
            clcd_print("                ", LINE1(0));
            clcd_print("                ", LINE2(0));

            /* Display clearing message */
            clcd_print("Logs are", LINE1(3));
            clcd_print("Clearing...", LINE2(2));

            /* Reset stored log count and EEPROM address */
            clear_logs();

            /* Wait for 2.5 seconds */
            __delay_ms(2500);

            /* Display the menu again */
            display_menu();

            return MENU_STAY;
        }

        /* Option 3: DOWNLOAD LOG */
        else if (menu_pos == 2)
        {
            /* Clear previous LCD contents */
            clcd_print("                ", LINE1(0));
            clcd_print("                ", LINE2(0));

            /* Display downloading message */
            clcd_print("Logs are", LINE1(3));
            clcd_print("Downloading...", LINE2(1));

            /* Send all stored records through UART */
            download_log();

            /* Display the menu again */
            display_menu();

            return MENU_STAY;
        }

        /* Option 4: SET TIME */
        else if (menu_pos == 3)
        {
            /* Read the current time from DS1307 RTC */
            init_set_time();

            /* Enable Set Time mode */
            set_time_mode = 1;

            /* Display the initial time on CLCD */
            display_set_time(1);

            return MENU_STAY;
        }

        /*
         * Other menu options:
         * Return the selected option number to main.c.
         */
        return menu_pos + 1;
    }

    /* =================================================
     * BACK TO DASHBOARD LOGIC
     * ================================================= */

    /* SW5: Exit menu and return to dashboard */
    else if (key == SW5)
    {
        return MENU_BACK;
    }

    /* No screen transition required */
    return MENU_STAY;
}

/* =====================================================
 * DOWNLOAD LOG FUNCTION
 * ===================================================== */

static void download_log(void)
{
    unsigned char i;
    unsigned char j;
    unsigned char address;
    unsigned char log[RECORD_SIZE];
    char data[20];

    /* Check whether records are available */
    if (event_count == 0)
    {
        puts("No logs available");
        puts("\r\n");
        return;
    }

    /* Send column headings */
    puts("#  TIME      EV  SP");
    puts("\r\n");

    /* Read and transmit all records */
    for (i = 0; i < event_count; i++)
    {
        /* Calculate EEPROM starting address */
        address = i * RECORD_SIZE;

        /* Read one complete record */
        for (j = 0; j < RECORD_SIZE; j++)
        {
            log[j] = read_external_eeprom(address + j);
        }

        /* Prepare log number */
        data[0] = i + '0';

        /* Prepare time */
        data[1] = ' ';
        data[2] = ' ';
        data[3] = log[0];
        data[4] = log[1];
        data[5] = ':';
        data[6] = log[2];
        data[7] = log[3];
        data[8] = ':';
        data[9] = log[4];
        data[10] = log[5];

        /* Prepare event */
        data[11] = ' ';
        data[12] = ' ';
        data[13] = log[6];
        data[14] = log[7];

        /* Prepare speed */
        data[15] = ' ';
        data[16] = ' ';
        data[17] = log[8];
        data[18] = log[9];

        data[19] = '\0';

        /* Send record through UART */
        puts(data);
        puts("\r\n");
    }
}

/* Convert BCD value into decimal */
static unsigned char bcd_to_decimal(unsigned char value)
{
    return (((value >> 4) & 0x0F) * 10) +
           (value & 0x0F);
}

/* Convert decimal value into BCD */
static unsigned char decimal_to_bcd(unsigned char value)
{
     return (unsigned char)(((value / 10) << 4) | (value % 10));
}

static void init_set_time(void)
{
    unsigned char temp;

    /* Read hours */
    temp = read_ds1307(HOUR_ADDR);
    hours = bcd_to_decimal(temp & 0x3F);

    /* Read minutes */
    temp = read_ds1307(MIN_ADDR);
    mins = bcd_to_decimal(temp & 0x7F);

    /* Read seconds */
    temp = read_ds1307(SEC_ADDR);
    secs = bcd_to_decimal(temp & 0x7F);

    /* Select hours initially */
    time_field = 0;

    /* Clear LCD only once */
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));

    /* Display heading once */
    clcd_print("Time (HH:MM:SS)", LINE1(0));
}




static void display_set_time(unsigned char blink)
{
    char time[9];

    /* Convert hours */
    time[0] = (hours / 10) + '0';
    time[1] = (hours % 10) + '0';
    time[2] = ':';

    /* Convert minutes */
    time[3] = (mins / 10) + '0';
    time[4] = (mins % 10) + '0';
    time[5] = ':';

    /* Convert seconds */
    time[6] = (secs / 10) + '0';
    time[7] = (secs % 10) + '0';

    time[8] = '\0';

    /* Blink only the selected field */
    if (blink == 0)
    {
        if (time_field == 0)
        {
            time[0] = ' ';
            time[1] = ' ';
        }
        else if (time_field == 1)
        {
            time[3] = ' ';
            time[4] = ' ';
        }
        else if (time_field == 2)
        {
            time[6] = ' ';
            time[7] = ' ';
        }
    }

    /* Update only the time */
    clcd_print(time, LINE2(4));
}



static unsigned char set_time(unsigned char key)
{
    static unsigned char blink = 1;

    /* SW1: Increment selected field */
    if (key == SW1)
    {
        if (time_field == 0)
        {
            hours++;

            if (hours > 23)
                hours = 0;
        }
        else if (time_field == 1)
        {
            mins++;

            if (mins > 59)
                mins = 0;
        }
        else if (time_field == 2)
        {
            secs++;

            if (secs > 59)
                secs = 0;
        }
    }

    /* SW2: Move to the next field */
    else if (key == SW2)
    {
        time_field++;

        if (time_field > 2)
            time_field = 0;
    }

    /* SW4: Save time in RTC */
    else if (key == SW4)
    {
        write_ds1307(HOUR_ADDR, decimal_to_bcd(hours));
        write_ds1307(MIN_ADDR, decimal_to_bcd(mins));
        write_ds1307(SEC_ADDR, decimal_to_bcd(secs));

        /* Exit Set Time mode */
        set_time_mode = 0;

        /* Return to dashboard */
        return MENU_BACK;
    }

    /* SW5: Cancel without saving */
    else if (key == SW5)
    {
        set_time_mode = 0;

        /* Return to main menu */
        display_menu();

        return MENU_STAY;
    }

    /* Toggle blink state */
    blink = !blink;

    /* Display updated time */
    display_set_time(blink);

    /* Blink interval */
    __delay_ms(250);

    return MENU_STAY;
}