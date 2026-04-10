#ifndef _BOOT_DATA_H
#define _BOOT_DATA_H

#include "base_types.h"

extern volatile u8   Data_a                   __attribute__((at(0x200005F0)));
extern volatile u8   Data_b                   __attribute__((at(0x200005F1)));
extern volatile u8   Bat_Leve                 __attribute__((at(0x200005F2)));
extern volatile u8   Out_Leve_Data            __attribute__((at(0x200005F3)));
extern volatile u8   Bat_Percent_Level_Buff   __attribute__((at(0x200005F4)));
extern volatile u32  Oil_Time_Data            __attribute__((at(0x200005F8)));

void Set_Data(void);
void Clr_Data(void);
u8   Deal_Data(void);

#endif
