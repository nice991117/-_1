#include "base_types.h"
#include "main.h"
#include "baterry.h"
#include "Disp.h"
#include "sleep.h"
#include "sys.h"
#include "portscan.h"

static void AppTasks_Handle1ms(void)
{
  if(SysInfo._1ms_Flag)
  {
    SysInfo._1ms_Flag = 0;
    LL_IWDG_ReloadCounter(IWDG);
  }
}

static void AppTasks_Handle10ms(void)
{
  if(SysInfo._10ms_Flag)
  {
    SysInfo._10ms_Flag = 0;
    DISP_Deal();
    Port_Scan();
  }
}

static void AppTasks_Handle100ms(void)
{
  if(SysInfo._100ms_Flag)
  {
    SysInfo._100ms_Flag = 0;
    if(SysInfo.Sleep_Time)
    {
      SysInfo.Sleep_Time--;
    }
    Get_Bat_Leve();
    Sleep();
  }
}

void AppTasks_Init(void)
{
  ScanInfo.Key_Up_Cnt = 0;
  ScanInfo.Key_Down_Cnt = 0;
  ScanInfo.Key_Num = 0;
}

void AppTasks_Run(void)
{
  AppTasks_Handle1ms();
  AppTasks_Handle10ms();
  AppTasks_Handle100ms();
}
