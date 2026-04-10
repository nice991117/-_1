#include "base_types.h"
#include "app_state.h"
#include "sys.h"
#include "Disp.h"
#include "portscan.h"

static volatile AppState g_app_state = APP_STATE_BOOT;

static u8 AppState_IsFaultDisplayActive(void)
{
  return (Dispinfo.Disp_Error_En ||
          Dispinfo.Disp_Task == LowVol ||
          Dispinfo.Disp_Task == LowRes ||
          Dispinfo.Disp_Task == HighRes ||
          Dispinfo.Disp_Task == OverTime ||
          Dispinfo.Disp_Task == Dis_Ovp);
}

void AppState_Init(void)
{
  g_app_state = APP_STATE_BOOT;
}

void AppState_Update(void)
{
  if(!SysInfo.Power_On_Flag || Dispinfo.Disp_Task == PowerOnFast || Dispinfo.Disp_Task == PowerOnReset)
  {
    g_app_state = APP_STATE_BOOT;
  }
  else if(AppState_IsFaultDisplayActive())
  {
    g_app_state = APP_STATE_FAULT;
  }
  else if(OUTLOAD)
  {
    g_app_state = APP_STATE_OUTPUT;
  }
  else if(USBIN)
  {
    g_app_state = APP_STATE_CHARGING;
  }
  else
  {
    g_app_state = APP_STATE_IDLE;
  }
}

AppState AppState_Get(void)
{
  return g_app_state;
}
