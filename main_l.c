//main
#include <LPC21xx.h>
#include "lcd_l.h"
#include "rtc_l.h"
#include "ldr_l.h"
#include "adc_l.h"
#include "lcd_defines_l.h"
#include "types.h"
#include "kpm_l.h"
#include "delay_l.h"
#include "int_l.h"
#include "defines_l.h"

#define LED 4

//u32 menu_flag;
u32 hour,min,sec,date,month,year,day,hr_start,hr_stop,min_start,min_stop;
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};

const u8 CgramLUT1[8]={0x00,0x0E,0X1F,0X1F,0X1F,0X0E,0X00,0X00};
u8 CgramLUT2[8]={0x00,0x0E,0X11,0X11,0X11,0X0E,0X00,0X00};
u32 Hr_START=18;
u32 Hr_STOP=6;
u32 MIN_START=0;
u32 MIN_STOP=0;
volatile u32 menu_flag = 0;
extern u16 adc;
extern f32 volt,Rldr,lux;

int main()
{
    IODIR0|=1<<LED;
    IOCLR0=1<<LED;

    RTC_Init();
    InitLCD();
    InitKPM();
    InitEINT0();

    SetRTCTimeInfo(20,44,0);
    SetRTCDateInfo(21,4,2026);
    SetRTCDay(TUE);

    while(1)
    {
        CmdLCD(DSP_ON_CUR_OFF);

        GetRTCTimeInfo(&hour,&min,&sec);
        DisplayRTCTime(hour,min,sec);

        GetRTCDateInfo(&date,&month,&year);
        DisplayRTCDate(date,month,year);

        GetRTCDay(&day);
        DisplayRTCDay(day);

        Read_LDR(&adc,&volt,&Rldr,&lux);

        if(Iswithintime()==1)
        {
            if(lux<300)
            {
                BuildCGRAM((u8*)CgramLUT1,8);
                CmdLCD(GOTO_LINE2_POS0+12);
                CharLCD(0);
                CmdLCD(GOTO_LINE2_POS0+13);
                StrLCD("ON ");
                IOSET0=1<<LED;
            }
            else
            {
                BuildCGRAM((u8*)CgramLUT2,8);
                CmdLCD(GOTO_LINE2_POS0+12);
                CharLCD(0);
                CmdLCD(GOTO_LINE2_POS0+13);
                StrLCD("OFF");
                IOCLR0=1<<LED;
            }
        }
        else
        {
            IOCLR0=1<<LED;
            CmdLCD(GOTO_LINE2_POS0+13);
            StrLCD("OFF");
        }

        if(menu_flag==1)
        {
            CmdLCD(CLEAR_LCD);
            EditMenu();
            CmdLCD(CLEAR_LCD);
            menu_flag=0;
        }
    }
}
