//kpm.h
#include "types.h"

void InitKPM(void);

u8 Colscan(void);

u8 Rowscan(void);

u8 Colcheck(void);

u8 Rowcheck(void);

u32 ReadNUM(void);

void ReadNum2(u32 *,u8 *);

u8 keyscan(void);

void ReadTime(u32 *,u8 *);

void ReadNums(u32 *,u8 *);

void ReadYear(u32 *,u8 *);
