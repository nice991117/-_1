#include "base_types.h"
#include "app.h"
#include "app_hw.h"
#include "app_startup.h"
#include "app_state.h"
#include "app_tasks.h"

void App_Init(void)
{
  AppHardware_Init();
  AppStartup_RestoreState();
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
