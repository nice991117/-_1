#include "user.h"

#include "ms32c001_ll_bus.h"

u8 Sleep_Error;
volatile u8 Wake_Interrupt_Flag= 0;


u16   Atuo_Poweroff_Time;

volatile uint8_t   Weak_Atuo_Flag;


#define SLEEP_WAKE_EXTI_LINES  (LL_EXTI_LINE_0 | LL_EXTI_LINE_1 | LL_EXTI_LINE_2 | LL_EXTI_LINE_3 | \
                                LL_EXTI_LINE_4 | LL_EXTI_LINE_5 | LL_EXTI_LINE_6 | LL_EXTI_LINE_7)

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

	//PA3  PA6  PA0

//CHRG
void   Chrg_Weak_Init(void)
{
  Sleep_ConfigWakeInput(GPIOA,
                        LL_IOP_GRP1_PERIPH_GPIOA,
                        LL_GPIO_PIN_7,
                        LL_GPIO_PULL_UP,
                        LL_EXTI_CONFIG_PORTA,
                        LL_EXTI_CONFIG_LINE7,
                        LL_EXTI_LINE_7,
                        LL_EXTI_TRIGGER_RISING_FALLING,
                        EXTI4_15_IRQn,
                        0);
}	

//Heat
void   HEAT_Weak_Init(void)
{
  Sleep_ConfigWakeInput(GPIOC,
                        LL_IOP_GRP1_PERIPH_GPIOC,
                        LL_GPIO_PIN_0,
                        LL_GPIO_PULL_NO,
                        LL_EXTI_CONFIG_PORTC,
                        LL_EXTI_CONFIG_LINE0,
                        LL_EXTI_LINE_0,
                        LL_EXTI_TRIGGER_FALLING,
                        EXTI0_1_IRQn,
                        0);
}

//MIC  PA5
void   Mic_Weak_Init(void)
{
  Sleep_ConfigWakeInput(GPIOA,
                        LL_IOP_GRP1_PERIPH_GPIOA,
                        LL_GPIO_PIN_4,
                        LL_GPIO_PULL_DOWN,
                        LL_EXTI_CONFIG_PORTA,
                        LL_EXTI_CONFIG_LINE4,
                        LL_EXTI_LINE_4,
                        LL_EXTI_TRIGGER_RISING,
                        EXTI4_15_IRQn,
                        0);
}


//PA7 Key
void   KEY_Weak_Init(void)
{
  Sleep_ConfigWakeInput(GPIOB,
                        LL_IOP_GRP1_PERIPH_GPIOB,
                        LL_GPIO_PIN_3,
                        LL_GPIO_PULL_UP,
                        LL_EXTI_CONFIG_PORTB,
                        LL_EXTI_CONFIG_LINE3,
                        LL_EXTI_LINE_3,
                        LL_EXTI_TRIGGER_RISING_FALLING,
                        EXTI2_3_IRQn,
                        0);
}

//PA2  SWC
void   Swc_Weak_Init(void)
{
  Sleep_ConfigWakeInput(GPIOA,
                        LL_IOP_GRP1_PERIPH_GPIOA,
                        LL_GPIO_PIN_2,
                        LL_GPIO_PULL_NO,
                        LL_EXTI_CONFIG_PORTA,
                        LL_EXTI_CONFIG_LINE2,
                        LL_EXTI_LINE_2,
                        LL_EXTI_TRIGGER_RISING_FALLING,
                        EXTI2_3_IRQn,
                        2);
}



void   Sleep_Gpio(void)
{
    LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_ALL);//开启  GPIO ABC全部时钟
//PC1  
	   LL_GPIO_ResetOutputPin(GPIOC,LL_GPIO_PIN_1);             
	   LL_GPIO_SetPinPull(GPIOC,LL_GPIO_PIN_1,LL_GPIO_PULL_DOWN);
  	 LL_GPIO_SetPinMode(GPIOC,LL_GPIO_PIN_1,LL_GPIO_MODE_INPUT);		
	   LL_GPIO_SetPinSpeed(GPIOC,LL_GPIO_PIN_1,LL_GPIO_SPEED_FREQ_VERY_HIGH);
	
//PB7  
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_7);             
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_7,LL_GPIO_PULL_DOWN);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_7,LL_GPIO_MODE_INPUT);	
	   LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_7,LL_GPIO_SPEED_FREQ_VERY_HIGH);
		 
		 
//PB6   SWD		 
#if 1
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_6);             
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_6,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_6,LL_GPIO_MODE_INPUT);	
	   LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_6,LL_GPIO_SPEED_FREQ_VERY_HIGH);
#endif

//PB5 
	   LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_5);             
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_5,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_5,LL_GPIO_MODE_OUTPUT);	
     LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_5,LL_GPIO_SPEED_FREQ_VERY_HIGH);


//PA2    SWDC	 
#if 1
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_2);             
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_2,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_2,LL_GPIO_MODE_INPUT);	
	   LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_2,LL_GPIO_SPEED_FREQ_VERY_HIGH);
