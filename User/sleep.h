#ifndef _SLEEP_H
#define _SLEEP_H

#include <stdint.h>

#include "base_types.h"
















void   Sleep(void);

extern volatile u8 Wake_Interrupt_Flag;
extern volatile uint8_t   Weak_Atuo_Flag;





#endif



