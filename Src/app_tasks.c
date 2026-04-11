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

static void AppTasks_Update100msTiming(void)
{
  if(SysInfo.Sleep_Time)
  {
    SysInfo.Sleep_Time--;
  }
}

static void AppTasks_Run100msServices(void)
{
  Get_Bat_Leve();
  Sleep();
}

static void AppTasks_Handle100ms(void)
{
  if(SysInfo._100ms_Flag)
  {
    SysInfo._100ms_Flag = 0;
    AppTasks_Update100msTiming();
    AppTasks_Run100msServices();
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
