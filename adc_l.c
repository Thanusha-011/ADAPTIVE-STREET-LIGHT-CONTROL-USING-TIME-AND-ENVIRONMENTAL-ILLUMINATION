//adc.c
#include "types.h"
#include <LPC21xx.h>
#include "adc_defines.h"
#include "delay_l.h"

void Init_ADC(void)
{
    PINSEL1&=~(0XFF<<((27-16)*2));
    PINSEL1|=AIN0_FUNC|AIN1_FUNC|AIN2_FUNC|AIN3_FUNC;
    ADCR|=(1<<PDN_BIT)|(CLKDIV_VAL<<CLKDIV_BITS);
}

void Read_ADC(u8 chNo,u16 *dVal,f32 *eAR)
{
    ADCR&=0XFFFFFF00;
    ADCR|=(1<<ADC_CONV_START_BIT)|(1<<chNo);
    delay_us(3);
    while(((ADDR>>DONE_BIT)&1)==0);
    ADCR&=~(1<<ADC_CONV_START_BIT);
    *dVal=((ADDR>>DIGITAL_DATA_BITS)&1023);
    *eAR=*dVal*(3.3/1023);
}
