#include "user.h"


volatile OutInfoTypedef    OutInfo;

volatile u8   R3_Ms;
u8   Out_Mode;
u8   Need_Change_Flag;

u8   Out_Led_Disp_En;

#define OUT_START_ABORT      0U
#define OUT_START_NO_LOAD    1U
#define OUT_START_CAN_LOAD   2U

__STATIC_INLINE u8 Out_IsStartBlocked(void)
{
   return (USBIN || Dispinfo.Disp_Error_En || !SysInfo.Power_On_Flag);
}

__STATIC_INLINE void Out_PrepareStartState(void)
{
   OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
   Ledinfo.Led_Num = 0;
   Dispinfo.Disp_Num = 0;
   MOS1_OFF;
   Dispinfo.Disp_Task = Idle;
   CLR_OUTLOAD;
   Clr_Data();

   Dispinfo.Disp_Task = 0;
   Dispinfo.No_Disp_State = 1;
   SEG_ALL_IN;
}

__STATIC_INLINE u8 Out_CheckStartBattery(void)
{
   BatVoltage();
   if(BatInfo.Bat_Volt <= 3300 || !BatInfo.Bat_Leve)
   {
      BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last = 0;
      Disp_Bat_Low;
      return 0;
   }

   return 1;
}

__STATIC_INLINE void Out_ConfigureStartOutput(void)
{
   Smok_Start_Bat_Leve_Deal();
   Set_Data();
   OUT_IO_DIGA_ATUO();
   OutInfo.Short_Volt = 1;
}

__STATIC_INLINE u8 Out_CheckInitialHeat(void)
{
   u32 wait_guard = 50000U;

   MOS1_ON;
   R3_Ms = 2;
   while(R3_Ms && wait_guard--)
   {
      OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
      if(OutInfo.Out_Adc_Volt <= 3820)
      {
         Disp_Low_Heat;
         MOS1_OFF;
         return OUT_START_NO_LOAD;
      }
   }

   if(wait_guard == 0U)
   {
      MOS1_OFF;
      OutOffDeal();
      return OUT_START_ABORT;
   }

   MOS1_OFF;
   return OUT_START_CAN_LOAD;
}

__STATIC_INLINE void Out_StartLoad(void)
{
   OutInfo.Smok_Time = 80;
   OutInfo.Out_Pwm_Cycle = 0;
   OutInfo.Out1_Pwm_Duty = DUTY_MAX_VOLT;
   MOS1_ON;

   if(Out_Mode == 0)
   {
      OutInfo.Set_Out_Volt = 2950;
   }
   else
   {
      OutInfo.Set_Out_Volt = 3150;
   }

   Breath_En();
   Dispinfo.sys_led_display_isr_cnt = 1;
   Dispinfo.sys_Display_Cnt = 1;
   Dispinfo.sys_Display_Oil_Cnt = 1;
   Dispinfo.Disp_Out_Data = 0;
   OutInfo.Bat_Low_Cnt = 0;
   OutInfo.No_Heat_Cnt = 0;
   Get_Bat_Leve_Map();
   OutInfo.R_Mos1_Time = 0;
   OutInfo.R_Mos2_Time = 0;
   SET_OUTLOAD;
   Out_Led_Disp_En = 0;
   OutInfo.Out_Mos_Interrup_Ctr_Flag = 1;
}

__STATIC_INLINE u8 Out_HandleStartRequest(void)
{
   u8 heat_state;

   CLR_OUTSTART;

   if(Out_IsStartBlocked())
   {
      return 0;
   }

   Out_PrepareStartState();
   if(!Out_CheckStartBattery())
   {
      return 0;
   }

   Out_ConfigureStartOutput();
   heat_state = Out_CheckInitialHeat();
   if(heat_state == OUT_START_ABORT)
   {
      return 0;
   }

   Dispinfo.No_Disp_State = 0;
   if((heat_state == OUT_START_CAN_LOAD) && (Dispinfo.Disp_Task == Idle))
   {
      Out_StartLoad();
   }

   return 1;
}

