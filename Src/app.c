#include "base_types.h"
#include "app.h"
#include "app_state.h"
#include "app_tasks.h"
#include "main.h"
#include "typedef.h"
#include "sys.h"
#include "gpio.h"
#include "adc.h"
#include "pwr.h"
#include "time.h"
#include "Lptime.h"
#include "boot_data.h"
#include "baterry.h"
#include "Disp.h"
#include "out.h"
#include "portscan.h"

void App_Init(void)
{
  LL_IWDG_ReloadCounter(IWDG);
  APP_SystemClockConfig();
  Gpio_Init();
  adc_init();
  iwdg_init();
  timer14_init();
  APP_LptimConfig();

  Power_Rest_Scan();
  MOS1_OFF;

  if(Data_a == 0XAA && Data_b == 0XBB)
  {
    Out_Mode = Out_Leve_Data;
    BatInfo.Bat_Leve_Last = Bat_Leve;
    BatInfo.Oil_Time = Oil_Time_Data;
    Disp_Low_Heat;
  }
  else
  {
    Disp_Power_Fast;
    BatInfo.Oil_Time = 0;
    Out_Mode = 7;
  }

  SET_POWERON;
  Check_Ver12_Volt();
  SysInfo.Power_On_Flag = 1;
  Clr_Data();

  AppTasks_Init();
  AppState_Init();
}

void App_Run(void)
{
  /* TimingSync */
  AppTasks_RunTimingSync();

  /* Foreground */
  Out_Deal();
  Disp_Waring_Deal();

  /* Tasks */
  AppTasks_Run();

  /* State */
  AppState_Update();
}
