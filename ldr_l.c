//ldr.c
#include <math.h>
#include "types.h"
#include "adc_l.h"
#include "lcd_l.h"

u16 dval,adc;
f32 eAR;
f32 volt,Rldr,lux;

void Read_LDR(u16 *adc,f32 *volt,f32 *Rldr,f32 *lux)
{
    static u32 flag=0;

    if(flag==0)
    {
        Init_ADC();
        flag=1;
    }

    Read_ADC(0,&dval,&eAR);

    *adc=dval;
    *volt=eAR;

    *Rldr=(10000.0f*(*volt))/(3.3f-(*volt));

    if(*Rldr>0)
    {
        *lux=10.0f*pow((12000.0f/(*Rldr)),(1.0f/0.7f));
    }
    else
    {
        *lux=1;
    }
}
