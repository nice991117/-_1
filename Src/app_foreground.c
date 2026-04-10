#include "base_types.h"
#include "Disp.h"
#include "out.h"

void AppForeground_HandleOutput(void)
{
  Out_Deal();
}

void AppForeground_HandleDisplay(void)
{
  Disp_Waring_Deal();
}

void AppForeground_Run(void)
{
  AppForeground_HandleOutput();
  AppForeground_HandleDisplay();
}
