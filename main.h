#ifndef MAIN_H
#define MAIN_H

#include "adc.h"
#include "digital_keypad.h"
#include "clcd.h"
#include "i2c.h"
#include "ds1307.h"
#include "uart.h"

void store_event(const unsigned char *time,
                 const char *event_name,
                 const char *speed);
void dashboard(unsigned char key);
void clear_logs(void);

#endif