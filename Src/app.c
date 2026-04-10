#include "base_types.h"
#include "app.h"
#include "app_foreground.h"
#include "app_hw.h"
#include "app_startup.h"
#include "app_state.h"
#include "app_tasks.h"

static void App_InitRuntimeState(void)
{
  AppTasks_Init();
  AppState_Init();
}

void App_Init(void)
{
  AppHardware_Init();
  AppStartup_RestoreState();
  App_InitRuntimeState();
}

void App_Run(void)
{
  AppForeground_Run();
  AppTasks_Run();
  AppState_Update();
}
