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

static void App_RunForegroundPhase(void)
{
  AppForeground_HandleOutput();
  AppForeground_HandleDisplay();
}

static void App_RunTimingSyncPhase(void)
{
  AppTasks_RunTimingSync();
}

static void App_RunTaskPhase(void)
{
  AppTasks_Run();
}

static void App_RunStatePhase(void)
{
  AppState_Update();
}

void App_Init(void)
{
  AppHardware_Init();
  AppStartup_RestoreState();
  App_InitRuntimeState();
}

void App_Run(void)
{
  App_RunTimingSyncPhase();
  App_RunForegroundPhase();
  App_RunTaskPhase();
  App_RunStatePhase();
}
