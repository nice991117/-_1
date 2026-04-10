#include "base_types.h"
#include "main.h"
#include "sys.h"
#include "gpio.h"
#include "adc.h"
#include "pwr.h"
#include "time.h"
#include "Lptime.h"

void AppHardware_Init(void)
{
  LL_IWDG_ReloadCounter(IWDG);
  APP_SystemClockConfig();
  Gpio_Init();
  adc_init();
  iwdg_init();
  timer14_init();
  APP_LptimConfig();
}
