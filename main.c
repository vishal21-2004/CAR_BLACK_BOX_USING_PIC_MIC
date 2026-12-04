
/*
 * File: main.c
 * Project: Car Black Box
 */

#pragma config WDTE = OFF

#include <xc.h>
#include "main.h"
#include "login.h"
#include "digital_keypad.h"
#include "timer.h"
#include "ds1307.h"
#include "menu.h"
#include "change_password.h"

unsigned char menu_option;

void init_config(void)
{
    init_adc();
    init_clcd();
    init_digital_keypad();
    init_i2c(100000);
    init_ds1307();
    init_uart(9600);
    
    init_timer2();

}

void main(void)
{
    unsigned char key;
    unsigned char operation = 0;

    init_config();

    while (1)
    {
        key = read_digital_keypad(STATE);

        switch (operation)
        {
            case 0:
                /* Dashboard operation */

                if (key == SW4)
                {
                    operation = 1;
                    init_login();
                }
                else
                {
                    dashboard(key);
                }
                break;


            case 1:
                /* Login operation */

                if (login(key))
                {
                    operation = 2;
                    init_menu();
                }
                break;


            case 2:
                /* Main menu operation */

                menu_option = menu(key);

                if (menu_option == MENU_BACK)
                {
                    operation = 0;
                }
                else if (menu_option == MENU_PASSWORD)
                {
                    operation = 3;
                    init_change_password();
                }
                break;


            case 3:
                /* Change Password operation */

                if (change_password(key))
                {
                    operation = 2;
                    init_menu();
                }
                break;


            default:
                operation = 0;
                break;
        }
    }
}
