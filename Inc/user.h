#ifndef _USER_H
#define _USER_H


#define  u8   unsigned  char   
#define  u16  unsigned  int   
#define  u32  unsigned  long   	




#include "main.h"
#include "typedef.h"
#include "ms32c001xx_ll_Start_Kit.h"
#include "ms32c001_hal_flash.h"
#include "delay.h"
#include "sys.h"
#include "gpio.h"
#include "adc.h"
#include "pwr.h"
#include "time.h"
#include "Lptime.h"
#include "baterry.h"
#include "Disp.h"
#include "sys.h"
#include "out.h"
#include "portscan.h"
#include "FLASH.h"
#include "sleep.h"














void     Set_Data(void);
void     Clr_Data(void);
u8       Deal_Data(void);





#endif




