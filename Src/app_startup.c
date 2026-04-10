#include "base_types.h"
#include "main.h"
#include "typedef.h"
#include "sys.h"
#include "boot_data.h"
#include "baterry.h"
#include "Disp.h"
#include "out.h"
#include "portscan.h"

void AppStartup_RestoreState(void)
{
  Power_Rest_Scan();
  MOS1_OFF;

  if(Deal_Data())
  {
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
}
