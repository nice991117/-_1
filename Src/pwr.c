#include "pwr.h"
#include "user.h"




void iwdg_init(void)
{
	 /* Enable LSI */
  LL_RCC_LSI_Enable();
  while (LL_RCC_LSI_IsReady() == 0U) {;}
  /* Enable IWDG */
  LL_IWDG_Enable(IWDG);
  /* Enable write access to IWDG_PR, IWDG_RLR and IWDG_WINR registers */
  LL_IWDG_EnableWriteAccess(IWDG);
  /* Set IWDG prescaler */
  LL_IWDG_SetPrescaler(IWDG, LL_IWDG_PRESCALER_32); /* T=1MS */
	//×î´ó4095
  LL_IWDG_SetReloadCounter(IWDG, 3000); /* 1ms*3000=3s */
  /* Check if all flags Prescaler, Reload & Window Value Update are reset or not */
  while (LL_IWDG_IsReady(IWDG) == 0U) {;}
  //Î¹¹·
  LL_IWDG_ReloadCounter(IWDG);
}



