//lcd.h
#include "types.h"
void WriteLCD(u8 dat);
void CmdLCD(u8 cmd);
void CharLCD(u8 asciival);
void InitLCD(void);
void StrLCD(s8 *);
void u32LCD(u32);
void s32LCD(s32);
void F32LCD(f32,u8);
//void BuildCGRAM(u8*,u8);
void BuildCGRAM(const u8 *p, u8 nBytes);
