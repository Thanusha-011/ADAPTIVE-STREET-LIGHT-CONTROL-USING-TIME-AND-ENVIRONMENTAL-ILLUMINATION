//kpm.c
#include <LPC21xx.h>
#include "types.h"
#include "defines_l.h"
#include "kpm_defines.h"
#include "lcd_l.h"
#include "lcd_defines_l.h"
#include "delay_l.h"

u8 kpmLUT[][4]={
    {'7','8','9','/'},
    {'4','5','6','*'},
    {'1','2','3','-'},
    {'C','0','=','+'}
};

void InitKPM(void)
{
    WRITENIBBLE(IODIR1,ROW0,0XF);
}

u8 Colscan(void)
{
    u8 t;
    t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
    return t;
}

u8 RowCheck(void)
{
    u8 r;
    for(r=0;r<4;r++)
    {
        WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
        if(!Colscan())
            break;
    }
    WRITENIBBLE(IOPIN1,ROW0,0);
    return r;
}

u8 ColCheck(void)
{
    u8 c;
    for(c=0;c<4;c++)
    {
        if(READBIT(IOPIN1,COL0+c)==0)
            break;
    }
    return c;
}

u8 keyscan(void)
{
    u8 r,c,keyV;
    while(Colscan());
    r=RowCheck();
    c=ColCheck();
    keyV=kpmLUT[r][c];
    return keyV;
}

void ReadTime(u32 *num,u8 *lastKey)
{
    u32 cnt=0;
    u32 num2=0;

    while(1)
    {
        *lastKey=keyscan();

        if(((*lastKey>='0' && *lastKey<='9'))&&(cnt<2))
        {
            num2=(num2*10)+(*lastKey-'0');
            CmdLCD(GOTO_LINE1_POS0+cnt++ +14);
            CharLCD(*lastKey);
            *num=num2;
            while(Colscan()==0);
        }
        else
        {
            if(*lastKey=='C')
            {
                CmdLCD(CLEAR_LCD);
                cnt=0;
                *num=0;
                num2=0;
            }
            else if(*lastKey=='*' && cnt>0)
            {
                num2=num2/10;
                --cnt;
                CmdLCD(GOTO_LINE2_POS0+cnt+14);
                CharLCD(' ');
                *num=num2;
            }
            else if(*lastKey=='=')
            {
                break;
            }

            while(Colscan()!=0);
        }
    }
}

void ReadYear(u32 *num,u8 *lastKey)
{
    u32 cnt=0;
    u32 num2=0;

    while(1)
    {
        *lastKey=keyscan();

        if(((*lastKey>='0' && *lastKey<='9'))&&(cnt<4))
        {
            num2=(num2*10)+(*lastKey-'0');
            CmdLCD(GOTO_LINE1_POS0+cnt++ +10);
            CharLCD(*lastKey);
            *num=num2;
            while(Colscan()==0);
        }
        else
        {
            if(*lastKey=='C')
            {
                CmdLCD(CLEAR_LCD);
                cnt=0;
                *num=0;
                num2=0;
            }
            else if(*lastKey=='*' && cnt>0)
            {
                num2=num2/10;
                --cnt;
                CmdLCD(GOTO_LINE2_POS0+cnt+10);
                CharLCD(' ');
                *num=num2;
            }
            else if(*lastKey=='=')
            {
                break;
            }

            while(Colscan()==0);
        }
    }
}
