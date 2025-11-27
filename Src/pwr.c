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
	//最大4095
  LL_IWDG_SetReloadCounter(IWDG, 3000); /* 1ms*3000=3s */
  /* Check if all flags Prescaler, Reload & Window Value Update are reset or not */
  while (LL_IWDG_IsReady(IWDG) == 0U) {;}
  //喂狗
  LL_IWDG_ReloadCounter(IWDG);
}



//修改选项字节，包括BOR,IWDG，NRST等
void option_init(void)
{
	//注意设置判断修改条件，防止出现一直修改复位
	 if((READ_BIT(FLASH->OPTR, OB_USER_SWD_NRST_MODE)!= OB_SWD_PB6_GPIO_PC0)|| (READ_BIT(FLASH->OPTR, OB_USER_BOR_EN)!= OB_BOR_ENABLE))
  {
		FLASH_OBProgramInitTypeDef OBInitCfg={0};
  /* Unlock the Flash to enable the flash control register access */
  HAL_FLASH_Unlock();
  /* Unlock the Flash to enable access to the part of flash control register that is about option byte */
  HAL_FLASH_OB_Unlock();
  /* Initialize FLASH Option Bytes PROGRAM structure */
  OBInitCfg.OptionType = OPTIONBYTE_USER;
  OBInitCfg.USERType = OB_USER_BOR_EN | OB_USER_BOR_LEV | OB_USER_IWDG_SW  | OB_USER_SWD_NRST_MODE;
  OBInitCfg.USERConfig = OB_BOR_ENABLE | OB_BOR_LEVEL_2p5_2p6 | OB_IWDG_SW  | OB_SWD_PB6_GPIO_PC0 ;
  /* Execute option byte program */
  HAL_FLASH_OBProgram(&OBInitCfg);
  /* Lock the Flash to disable the flash control register access */
  HAL_FLASH_Lock();
  /* Lock the Flash to disable access to the part of flash control register that is about option byte */
  HAL_FLASH_OB_Lock();
  /* Generate a reset and let option byte reload */
  HAL_FLASH_OB_Launch();
  }
	
}




