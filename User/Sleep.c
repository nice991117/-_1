#include "sleep.h"

#include "Disp.h"
#include "Lptime.h"
#include "adc.h"
#include "app_config.h"
#include "baterry.h"
#include "main.h"
#include "ms32c001_ll_bus.h"
#include "ms32c001_ll_exti.h"
#include "out.h"
#include "portscan.h"
#include "sys.h"
#include "typedef.h"

static u8 Sleep_Error;
volatile u8 Wake_Interrupt_Flag= 0;


volatile uint8_t   Weak_Atuo_Flag;
static u8 Sleep_UsbPresentBeforeStop;
static u8 Sleep_UsbPresentAfterWake;


#define SLEEP_WAKE_EXTI_LINES  (LL_EXTI_LINE_0 | LL_EXTI_LINE_1 | LL_EXTI_LINE_2 | LL_EXTI_LINE_3 | \
                                LL_EXTI_LINE_4 | LL_EXTI_LINE_5 | LL_EXTI_LINE_6 | LL_EXTI_LINE_7)
#define SLEEP_GPIO_RESET       0U
#define SLEEP_GPIO_SET         1U

typedef struct
{
  GPIO_TypeDef *gpio;
  uint32_t gpio_clock;
  uint32_t pin;
  uint32_t pull;
  uint32_t exti_port;
  uint32_t exti_config_line;
  uint32_t exti_line;
  uint32_t exti_trigger;
  IRQn_Type irq;
  uint32_t priority;
} SleepWakeSourceConfig;

__STATIC_INLINE void Sleep_ConfigWakeInput(GPIO_TypeDef *gpio,
                                           uint32_t gpio_clock,
                                           uint32_t pin,
                                           uint32_t pull,
                                           uint32_t exti_port,
                                           uint32_t exti_config_line,
                                           uint32_t exti_line,
                                           uint32_t exti_trigger,
                                           IRQn_Type irq,
                                           uint32_t priority)
{
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  LL_EXTI_InitTypeDef EXTI_InitStruct = {0};

  LL_IOP_GRP1_EnableClock(gpio_clock);

  GPIO_InitStruct.Pin = pin;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = pull;
  LL_GPIO_Init(gpio, &GPIO_InitStruct);

  LL_EXTI_SetEXTISource(exti_port, exti_config_line);

  EXTI_InitStruct.Line = exti_line;
  EXTI_InitStruct.LineCommand = ENABLE;
  EXTI_InitStruct.Mode = LL_EXTI_MODE_IT;
  EXTI_InitStruct.Trigger = exti_trigger;
  LL_EXTI_Init(&EXTI_InitStruct);

  NVIC_SetPriority(irq, priority);
  NVIC_EnableIRQ(irq);
}

__STATIC_INLINE void Sleep_ConfigLowPowerPin(GPIO_TypeDef *gpio,
                                             uint32_t pin,
                                             uint32_t output_state,
                                             uint32_t pull,
                                             uint32_t mode)
{
  if(output_state == SLEEP_GPIO_SET)
  {
    LL_GPIO_SetOutputPin(gpio, pin);
  }
  else
  {
    LL_GPIO_ResetOutputPin(gpio, pin);
  }

  LL_GPIO_SetPinPull(gpio, pin, pull);
  LL_GPIO_SetPinMode(gpio, pin, mode);
  LL_GPIO_SetPinSpeed(gpio, pin, LL_GPIO_SPEED_FREQ_VERY_HIGH);
}

static const SleepWakeSourceConfig g_sleep_wake_sources[] =
{
  { GPIOA, LL_IOP_GRP1_PERIPH_GPIOA, LL_GPIO_PIN_7, LL_GPIO_PULL_UP,   LL_EXTI_CONFIG_PORTA, LL_EXTI_CONFIG_LINE7, LL_EXTI_LINE_7, LL_EXTI_TRIGGER_RISING_FALLING, EXTI4_15_IRQn, 0 },
  { GPIOC, LL_IOP_GRP1_PERIPH_GPIOC, LL_GPIO_PIN_0, LL_GPIO_PULL_NO,   LL_EXTI_CONFIG_PORTC, LL_EXTI_CONFIG_LINE0, LL_EXTI_LINE_0, LL_EXTI_TRIGGER_FALLING,        EXTI0_1_IRQn,  0 },
  { GPIOA, LL_IOP_GRP1_PERIPH_GPIOA, LL_GPIO_PIN_4, LL_GPIO_PULL_DOWN, LL_EXTI_CONFIG_PORTA, LL_EXTI_CONFIG_LINE4, LL_EXTI_LINE_4, LL_EXTI_TRIGGER_RISING,         EXTI4_15_IRQn, 0 },
  { GPIOB, LL_IOP_GRP1_PERIPH_GPIOB, LL_GPIO_PIN_3, LL_GPIO_PULL_UP,   LL_EXTI_CONFIG_PORTB, LL_EXTI_CONFIG_LINE3, LL_EXTI_LINE_3, LL_EXTI_TRIGGER_RISING_FALLING, EXTI2_3_IRQn,  0 },
  { GPIOA, LL_IOP_GRP1_PERIPH_GPIOA, LL_GPIO_PIN_2, LL_GPIO_PULL_NO,   LL_EXTI_CONFIG_PORTA, LL_EXTI_CONFIG_LINE2, LL_EXTI_LINE_2, LL_EXTI_TRIGGER_RISING_FALLING, EXTI2_3_IRQn,  2 }
};

