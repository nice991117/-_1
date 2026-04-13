#ifndef _OUT_H
#define _OUT_H

#include <stdint.h>

#include "base_types.h"

#define DUTY_MAX_VOLT 100
#define DUTY_MIN_VOLT 40

#define OUT_RMS_EN 0

extern volatile u8 R3_Ms;
extern u8 Out_Mode; /* 1:left, 2:right, 3:dual */
extern u8 Need_Change_Flag;
extern uint8_t Out_Led_Disp_En;

typedef struct
{
  uint8_t Out_Mos_Interrup_Ctr_Flag;
  uint16_t Out_Pwm_Duty_Temp;
  uint8_t Out1_Pwm_Duty;
  uint8_t Out2_Pwm_Duty;
  uint8_t Out_Pwm_Cycle;
  uint8_t No_Heat_Cnt;
  uint8_t Out_Duty_Main_Deal_Flag;
  uint8_t Bat_Low_Cnt;
  uint16_t Out_Adc_Volt;
  uint16_t Out1_Volt;
  uint16_t Out2_Volt;
  uint8_t Out_Gear;
  uint8_t Smok_Time;
  uint16_t Set_Out_Volt;
  uint32_t Gear_Disp_Data;
  uint32_t Gear_Volt_Disp_Data;
  uint8_t Short_Volt;
  uint8_t R_Mos1_Time;
  uint8_t R_Mos2_Time;
  uint8_t Preath_Lm;
  uint8_t Preath_Paoma_Time;
  uint8_t Preath_Paoma_Cnt;
  uint8_t Puff_Record_Flag;
} OutInfoTypedef;

extern volatile OutInfoTypedef OutInfo;

void Out_Deal(void);
void Out_Update100msTick(void);
void OutOffDeal(void);

#endif
