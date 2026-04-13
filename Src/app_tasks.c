#include "app_tasks.h"

#include "base_types.h"
#include "main.h"
#include "baterry.h"
#include "Disp.h"
#include "out.h"
#include "sleep.h"
#include "sys.h"
#include "portscan.h"

static volatile u8 g_app_pending_100ms_sync_ticks;

static u8 AppTasks_TakePending100msSyncTicks(void)
{
  u8 pending_ticks;
  uint32_t primask_state;

  primask_state = __get_PRIMASK();
  __disable_irq();
  pending_ticks = g_app_pending_100ms_sync_ticks;
  g_app_pending_100ms_sync_ticks = 0;
  __set_PRIMASK(primask_state);

  return pending_ticks;
}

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

static void AppTasks_Handle100ms(void)
{
  if(SysInfo._100ms_Flag)
  {
    SysInfo._100ms_Flag = 0;
    AppTasks_Update100msTiming();
    Get_Bat_Leve();
    Sleep();
  }
}

void AppTasks_Init(void)
{
  g_app_pending_100ms_sync_ticks = 0;
  ScanInfo.Key_Up_Cnt = 0;
  ScanInfo.Key_Down_Cnt = 0;
  ScanInfo.Key_Num = 0;
}

void AppTasks_Queue100msSyncTick(void)
{
  if(g_app_pending_100ms_sync_ticks < 0xFFU)
  {
    g_app_pending_100ms_sync_ticks++;
  }
}

void AppTasks_RunTimingSync(void)
{
  u8 pending_ticks;

  pending_ticks = AppTasks_TakePending100msSyncTicks();
  while(pending_ticks)
  {
    Out_Update100msTick();
    pending_ticks--;
  }
}

void AppTasks_Run(void)
{
  AppTasks_Handle1ms();
  AppTasks_Handle10ms();
  AppTasks_Handle100ms();
}
