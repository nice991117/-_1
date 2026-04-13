#ifndef _PORTSCAN_H
#define _PORTSCAN_H

#include "base_types.h"

typedef struct
{
  u8 PorsScan_Task;
  u8 Key_Num;
  u8 Key_Up_Cnt;
  u8 Key_Down_Cnt;
  u8 Mic_En_Cnt;
  u8 Key_Clear_Cnt;
  u16 Key_Long_Cnt;
  u8 UsbIn_Delay_Cnt;
  u8 UsbOut_Delay_Cnt;
  u8 Mic_En;
  u8 Key_En;
  u8 Key_Long_Flag;
  u8 Usb_En;
  u8 Heat_En;
  u8 Heat_Dis_Cnt;
  u8 Heat_En_Cnt;
} ScanInfoTypedef;

extern volatile ScanInfoTypedef ScanInfo;

#define PORTSCAN_TASK_OUTSTART   0x01U
#define PORTSCAN_TASK_OUTLOAD    0x02U
#define PORTSCAN_TASK_USBIN      0x04U
#define PORTSCAN_TASK_HEATIN     0x08U
#define PORTSCAN_TASK_POWERON    0x40U

#define PORTSCAN_TASK_SET(mask)      (ScanInfo.PorsScan_Task |= (mask))
#define PORTSCAN_TASK_CLEAR(mask)    (ScanInfo.PorsScan_Task &= (u8)(~(mask)))
#define PORTSCAN_TASK_HAS(mask)      (ScanInfo.PorsScan_Task & (mask))

#define SET_OUTSTART       PORTSCAN_TASK_SET(PORTSCAN_TASK_OUTSTART)
#define CLR_OUTSTART       PORTSCAN_TASK_CLEAR(PORTSCAN_TASK_OUTSTART)
#define OUTSTART           PORTSCAN_TASK_HAS(PORTSCAN_TASK_OUTSTART)

#define SET_OUTLOAD        PORTSCAN_TASK_SET(PORTSCAN_TASK_OUTLOAD)
#define CLR_OUTLOAD        PORTSCAN_TASK_CLEAR(PORTSCAN_TASK_OUTLOAD)
#define OUTLOAD            PORTSCAN_TASK_HAS(PORTSCAN_TASK_OUTLOAD)

#define SET_USBIN          PORTSCAN_TASK_SET(PORTSCAN_TASK_USBIN)
#define CLR_USBIN          PORTSCAN_TASK_CLEAR(PORTSCAN_TASK_USBIN)
#define USBIN              PORTSCAN_TASK_HAS(PORTSCAN_TASK_USBIN)

#define SET_HEATIN         PORTSCAN_TASK_SET(PORTSCAN_TASK_HEATIN)
#define CLR_HEATIN         PORTSCAN_TASK_CLEAR(PORTSCAN_TASK_HEATIN)
#define HEATIN             PORTSCAN_TASK_HAS(PORTSCAN_TASK_HEATIN)

#define SET_POWERON        PORTSCAN_TASK_SET(PORTSCAN_TASK_POWERON)
#define CLR_POWEROFF       PORTSCAN_TASK_CLEAR(PORTSCAN_TASK_POWERON)
#define POWER_STATE        PORTSCAN_TASK_HAS(PORTSCAN_TASK_POWERON)

void Port_Scan(void);
void Power_Rest_Scan(void);
void Get_Usb_Ad(void);

#endif
