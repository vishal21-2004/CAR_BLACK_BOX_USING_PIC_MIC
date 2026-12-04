
#include <xc.h>
#include "main.h"

/* Initialize the DS1307 RTC */
void init_ds1307(void)
{
    unsigned char dummy;

    /* Read seconds register */
    dummy = read_ds1307(SEC_ADDR);

    /* Clear bit 7 (CH bit) to enable the oscillator */
    dummy = dummy & 0x7F;

    /* Write updated value back to seconds register */
    write_ds1307(SEC_ADDR, dummy); // CH = 0
}

/* Read one byte from a DS1307 register */
unsigned char read_ds1307(unsigned char addr)
{
    unsigned char data;

    /* Generate I2C START condition */
    i2c_start();

    /* Select DS1307 in WRITE mode */
    i2c_write(SLAVE_WRITE);

    /* Select the RTC register address */
    i2c_write(addr);

    /* Generate repeated START condition */
    i2c_rep_start();

    /* Select DS1307 in READ mode */
    i2c_write(SLAVE_READ);

    /* Receive data from the selected register */
    data = i2c_read(0);

    /* Generate I2C STOP condition */
    i2c_stop();

    /* Return received data */
    return data;
}

/* Write one byte into a DS1307 register */
void write_ds1307(unsigned char addr, unsigned char data)
{
    /* Generate I2C START condition */
    i2c_start();

    /* Select DS1307 in WRITE mode */
    i2c_write(SLAVE_WRITE);

    /* Send register address */
    i2c_write(addr);

    /* Send data to that register */
    i2c_write(data);

    /* End I2C communication */
    i2c_stop();
}

/* Read hours, minutes and seconds from RTC */
void get_time(unsigned char *clock_reg)
{
    /* Read hour register (BCD format) */
    clock_reg[0] = read_ds1307(HOUR_ADDR);

    /* Read minute register (BCD format) */
    clock_reg[1] = read_ds1307(MIN_ADDR);

    /* Read second register (BCD format) */
    clock_reg[2] = read_ds1307(SEC_ADDR);
}

/* Convert BCD time into ASCII and display on CLCD */
void display_time(unsigned char *clock_reg)
{
    /* Buffer for HH:MM:SS and null character */
    char time[9];

    /* Convert hour tens digit into ASCII */
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';

    /* Convert hour units digit into ASCII */
    time[1] = (clock_reg[0] & 0x0F) + '0';

    /* Hour-minute separator */
    time[2] = ':';

    /* Convert minute tens digit into ASCII */
    time[3] = ((clock_reg[1] >> 4) & 0x07) + '0';

    /* Convert minute units digit into ASCII */
    time[4] = (clock_reg[1] & 0x0F) + '0';

    /* Minute-second separator */
    time[5] = ':';

    /* Convert second tens digit into ASCII */
    time[6] = ((clock_reg[2] >> 4) & 0x07) + '0';

    /* Convert second units digit into ASCII */
    time[7] = (clock_reg[2] & 0x0F) + '0';

    /* End the string */
    time[8] = '\0';

    /* Display time on second line of CLCD */
    clcd_print(time, LINE2(0));
}
