#include "out.h"

#include "Disp.h"
#include "adc.h"
#include "app_config.h"
#include "baterry.h"
#include "boot_data.h"
#include "gpio.h"
#include "portscan.h"
#include "sys.h"
#include "typedef.h"

volatile OutInfoTypedef    OutInfo;

volatile u8   R3_Ms;
u8   Out_Mode;
u8   Need_Change_Flag;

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
   Dispinfo.Disp_Num = 0;
   MOS1_OFF;
   Dispinfo.Disp_Task = Idle;
   CLR_OUTLOAD;
   Clr_Data();
   Dispinfo.No_Disp_State = 1;
   SEG_ALL_IN;
}

__STATIC_INLINE void Out_HandleBatteryLow(void)
{
   BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last = 0;
   Disp_Bat_Low;
}

__STATIC_INLINE u8 Out_CheckStartBattery(void)
{
   BatVoltage();
   if(BatInfo.Bat_Volt <= APP_CFG_OUT_START_BAT_LOW_MV || !BatInfo.Bat_Leve)
   {
      Out_HandleBatteryLow();
      return 0;
   }

   return 1;
}

__STATIC_INLINE void Out_ConfigureStartOutput(void)
{
   Smok_Start_Bat_Leve_Deal();
   Set_Data();
   OUT_IO_DIGA_ATUO();
}

__STATIC_INLINE u8 Out_CheckInitialHeat(void)
{
   u32 wait_guard = APP_CFG_OUT_START_WAIT_GUARD;

   MOS1_ON;
   R3_Ms = APP_CFG_OUT_START_SETTLE_TICKS;
   while(R3_Ms && wait_guard--)
   {
      OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
      if(OutInfo.Out_Adc_Volt <= APP_CFG_OUT_START_LOAD_ADC_MIN)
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
   OutInfo.Smok_Time = APP_CFG_OUT_SMOKE_TIME_TICKS;
   OutInfo.Out_Pwm_Cycle = 0;
   OutInfo.Out1_Pwm_Duty = APP_CFG_OUT_DUTY_MAX;
   MOS1_ON;

   if(Out_Mode == 0)
   {
      OutInfo.Set_Out_Volt = APP_CFG_OUT_TARGET_MV_ECO;
   }
   else
   {
      OutInfo.Set_Out_Volt = APP_CFG_OUT_TARGET_MV_BOOST;
   }

   Breath_En();
   OutInfo.Bat_Low_Cnt = 0;
   Get_Bat_Leve_Map();
   OutInfo.R_Mos1_Time = 0;
   SET_OUTLOAD;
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
   if(OutInfo.R_Mos1_Time > APP_CFG_OUT_RUN_R_MOS_VALID_TICKS)
   {
      OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
      if((OutInfo.R_Mos1_Time > APP_CFG_OUT_RUN_R_MOS_VALID_TICKS) && (OutInfo.Out_Adc_Volt < APP_CFG_OUT_RUN_LOAD_ADC_MIN))
      {
         Disp_Low_Heat;
         return 0;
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

   if(BatInfo.Bat_Volt <= APP_CFG_OUT_RUN_BAT_LOW_MV)
   {
      OutInfo.Bat_Low_Cnt++;
   }

   if(OutInfo.Bat_Low_Cnt >= APP_CFG_OUT_RUN_BAT_LOW_TICKS)
   {
      OutInfo.Bat_Low_Cnt = 0;
      Out_HandleBatteryLow();
      return 0;
   }

   OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
   Dispinfo.No_Disp_State = 0;
   OutInfo.Out1_Volt = (u32)OutInfo.Out_Adc_Volt * BatInfo.Bat_Volt >> 12;

   if(OutInfo.Out1_Volt >= APP_CFG_OUT_VOLT_CONTROL_MIN_MV)
   {
      OutInfo.Out_Pwm_Duty_Temp = (u32)OutInfo.Set_Out_Volt * 100ul / OutInfo.Out1_Volt;

      if(OutInfo.Out_Pwm_Duty_Temp >= APP_CFG_OUT_DUTY_MAX)
      {
         OutInfo.Out1_Pwm_Duty = APP_CFG_OUT_DUTY_MAX;
      }
      else if(OutInfo.Out_Pwm_Duty_Temp <= APP_CFG_OUT_DUTY_MIN)
      {
         OutInfo.Out1_Pwm_Duty = APP_CFG_OUT_DUTY_MIN;
      }
      else
      {
         OutInfo.Out1_Pwm_Duty = ((OutInfo.Out_Pwm_Duty_Temp * OutInfo.Out_Pwm_Duty_Temp) / APP_CFG_OUT_DUTY_MAX);
      }
   }

   return 1;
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

void Out_Update100msTick(void)
{
   if(OUTLOAD && OutInfo.Smok_Time)
   {
      OutInfo.Smok_Time--;
   }
}

void Out_Deal(void)
{
   if(OUTSTART && !Out_HandleStartRequest())
   {
      return;
   }

   if(OUTLOAD)
   {
      if(!Out_CheckRunningHeat())
      {
         return;
      }

      if(!Out_CheckSmokeTime())
      {
         return;
      }

      Out_UpdateDutyControl();
   }
   else if(OutInfo.Out_Mos_Interrup_Ctr_Flag)
   {
      OutOffDeal();
   }
}
