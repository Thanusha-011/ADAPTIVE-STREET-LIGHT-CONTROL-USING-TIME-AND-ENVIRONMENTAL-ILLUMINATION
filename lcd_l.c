//lcd.c
#include "types.h"
#include <LPC21xx.h>
#include "defines_l.h"
#include "lcd_defines_l.h"
#include "delay_l.h"
#include "lcd_l.h"

void WriteLCD(u8 dat)
{
    IOCLR0 = (0xFF << LCD_DATA);
    IOSET0 = ((u32)dat << LCD_DATA);
    IOCLR0 = 1 << LCD_RW;
    IOSET0 = 1 << LCD_EN;
    delay_us(1);
    IOCLR0 = 1 << LCD_EN;
    delay_ms(2);
}

void CmdLCD(u8 cmd)
{
    IOCLR0 = 1 << LCD_RS;
    WriteLCD(cmd);
}

void CharLCD(u8 asciival)
{
    IOSET0 = 1 << LCD_RS;
    WriteLCD(asciival);
}

void InitLCD(void)
{
    IODIR0 |= ((0XFF << LCD_DATA) | (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_EN));

    delay_ms(15);
    CmdLCD(0x30);
    delay_ms(4);
    delay_us(100);
    CmdLCD(0x30);
    delay_us(100);
    CmdLCD(0x30);
    CmdLCD(MODE_8BIT_2LINE);
    CmdLCD(DSP_ON_CUR_BLINK);
    CmdLCD(CLEAR_LCD);
    CmdLCD(SHIFT_CUR_RIGHT);
}

void StrLCD(s8 *s)
{
    while(*s)
        CharLCD(*s++);
}

void u32LCD(u32 n)
{
    u8 a[10];
    s32 i=0;

    if(n==0)
    {
        CharLCD('0');
    }
    else
    {
        while(n>0)
        {
            a[i]=(n%10)+48;
            n/=10;
            i++;
        }

        for(--i;i>=0;i--)
        {
            CharLCD(a[i]);
        }
    }
}

void s32LCD(s32 sn)
{
    if(sn<0)
    {
        CharLCD('-');
        sn=-sn;
    }

    u32LCD(sn);
}

void F32LCD(f32 fN,u8 nDP)
{
    u32 n,i;

    if(fN<0.0)
    {
        CharLCD('-');
        fN=-fN;
    }

    n=fN;
    u32LCD(n);
    CharLCD('.');

    for(i=0;i<nDP;i++)
    {
        fN=(fN-n)*10;
        n=fN;
        CharLCD(n+48);
    }
}

void BuildCGRAM(const u8 *p,u8 nBytes)
{
    u32 i;

    CmdLCD(GOTO_CGRAM_START);
    IOSET0 = 1 << LCD_RS;
    IOCLR0 = 1 << LCD_RW;

    for(i=0; i<nBytes; i++)
    {
        WriteLCD(p[i]);
    }

    CmdLCD(GOTO_LINE1_POS0);
}
