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

static void AppTasks_Run1msServices(void)
{
  LL_IWDG_ReloadCounter(IWDG);
}

static void AppTasks_Handle1ms(void)
{
  if(SysInfo._1ms_Flag)
  {
    SysInfo._1ms_Flag = 0;
    AppTasks_Run1msServices();
  }
}

static void AppTasks_Run10msDisplayServices(void)
{
  DISP_Deal();
}

static void AppTasks_Run10msInputServices(void)
{
  Port_Scan();
}

static void AppTasks_Run10msServices(void)
{
  AppTasks_Run10msDisplayServices();
  AppTasks_Run10msInputServices();
}

static void AppTasks_Handle10ms(void)
{
  if(SysInfo._10ms_Flag)
  {
    SysInfo._10ms_Flag = 0;
    AppTasks_Run10msServices();
  }
}

static void AppTasks_Update100msTiming(void)
{
  if(SysInfo.Sleep_Time)
  {
    SysInfo.Sleep_Time--;
  }
}

static void AppTasks_Run100msBatteryServices(void)
{
  Get_Bat_Leve();
}

static void AppTasks_Run100msPowerServices(void)
{
  Sleep();
}

static void AppTasks_Run100msServices(void)
{
  AppTasks_Run100msBatteryServices();
  AppTasks_Run100msPowerServices();
}

static void AppTasks_RunOutputTimingSync(void)
{
  Out_Update100msTick();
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
    AppTasks_RunOutputTimingSync();
    pending_ticks--;
  }
}

void AppTasks_Run(void)
{
  AppTasks_Handle1ms();
  AppTasks_Handle10ms();
  AppTasks_Handle100ms();
}
