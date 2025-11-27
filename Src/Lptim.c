#include "user.h"


/**
  * @brief  Error handling function
  * @param  None
  * @retval None
  */
void APP_ErrorHandler(void)
{
  /* Infinite loop */
  while (1)
  {
  }
}

void lptim_init(void)
{
	
	LL_LPTIM_InitTypeDef LPTIM_InitStruct = {0};
	 /* Set wake-up mode of the LPTIM(EXTI Line29) to event request */
  LL_EXTI_DisableIT(LL_EXTI_LINE_29);   /* Disable interrupt request for EXTI Line29 */
  LL_EXTI_EnableEvent(LL_EXTI_LINE_29); /* Enable event request for EXTI Line29 */
	
	/* Enabel LSI */
  LL_RCC_LSI_Enable();
  while(LL_RCC_LSI_IsReady() != 1)
  {
  }

  /* Select LSI as LTPIM clock source */
  LL_RCC_SetLPTIMClockSource(LL_RCC_LPTIM1_CLKSOURCE_LSI);

  /* Enable LPTIM clock */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_LPTIM1);
	
	/* Initialize LPTIM */
  LPTIM_InitStruct.Prescaler = LL_LPTIM_PRESCALER_DIV128;        /* prescaler: 128 */
  LPTIM_InitStruct.UpdateMode = LL_LPTIM_UPDATE_MODE_IMMEDIATE;  /* registers are updated after each APB bus write access */
  if (LL_LPTIM_Init(LPTIM, &LPTIM_InitStruct) != SUCCESS)
  {
    APP_ErrorHandler();
  }
}


void lptim_start(void)
{
  /* Enable LPTIM autoreload match interrupt  */
  LL_LPTIM_EnableIT_ARRM(LPTIM);

  /* Enable LPTIM */
  LL_LPTIM_Enable(LPTIM);

  /* Set autoreload value */
  LL_LPTIM_SetAutoReload(LPTIM, 256);				

  /* LPTIM starts in single mode */
  LL_LPTIM_StartCounter(LPTIM, LL_LPTIM_OPERATING_MODE_ONESHOT);
	
	LPTIM->ICR |= 1<<1;//clear ARRMCF bit
	
	delay_us(150);
	
	
}



void APP_uDelay(uint16_t us)
{
	
		for(int i=0; i<us; i++)      
		{
			__nop();__nop();__nop();__nop();__nop(); __nop();__nop();__nop();
			__nop();__nop();__nop();__nop();__nop(); __nop();__nop();__nop();
			__nop();__nop();__nop();__nop();__nop(); __nop();__nop();__nop();    
		}
}

 void APP_ConfigLptim(void)
{

		/* Enable LPTIM1 interrupt */
		NVIC_SetPriority(LPTIM1_IRQn, 0);
		NVIC_EnableIRQ(LPTIM1_IRQn);
		/* Enable LPTIM autoreload match interrupt */	
		LL_LPTIM_EnableIT_ARRM(LPTIM);
		LL_LPTIM_Disable(LPTIM);
		APP_uDelay(160); //����160us�����ӳ�
		/* Enable LPTIM */
		LL_LPTIM_Enable(LPTIM);
		/* Set autoreload value */
		LL_LPTIM_SetAutoReload(LPTIM, 512);//2800
		/* LPTIM starts in continuous mode */
		LL_LPTIM_StartCounter(LPTIM, LL_LPTIM_OPERATING_MODE_ONESHOT);	
}


void APP_LptimConfig(void)
{
	LL_LPTIM_InitTypeDef LPTIM_InitStruct = {0};
	
/* 配置LPTIM对应的EXTI Line29为事件唤醒模�?*/
  LL_EXTI_EnableIT(LL_EXTI_LINE_29);   /* 屏蔽EXTI Line29中断唤醒 */
  LL_EXTI_EnableEvent(LL_EXTI_LINE_29); /* 使能EXTI Line29事件唤醒 */

  /* ʹ��LSI */
  LL_RCC_LSI_Enable();
  while(LL_RCC_LSI_IsReady() != 1)
  {
		
  }
  
  /* ѡ��LTPIM��ʱ��ԴΪLSI */
  LL_RCC_SetLPTIMClockSource(LL_RCC_LPTIM1_CLKSOURCE_LSI);
  
  /* ʹ��LPTIM */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_LPTIM1);
  
  /* 初始化LPTIM */
  LPTIM_InitStruct.Prescaler = LL_LPTIM_PRESCALER_DIV32;         /* 128分频 */
  LPTIM_InitStruct.UpdateMode = LL_LPTIM_UPDATE_MODE_IMMEDIATE;  /* 立即更新模式 */
  if (LL_LPTIM_Init(LPTIM, &LPTIM_InitStruct) != SUCCESS)
  {
    APP_ErrorHandler();
  }
	 /* 使能LSI */
  LL_RCC_LSI_Enable();
  while(LL_RCC_LSI_IsReady() != 1)
  {
		
  }
  
  /* 选择LTPIM的时钟源为LSI */
  LL_RCC_SetLPTIMClockSource(LL_RCC_LPTIM1_CLKSOURCE_LSI);
  
  /* 使能LPTIM */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_LPTIM1);
	/* 使能NVIC中断 */
  NVIC_SetPriority(LPTIM1_IRQn, 0);
  NVIC_EnableIRQ(LPTIM1_IRQn);
	/* 使能LPTIM匹配中断 */
  LL_LPTIM_EnableIT_ARRM(LPTIM);
  
  /* 使能LPTIM */
  LL_LPTIM_Enable(LPTIM);
	
	//LL_LPTIM_Disable(LPTIM);
}


