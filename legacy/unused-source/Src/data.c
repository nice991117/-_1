#include "user.h"






volatile   u8   Data_a                   __attribute__((at(0x20000600)));
volatile   u8   Data_b                   __attribute__((at(0x20000610)));
volatile   u8   Data_c                   __attribute__((at(0x20000620)));




void     Set_Data(void)
{

  Data_a = 0XAA;
  Data_b = 0XBB;
  Data_c = 0XCC;

}




void     Clr_Data(void)
{

  Data_a = 0X00;
  Data_b = 0X00;
  Data_c = 0X00;

}