__STATIC_INLINE void Sleep_InitWakeSources(void)
{
  u8 i;

  for(i = 0; i < (sizeof(g_sleep_wake_sources) / sizeof(g_sleep_wake_sources[0])); i++)
  {
    Sleep_ConfigWakeInput(g_sleep_wake_sources[i].gpio,
                          g_sleep_wake_sources[i].gpio_clock,
                          g_sleep_wake_sources[i].pin,
                          g_sleep_wake_sources[i].pull,
                          g_sleep_wake_sources[i].exti_port,
                          g_sleep_wake_sources[i].exti_config_line,
                          g_sleep_wake_sources[i].exti_line,
                          g_sleep_wake_sources[i].exti_trigger,
                          g_sleep_wake_sources[i].irq,
                          g_sleep_wake_sources[i].priority);
  }
}



static void   Sleep_Gpio(void)
{
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_ALL);

  Sleep_ConfigLowPowerPin(GPIOC, LL_GPIO_PIN_1, SLEEP_GPIO_RESET, LL_GPIO_PULL_DOWN, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_7, SLEEP_GPIO_RESET, LL_GPIO_PULL_DOWN, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_6, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_5, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_2, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_3, SLEEP_GPIO_RESET, LL_GPIO_PULL_UP, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_4, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_2, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_6, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_ANALOG);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_5, SLEEP_GPIO_SET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_7, SLEEP_GPIO_RESET, LL_GPIO_PULL_UP, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOC, LL_GPIO_PIN_0, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_4, SLEEP_GPIO_RESET, LL_GPIO_PULL_DOWN, LL_GPIO_MODE_INPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_3, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_1, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOA, LL_GPIO_PIN_0, SLEEP_GPIO_SET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_0, SLEEP_GPIO_RESET, LL_GPIO_PULL_NO, LL_GPIO_MODE_OUTPUT);
  Sleep_ConfigLowPowerPin(GPIOB, LL_GPIO_PIN_1, SLEEP_GPIO_RESET, LL_GPIO_PULL_DOWN, LL_GPIO_MODE_INPUT);

  Sleep_InitWakeSources();
}
/**
  * @brief  进入STOP模式
  * @param  无
  * @retval 无
  */
static void APP_EnterStop(void)
{
  /* Enable PWR clock */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);
  /* STOP mode with low power regulator ON */
  LL_PWR_SetLprMode(LL_PWR_LPR_MODE_LPR);
  /* SRAM retention voltage aligned with digital LDO output */
  LL_PWR_SetStopModeSramVoltCtrl(LL_PWR_SRAM_RETENTION_VOLT_CTRL_LDO);
  /* Enter DeepSleep mode */
  LL_LPM_EnableDeepSleep();
  /* Request Wait For interrupt */
  __WFI();
  LL_LPM_EnableSleep();
}

__STATIC_INLINE void Sleep_UpdateUsbPresentFlag(u8 *usb_present_flag)
{
  if(BatInfo.Usb_Ad_Volt >= APP_CFG_SLEEP_USB_PRESENT_MV)
  {
    *usb_present_flag = 1;
  }
  else
  {
    *usb_present_flag = 0;
  }
}


__STATIC_INLINE void Sleep_PrepareRuntimeTimersForStop(void)
{
  LL_TIM_DisableCounter(TIM1);
  LL_TIM_DisableCounter(TIM14);

  LL_TIM_ClearFlag_UPDATE(TIM1);
  LL_TIM_DisableIT_UPDATE(TIM1);

  LL_TIM_ClearFlag_UPDATE(TIM14);
  LL_TIM_DisableIT_UPDATE(TIM14);

  LL_APB1_GRP2_DisableClock(RCC_APBENR2_TIM1EN);
  LL_APB1_GRP2_DisableClock(RCC_APBENR2_TIM14EN);
}

