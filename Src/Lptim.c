#include "user.h"

#define LPTIM_START_AUTORELOAD          256U
#define LPTIM_SLEEP_AUTORELOAD          512U
#define LPTIM_RESTART_DELAY_US          160U
#define LPTIM_CLEAR_ARRMCF              (1U << 1)

/**
  * @brief  Error handling function
  * @param  None
  * @retval None
  */
void APP_ErrorHandler(void)
{
  while (1)
  {
  }
}

static void Lptim_EnableClockSource(void)
{
  LL_RCC_LSI_Enable();
  while(LL_RCC_LSI_IsReady() != 1)
  {
  }

  LL_RCC_SetLPTIMClockSource(LL_RCC_LPTIM1_CLKSOURCE_LSI);
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_LPTIM1);
}

static void Lptim_InitPeripheral(uint32_t prescaler)
{
  LL_LPTIM_InitTypeDef LPTIM_InitStruct = {0};

  Lptim_EnableClockSource();

  LPTIM_InitStruct.Prescaler = prescaler;
  LPTIM_InitStruct.UpdateMode = LL_LPTIM_UPDATE_MODE_IMMEDIATE;
  if(LL_LPTIM_Init(LPTIM, &LPTIM_InitStruct) != SUCCESS)
  {
    APP_ErrorHandler();
  }
}

void lptim_init(void)
{
  LL_EXTI_DisableIT(LL_EXTI_LINE_29);
  LL_EXTI_EnableEvent(LL_EXTI_LINE_29);
  Lptim_InitPeripheral(LL_LPTIM_PRESCALER_DIV128);
}

void lptim_start(void)
{
  LL_LPTIM_EnableIT_ARRM(LPTIM);
  LL_LPTIM_Enable(LPTIM);
  LL_LPTIM_SetAutoReload(LPTIM, LPTIM_START_AUTORELOAD);
  LL_LPTIM_StartCounter(LPTIM, LL_LPTIM_OPERATING_MODE_ONESHOT);
  LPTIM->ICR |= LPTIM_CLEAR_ARRMCF;
  delay_us(150);
}

void APP_uDelay(uint16_t us)
{
  int i;

  for(i = 0; i < us; i++)
  {
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
    __nop();__nop();__nop();__nop();__nop();__nop();__nop();__nop();
  }
}

void APP_ConfigLptim(void)
{
  NVIC_SetPriority(LPTIM1_IRQn, 0);
  NVIC_EnableIRQ(LPTIM1_IRQn);
  LL_LPTIM_EnableIT_ARRM(LPTIM);
  LL_LPTIM_Disable(LPTIM);
  APP_uDelay(LPTIM_RESTART_DELAY_US);
  LL_LPTIM_Enable(LPTIM);
  LL_LPTIM_SetAutoReload(LPTIM, LPTIM_SLEEP_AUTORELOAD);
  LL_LPTIM_StartCounter(LPTIM, LL_LPTIM_OPERATING_MODE_ONESHOT);
}

void APP_LptimConfig(void)
{
  LL_EXTI_EnableIT(LL_EXTI_LINE_29);
  LL_EXTI_EnableEvent(LL_EXTI_LINE_29);
  Lptim_InitPeripheral(LL_LPTIM_PRESCALER_DIV32);
  NVIC_SetPriority(LPTIM1_IRQn, 0);
  NVIC_EnableIRQ(LPTIM1_IRQn);
  LL_LPTIM_EnableIT_ARRM(LPTIM);
  LL_LPTIM_Enable(LPTIM);
}
