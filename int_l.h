//int.h
#include <LPC21xx.h>

void InitEINT0(void);

void eint0_isr(void)__irq;
