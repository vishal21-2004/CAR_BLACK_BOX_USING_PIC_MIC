
#include <xc.h>
#include "external_eeprom.h"
#include "main.h"

#define RECORD_SIZE       10
#define EEPROM_CAPACITY   100
#define MAX_RECORDS       (EEPROM_CAPACITY / RECORD_SIZE)

unsigned int event_count = 0;

static unsigned char address = 0;

void store_event(const unsigned char *clock_reg,
                 const char *event_name,
                 const char *speed)
{
    unsigned char hour;
    unsigned char minute;
    unsigned char second;

    /* Convert BCD hours into ASCII */
    hour = clock_reg[0];

    write_external_eeprom(address++,
            ((hour >> 4) & 0x0F) + '0');

    write_external_eeprom(address++,
            (hour & 0x0F) + '0');

    /* Convert BCD minutes into ASCII */
    minute = clock_reg[1];

    write_external_eeprom(address++,
            ((minute >> 4) & 0x0F) + '0');

    write_external_eeprom(address++,
            (minute & 0x0F) + '0');

    /* Convert BCD seconds into ASCII */
    second = clock_reg[2];

    write_external_eeprom(address++,
            ((second >> 4) & 0x0F) + '0');

    write_external_eeprom(address++,
            (second & 0x0F) + '0');

    /* Store event */
    write_external_eeprom(address++, event_name[0]);
    write_external_eeprom(address++, event_name[1]);
    
    /* Store speed */
    write_external_eeprom(address++, speed[0]);
    write_external_eeprom(address++, speed[1]);

    /* Update event count */
    if (event_count < MAX_RECORDS)
    {
        event_count++;
    }

    /* Move to next record */
    if (address >= EEPROM_CAPACITY)
    {
        address = 0;
    }
    
    
}

/* =====================================================
 * CLEAR LOG FUNCTION
 * ===================================================== */

void clear_logs(void)
{
    /* Reset number of stored records */
    event_count = 0;

    /* Reset EEPROM write address */
    address = 0;
}
