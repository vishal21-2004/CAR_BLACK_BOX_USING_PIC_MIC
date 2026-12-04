
#include <xc.h>
#include "main.h"

/* Initialize the ADC module */
void init_adc(void)
{
    /* Select right justification for the ADC result */
    ADFM = 1;

    /* Enable the ADC module */
    ADON = 1;
}

/* Read the analog value from the selected ADC channel */
unsigned short read_adc(unsigned char channel)
{
    unsigned short adc_reg_val;

    /* Select the required ADC channel */
    ADCON0 = (unsigned char)((ADCON0 & 0xC7) | (channel << 3));

    /* Start ADC conversion */
    GO = 1;

    /* Wait until ADC conversion is complete */
    while (nDONE);

    /* Combine ADRESH and ADRESL to get the 10-bit result */
    adc_reg_val = ((unsigned short)ADRESH << 8) | ADRESL;

    /* Return the converted digital value */
    return adc_reg_val;
}
