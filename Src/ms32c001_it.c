/**
  ******************************************************************************
  * @file    ms32c001_it.c
  * @author  MCU Application Team
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 MS Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by MS under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ms32c001_it.h"

#include "Disp.h"
#include "app_config.h"
#include "app_tasks.h"
#include "main.h"
#include "ms32c001_ll_exti.h"
#include "out.h"
#include "sleep.h"
#include "sys.h"
#include "typedef.h"

/* Private includes ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private user code ---------------------------------------------------------*/
static void Wake_HandleExtiLine(uint32_t line)
{
  if(LL_EXTI_IsActiveFlag(line))
  {
    LL_EXTI_ClearFlag(line);
    Wake_Interrupt_Flag = 1;
  }
}

__STATIC_INLINE u8 Tim14_StepDivider(volatile u8 *counter, u8 limit)
{
  if(*counter < limit)
  {
    (*counter)++;
    return 0;
  }

  *counter = 1;
  return 1;
}

__STATIC_INLINE void Tim14_UpdateOutputPwm(void)
{
  if(!OutInfo.Out_Mos_Interrup_Ctr_Flag)
  {
    return;
  }

  if(OutInfo.Out_Pwm_Cycle < APP_CFG_OUT_DUTY_MAX)
  {
    OutInfo.Out_Pwm_Cycle++;
  }
  else
  {
    OutInfo.Out_Pwm_Cycle = 0;
  }

  if(OutInfo.Out_Pwm_Cycle <= OutInfo.Out1_Pwm_Duty)
  {
    MOS1_ON;
    if(OutInfo.R_Mos1_Time < APP_CFG_OUT_PWM_R_MOS_MAX_TICKS)
    {
      OutInfo.R_Mos1_Time++;
    }
  }
  else
  {
    MOS1_OFF;
    OutInfo.R_Mos1_Time = 0;
  }

  if(OutInfo.Out_Pwm_Cycle == APP_CFG_OUT_PWM_SAMPLE_CYCLE)
  {
    OutInfo.Out_Duty_Main_Deal_Flag = 1;
  }
}

__STATIC_INLINE void Tim14_HandlePeriodicTicks(void)
{
  if(!Tim14_StepDivider(&SysInfo.Time_100us, APP_CFG_SYS_TICK_100US_DIV))
  {
    return;
  }

  Tim14_UpdateOutputPwm();

  if(Tim14_StepDivider(&SysInfo.Time_1ms, APP_CFG_SYS_TICK_1MS_DIV))
  {
    SysInfo._1ms_Flag = 1;

    if(R3_Ms)
    {
      R3_Ms--;
    }

    if(Tim14_StepDivider(&SysInfo.Time_10ms, APP_CFG_SYS_TICK_10MS_DIV))
    {
      SysInfo._10ms_Flag = 1;

      if(Tim14_StepDivider(&SysInfo.Time_100ms, APP_CFG_SYS_TICK_100MS_DIV))
      {
        SysInfo._100ms_Flag = 1;
        AppTasks_Queue100msSyncTick();
      }
    }
  }
}

/* External variables --------------------------------------------------------*/

/******************************************************************************/
/*           Cortex-M0+ Processor Interruption and Exception Handlers         */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  while (1)
  {
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{         
	

	
}
void EXTI0_1_IRQHandler(void)
{
  Wake_HandleExtiLine(LL_EXTI_LINE_0);
  Wake_HandleExtiLine(LL_EXTI_LINE_1);
}
void EXTI2_3_IRQHandler(void)
{
  Wake_HandleExtiLine(LL_EXTI_LINE_2);
  Wake_HandleExtiLine(LL_EXTI_LINE_3);
}
void EXTI4_15_IRQHandler(void)
{
  Wake_HandleExtiLine(LL_EXTI_LINE_4);
  Wake_HandleExtiLine(LL_EXTI_LINE_5);
  Wake_HandleExtiLine(LL_EXTI_LINE_6);
  Wake_HandleExtiLine(LL_EXTI_LINE_7);
}




//u8   abc = 0;

//20us

void TIM14_IRQHandler(void)
{
	if((LL_TIM_ReadReg(TIM14,SR) & LL_TIM_SR_UIF) == 1 && LL_TIM_IsEnabledIT_UPDATE(TIM14))
  {
    LL_TIM_ClearFlag_UPDATE(TIM14);
		Breath_Deal();
		Disp_Driver();
		Tim14_HandlePeriodicTicks();
  }
}


void LPTIM1_IRQHandler(void)
{
		if((LL_LPTIM_IsActiveFlag_ARRM(LPTIM) == 1) && (LL_LPTIM_IsEnabledIT_ARRM(LPTIM) == 1))
		{
			/* Clear autoreload match flag */
			Weak_Atuo_Flag = 1;
			LL_LPTIM_ClearFLAG_ARRM(LPTIM);
		}
}

//100us


void TIM1_BRK_UP_TRG_COM_IRQHandler(void)
{
	if((LL_TIM_ReadReg(TIM1,SR) & LL_TIM_SR_UIF) == 1 && LL_TIM_IsEnabledIT_UPDATE(TIM1))
  {
    LL_TIM_ClearFlag_UPDATE(TIM1);
  }
}