__STATIC_INLINE u8 Out_CheckRunningHeat(void)
{
   if(OutInfo.R_Mos1_Time > 1)
   {
      OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
      if(OutInfo.R_Mos1_Time > 1)
      {
         if(OutInfo.Out_Adc_Volt < 3200)
         {
            Disp_Low_Heat;
            return 0;
         }
      }
   }

   return 1;
}

__STATIC_INLINE u8 Out_CheckSmokeTime(void)
{
   if(!OutInfo.Smok_Time)
   {
      Disp_SmokOver;
      return 0;
   }

   return 1;
}

__STATIC_INLINE u8 Out_UpdateDutyControl(void)
{
   if(OutInfo.Out_Duty_Main_Deal_Flag != 1)
   {
      return 1;
   }

   OutInfo.Out_Duty_Main_Deal_Flag = 0;
   Dispinfo.No_Disp_State = 1;
   SEG_ALL_IN;
   BatVoltage();

   if(BatInfo.Bat_Volt <= 2800)
   {
      OutInfo.Bat_Low_Cnt++;
   }

   if(OutInfo.Bat_Low_Cnt >= 5)
   {
      OutInfo.Bat_Low_Cnt = 0;
      BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last = 0;
      Disp_Bat_Low;
      return 0;
   }

   OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
   Dispinfo.No_Disp_State = 0;
   OutInfo.Out1_Volt = (u32)OutInfo.Out_Adc_Volt * BatInfo.Bat_Volt >> 12;

   if(OutInfo.Out1_Volt >= 2000)
   {
      OutInfo.Out_Pwm_Duty_Temp = (u32)OutInfo.Set_Out_Volt * 100ul / OutInfo.Out1_Volt;

      if(OutInfo.Out_Pwm_Duty_Temp >= DUTY_MAX_VOLT)
      {
         OutInfo.Out1_Pwm_Duty = DUTY_MAX_VOLT;
      }
      else if(OutInfo.Out_Pwm_Duty_Temp <= DUTY_MIN_VOLT)
      {
         OutInfo.Out1_Pwm_Duty = DUTY_MIN_VOLT;
      }
      else
      {
         OutInfo.Out1_Pwm_Duty = ((OutInfo.Out_Pwm_Duty_Temp * OutInfo.Out_Pwm_Duty_Temp) / DUTY_MAX_VOLT);
      }
   }

   return 1;
}

__STATIC_INLINE u8 Out_HandleProtectionPhase(void)
{
   if(!Out_CheckRunningHeat())
   {
      return 0;
   }

   if(!Out_CheckSmokeTime())
   {
      return 0;
   }

   return 1;
}

__STATIC_INLINE void Out_HandleControlPhase(void)
{
   if(!Out_UpdateDutyControl())
   {
      return;
   }
}

__STATIC_INLINE u8 Out_HandleStartPhase(void)
{
   if(!OUTSTART)
   {
      return 1;
   }

   return Out_HandleStartRequest();
}

__STATIC_INLINE void Out_HandleIdlePhase(void)
{
   if(OutInfo.Out_Mos_Interrup_Ctr_Flag)
   {
      OutOffDeal();
   }
}

__STATIC_INLINE void Out_HandleRunPhase(void)
{
   if(OUTLOAD)
   {
      if(!Out_HandleProtectionPhase())
      {
         return;
      }

      Out_HandleControlPhase();
   }
   else
   {
      Out_HandleIdlePhase();
   }
}

void OutOffDeal(void)
{
   Breath_Disp();
   OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
   MOS1_OFF;
   CLR_OUTSTART;
   CLR_OUTLOAD;
   OUT_IO_ATUO_DIGA();
   Dispinfo.No_Disp_State = 0;
   OutInfo.Out_Duty_Main_Deal_Flag = 0;
   Clr_Data();
}

void Get_Out_Volt(void)
{
}

void Out_Update100msTick(void)
{
   if(OUTLOAD && OutInfo.Smok_Time)
   {
      OutInfo.Smok_Time--;
   }
}

void Out_Deal(void)
{
   if(!Out_HandleStartPhase())
   {
      return;
   }

   Out_HandleRunPhase();
}