#endif

	
//PB3 KEY
	   LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_3);             
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_3,LL_GPIO_PULL_UP);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_3,LL_GPIO_MODE_INPUT);	
     LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_3,LL_GPIO_SPEED_FREQ_VERY_HIGH);
		 
//PB4 
	   LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_4);             
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_4,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_4,LL_GPIO_MODE_OUTPUT);	
     LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_4,LL_GPIO_SPEED_FREQ_VERY_HIGH);		 
		 
		 
//PB2
	   LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_2);             
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_2,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_2,LL_GPIO_MODE_OUTPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_2,LL_GPIO_SPEED_FREQ_VERY_HIGH);

//PA6	
	   LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_6);             
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_6,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_6,LL_GPIO_MODE_ANALOG);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_6,LL_GPIO_SPEED_FREQ_VERY_HIGH);	 		
		 
//PA5 
     LL_GPIO_SetOutputPin(GPIOA,LL_GPIO_PIN_5);              
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_5,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_5,LL_GPIO_MODE_OUTPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_5,LL_GPIO_SPEED_FREQ_VERY_HIGH);	 
 
//PA7 CHRG
	   LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_7);             
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_7,LL_GPIO_PULL_UP);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_7,LL_GPIO_MODE_INPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_7,LL_GPIO_SPEED_FREQ_VERY_HIGH);	 			 
		 
		 
//PC0 
	   LL_GPIO_ResetOutputPin(GPIOC,LL_GPIO_PIN_0);
	   LL_GPIO_SetPinPull(GPIOC,LL_GPIO_PIN_0,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOC,LL_GPIO_PIN_0,LL_GPIO_MODE_INPUT);
		 LL_GPIO_SetPinSpeed(GPIOC,LL_GPIO_PIN_0,LL_GPIO_SPEED_FREQ_VERY_HIGH);

//PA4  
	   LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_4);             
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_4,LL_GPIO_PULL_DOWN);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_4,LL_GPIO_MODE_INPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_4,LL_GPIO_SPEED_FREQ_VERY_HIGH);	 	

//PA3  
	   LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_3);             
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_3,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_3,LL_GPIO_MODE_OUTPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_3,LL_GPIO_SPEED_FREQ_VERY_HIGH);	 
		 
//PA1  
	   LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_1);     //LL_GPIO_SetOutputPin      
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_1,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_1,LL_GPIO_MODE_OUTPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_1,LL_GPIO_SPEED_FREQ_VERY_HIGH);	 			 
		 
		 
//PA0  
	   LL_GPIO_SetOutputPin(GPIOA,LL_GPIO_PIN_0);           
	   LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_0,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_0,LL_GPIO_MODE_OUTPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_0,LL_GPIO_SPEED_FREQ_VERY_HIGH);			 
		 
//PB0  
	   LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_0);           
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_0,LL_GPIO_PULL_NO);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_0,LL_GPIO_MODE_OUTPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_0,LL_GPIO_SPEED_FREQ_VERY_HIGH);				 

//PB1  USB
	   LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_1);           
	   LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_1,LL_GPIO_PULL_DOWN);
  	 LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_1,LL_GPIO_MODE_INPUT);			 
		 LL_GPIO_SetPinSpeed(GPIOB,LL_GPIO_PIN_1,LL_GPIO_SPEED_FREQ_VERY_HIGH);	

	
	
     Chrg_Weak_Init();
     HEAT_Weak_Init();
     KEY_Weak_Init();
     Mic_Weak_Init();
     Swc_Weak_Init();
	

}

/**
  * @brief  进入STOP模式
  * @param  无
  * @retval 无
  */
void APP_EnterStop(void)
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

u8 usb_ad_bit_temp1 = 0;
u8 usb_ad_bit_temp = 0;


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

  if(BatInfo.Usb_Ad_Volt >= 300)
  {
    if(!USBIN)
    {
      Sleep_Error = 1;
    }
    usb_ad_bit_temp = 1;
  }
  else
  {
    usb_ad_bit_temp = 0;
  }
}

__STATIC_INLINE void Sleep_ResetWakeState(void)
{
  Wake_Interrupt_Flag = 0;
  Atuo_Poweroff_Time = 0;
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

  if(BatInfo.Usb_Ad_Volt >= 300)
  {
    usb_ad_bit_temp1 = 1;
  }
  else
  {
    usb_ad_bit_temp1 = 0;
  }

  if(usb_ad_bit_temp != usb_ad_bit_temp1)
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


void enter_stop(void)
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
	 
   if(BatInfo.Bat_Leve_Delay_Cnt || USBIN){SysInfo.Sleep_Time = 30;}
	 else if(!SysInfo.Sleep_Time)
	 {
			OutOffDeal();
		  Dispinfo.Disp_Task = Idle;
	    enter_stop();
	    Sys_Init();
	    SysInfo.Sleep_Time = 30;
	 }
}



