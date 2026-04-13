#include "base_types.h"
#include "main.h"
#include "boot_data.h"
#include "baterry.h"
#include "out.h"

volatile u8   Data_a                   __attribute__((at(0x200005F0)));
volatile u8   Data_b                   __attribute__((at(0x200005F1)));
volatile u8   Bat_Leve                 __attribute__((at(0x200005F2)));
volatile u8   Out_Leve_Data            __attribute__((at(0x200005F3)));
static volatile u8 g_boot_data_reserved_5f4 __attribute__((at(0x200005F4)));
volatile u32  Oil_Time_Data            __attribute__((at(0x200005F8)));

void Set_Data(void)
{
  Data_a = 0XAA;
  Data_b = 0XBB;
  Oil_Time_Data = BatInfo.Oil_Time;
  Out_Leve_Data = Out_Mode;
}

void Clr_Data(void)
{
  Data_a = 0X00;
  Data_b = 0X00;
}
