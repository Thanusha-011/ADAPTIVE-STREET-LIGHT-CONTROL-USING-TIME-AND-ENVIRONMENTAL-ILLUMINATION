//rtc.c
#include <LPC21xx.h>
#include "rtc_l.h"
#include "lcd_l.h"
#include "lcd_defines_l.h"
#include "delay_l.h"
#include "kpm_l.h"

extern u32 hour,min,sec,date,month,year,day,hr_start,hr_stop,min_start,min_stop;

s8 week[][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};
extern u32 Hr_START,Hr_STOP,MIN_START,MIN_STOP;
u8 lastKey;

//#include "lcd.h"
//#include "lcd_defines.h"

#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)

#define PREINT_VAL ((int) ((PCLK/32768)-1))
#define PREFRAC_VAL (PCLK-((PREINT_VAL+1)*32768))

#define RTC_ENABLE (1<<0)
#define RTC_RESET (1<<1)
#define RTC_CLKSRC (1<<4)

#define LPC2129 0
#define LPC2148 1
#define CPU LPC2148

void RTC_Init(void)
{
    CCR=RTC_RESET;
    #if(CPU==LPC2129)
    PREINT=PREINT_VAL;
    PREFRAC=PREFRAC_VAL;
    CCR=RTC_ENABLE;
    #elif(CPU==LPC2148)
    CCR=RTC_ENABLE | RTC_CLKSRC;
    #endif
}

void GetRTCTimeInfo(u32 *hour,u32 *minute,u32 *second)
{
    *hour=HOUR;
    *minute=MIN;
    *second=SEC;
}

void DisplayRTCTime(u32 hour,u32 minute,u32 second)
{
    CmdLCD(GOTO_LINE1_POS0);
    CharLCD((hour/10)+48);
    CharLCD((hour%10)+48);
    CharLCD(':');
    CharLCD((minute/10)+0x30);
    CharLCD((minute%10)+0x30);
    CharLCD(':');
    CharLCD((second/10)+'0');
    CharLCD((second%10)+'0');
}

void GetRTCDateInfo(u32 *date,u32 *month,u32 *year)
{
    *date=DOM;
    *month=MONTH;
    *year=YEAR;
}

void DisplayRTCDate(u32 date,u32 month,u32 year)
{
    CmdLCD(GOTO_LINE2_POS0);
    CharLCD((date/10)+48);
    CharLCD((date%10)+48);
    CharLCD('/');
    CharLCD((month/10)+0x30);
    CharLCD((month%10)+0x30);
    CharLCD('/');
    u32LCD(year);
}

void SetRTCTimeInfo(u32 hour,u32 minute,u32 second)
{
    HOUR=hour;
    MIN=minute;
    SEC=second;
}

void SetRTCDateInfo(u32 date,u32 month,u32 year)
{
    DOM=date;
    MONTH=month;
    YEAR=year;
}

void GetRTCDay(u32 *day)
{
    *day=DOW;
}

void DisplayRTCDay(u32 day)
{
    CmdLCD(GOTO_LINE1_POS0+11);
    StrLCD(week[day]);
}

void SetRTCDay(u32 day)
{
    DOW=day;
}

void RTC_EDIT()
{
    u8 key;

    while(1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("1.H 2.M 3.S 4.D");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("5.m 6.Y 7.d 8.E");

        key=keyscan();
        delay_ms(300);

        if(key=='1')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter hour");
            delay_ms(500);
            ReadTime(&hour,&lastKey);

            if(hour<=23)
            {
                HOUR=hour;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("hour saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid ");
                delay_ms(500);
            }
        }

        if(key=='2')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter min");
            delay_ms(500);
            ReadTime(&min,&lastKey);

            if(min<=59)
            {
                MIN=min;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("min saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid ");
                delay_ms(500);
            }
        }

        if(key=='3')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter sec");
            ReadTime(&sec,&lastKey);

            if(sec<=59)
            {
                SEC=sec;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("seconds saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }

        if(key=='4')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter date");
            ReadTime(&date,&lastKey);

            if(date<=31)
            {
                DOM=date;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Date saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }

        if(key=='5')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter mon");
            delay_ms(500);
            ReadTime(&month,&lastKey);

            if(month<=12)
            {
                MONTH=month;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("MONTH saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }

        if(key=='6')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter YEAR");
            ReadYear(&year,&lastKey);

            if(year<=4095)
            {
                YEAR=year;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("year saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }

        if(key=='7')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter day");
            ReadTime(&day,&lastKey);

            if(day<=6)
            {
                DOW=day;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("day saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }

        if(key=='8')
        {
            return;
        }
    }
}

void SCHEDULE_EDIT()
{
    u8 key;

    while(1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("1.HrS 2.MnS 3.E");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("4.Hrs 5.Mns");

        key=keyscan();
        delay_ms(300);

        if(key=='1')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter HrSTART");
            delay_ms(500);
            ReadTime(&hr_start,&lastKey);

            if(hr_start>=16 && hr_start<=23)
            {
                Hr_START=hr_start;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("hr_start saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }

        if(key=='2')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter MINSTART");
            delay_ms(500);
            ReadTime(&min_start,&lastKey);

            if(min_start>0 && min_start<=59)
            {
                MIN_START=min_start;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("minstart saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }

        if(key=='3')
        {
            return;
        }

        if(key=='4')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter HrSTOP");
            delay_ms(500);
            ReadTime(&hr_stop,&lastKey);

            if(hr_stop>=5 && hr_stop<=7)
            {
                Hr_STOP=hr_stop;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("hrstop saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }

        if(key=='5')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter MINSTOP");
            delay_ms(500);
            ReadTime(&min_stop,&lastKey);

            if(min_stop>0 && min_stop<=59)
            {
                MIN_STOP=min_stop;
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("min_stop saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }
    }
}

void EditMenu()
{
    u8 key;

    StrLCD("1.RTC_EDIT 3.E");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("2.SCHEDULE_EDIT");

    while(Colscan()!=0)
        key=keyscan();

    delay_ms(300);

    if(key=='1')
    {
        CmdLCD(CLEAR_LCD);
        delay_ms(300);
        RTC_EDIT();
    }

    if(key=='2')
    {
        CmdLCD(CLEAR_LCD);
        delay_ms(300);
        SCHEDULE_EDIT();
    }

    if(key=='3')
    {
        return;
    }
}

unsigned int Iswithintime(void)
{
    unsigned int currentMinutes;
    unsigned int startMinutes;
    unsigned int endMinutes;

    currentMinutes=(HOUR*60)+MIN;

    startMinutes=(Hr_START*60)+MIN_START;
    endMinutes=(Hr_STOP*60)+MIN_STOP;

    if(startMinutes<endMinutes)
    {
        if(currentMinutes>=startMinutes && currentMinutes<endMinutes)
            return 1;
    }
    else if(startMinutes>endMinutes)
    {
        if(currentMinutes>=startMinutes || currentMinutes<endMinutes)
            return 1;
    }

    return 0;
}
