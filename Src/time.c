#include "time.h"
#include "main.h"






void timer14_init(void)
{
	LL_APB1_GRP2_EnableClock(RCC_APBENR2_TIM14EN);
	/* Configure TIM14 */
  LL_TIM_InitTypeDef TIM14CountInit = {0};
	
  TIM14CountInit.ClockDivision       = LL_TIM_CLOCKDIVISION_DIV1;/* tDTS=tCK_IN                      */
  TIM14CountInit.CounterMode         = LL_TIM_COUNTERMODE_UP;    /* Counter used as upcounter        */
  TIM14CountInit.Prescaler           = 24-1;                   /* clock prescaler£º8000            */
  TIM14CountInit.Autoreload          = 100-1;                   /* Autoreload value£º3000           */
  TIM14CountInit.RepetitionCounter   = 0;                        /* Repetition counter value£º0      */
  /* Initialize TIM14*/
  LL_TIM_Init(TIM14,&TIM14CountInit);
	
  /* Clear the update interrupt flag (UIF).  */
  LL_TIM_ClearFlag_UPDATE(TIM14);
  /*Enable update interrupt (UIE) */
  LL_TIM_EnableIT_UPDATE(TIM14);
  /*Enable TIM14 */
  LL_TIM_EnableCounter(TIM14);
  /*Enable UPDATE interrupt */
  NVIC_EnableIRQ(TIM14_IRQn);
  NVIC_SetPriority(TIM14_IRQn,0);

}