__STATIC_INLINE void Sleep_RestoreRuntimeTimers(void)
{
  LL_APB1_GRP2_EnableClock(RCC_APBENR2_TIM1EN);
  LL_APB1_GRP2_EnableClock(RCC_APBENR2_TIM14EN);

  LL_TIM_ClearFlag_UPDATE(TIM1);
  LL_TIM_EnableIT_UPDATE(TIM1);

  LL_TIM_ClearFlag_UPDATE(TIM14);
  LL_TIM_EnableIT_UPDATE(TIM14);

  LL_TIM_EnableCounter(TIM1);
  LL_TIM_EnableCounter(TIM14);
}

__STATIC_INLINE void Sleep_SampleUsbBeforeStop(void)
{
  LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_6, LL_GPIO_MODE_ANALOG);
  Get_Usb_Ad();
  LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_6, LL_GPIO_MODE_INPUT);

  Sleep_UpdateUsbPresentFlag(&Sleep_UsbPresentBeforeStop);
  if(Sleep_UsbPresentBeforeStop)
  {
    if(!USBIN)
    {
      Sleep_Error = 1;
    }
  }
}

__STATIC_INLINE void Sleep_ResetWakeState(void)
{
  Wake_Interrupt_Flag = 0;
  Weak_Atuo_Flag = 0;
}

__STATIC_INLINE void Sleep_CheckWakeInputsBeforeStop(void)
{
  if(MIC_IO)
  {
    if(!ScanInfo.Mic_En)
    {
      Sleep_Error = 1;
    }
  }

  if(!KEY_IO)
  {
    if(!ScanInfo.Key_En)
    {
      Sleep_Error = 1;
    }
  }

  if(!CHRG_IO)
  {
    if(!USBIN)
    {
      Sleep_Error = 1;
    }
  }

  if(!HEAT_1_IO)
  {
    if(!ScanInfo.Heat_En)
    {
      Sleep_Error = 1;
    }
  }
}

__STATIC_INLINE void Sleep_RunLptimStopCycle(void)
{
  adc_disable();
  LL_IWDG_ReloadCounter(IWDG);
  APP_ConfigLptim();
  LL_LPTIM_ClearFLAG_ARRM(LPTIM);

  APP_EnterStop();

  LL_LPTIM_ClearFLAG_ARRM(LPTIM);
  LL_IWDG_ReloadCounter(IWDG);
  LL_LPM_EnableSleep();
}

__STATIC_INLINE u8 Sleep_ShouldContinueLptimSleep(void)
{
  if(Wake_Interrupt_Flag || !Weak_Atuo_Flag)
  {
    return 0;
  }

  Wake_Interrupt_Flag = 0;
  Weak_Atuo_Flag = 0;
  Get_Usb_Ad();
  Sleep_UpdateUsbPresentFlag(&Sleep_UsbPresentAfterWake);

  if(Sleep_UsbPresentBeforeStop != Sleep_UsbPresentAfterWake)
  {
    return 0;
  }

  return 1;
}

__STATIC_INLINE void Sleep_ShutdownStopWakeSources(void)
{
  LL_IWDG_ReloadCounter(IWDG);
  LL_LPTIM_ClearFLAG_ARRM(LPTIM);
  LL_LPTIM_Disable(LPTIM);

  LL_EXTI_DisableFallingTrig(SLEEP_WAKE_EXTI_LINES);
  LL_EXTI_DisableRisingTrig(SLEEP_WAKE_EXTI_LINES);
  LL_EXTI_DisableIT(SLEEP_WAKE_EXTI_LINES);
  NVIC_DisableIRQ(EXTI0_1_IRQn);
  NVIC_DisableIRQ(EXTI2_3_IRQn);
  NVIC_DisableIRQ(EXTI4_15_IRQn);
}


static void enter_stop(void)
{
  Sleep_PrepareRuntimeTimersForStop();

  Sleep_Error = 0;
  Sleep_SampleUsbBeforeStop();
  adc_disable();
  LL_IWDG_ReloadCounter(IWDG);

  Sleep_Gpio();
  Sleep_ResetWakeState();
  Sleep_CheckWakeInputsBeforeStop();

  CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);

  if(!Sleep_Error)
  {
    do
    {
      Sleep_RunLptimStopCycle();
    } while(Sleep_ShouldContinueLptimSleep());
  }

  Sleep_ShutdownStopWakeSources();
  Sleep_RestoreRuntimeTimers();
}



void   Sleep(void)
{
	 
   if(BatInfo.Bat_Leve_Delay_Cnt || USBIN){Sys_RefreshActivityTimer();}
	 else if(!SysInfo.Sleep_Time)
	 {
			OutOffDeal();
		  Dispinfo.Disp_Task = Idle;
	    enter_stop();
	    Sys_Init();
	    Sys_RefreshActivityTimer();
	 }
}
