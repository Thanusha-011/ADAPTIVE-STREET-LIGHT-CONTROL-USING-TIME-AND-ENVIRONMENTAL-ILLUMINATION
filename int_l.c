//int.c
#include <LPC21xx.h>
#include "types.h"

#define EINT0_PIN_FUNC  1
#define EINT0_VIC_CHNO  14

extern volatile u32 menu_flag;

void eint0_isr(void)__irq
{
    menu_flag = 1;

    EXTINT = (1 << 0);

    VICVectAddr = 0;
}

void InitEINT0(void)
{
    // Configure P0.16 as EINT0
    //PINSEL1 &= ~(3U << 0);
    //PINSEL1 |= (1U << 0);
	  // Configure P0.1 as EINT0
	  PINSEL0 &= ~(3U << 2);
    PINSEL0 |=  (3U << 2);

    // Falling-edge triggered
    EXTMODE |= (1 << 0);
    EXTPOLAR &= ~(1 << 0);

    // Configure VIC
    VICIntEnable = (1 << EINT0_VIC_CHNO);

    VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;

    VICVectAddr0 = (unsigned long)eint0_isr;
}
