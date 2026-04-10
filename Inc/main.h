/**
  ******************************************************************************
  * @file    main.h
  * @author  MCU Application Team
  * @brief   Header for main.c file.
  *          This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ms32c001_ll_rcc.h"
#include "ms32c001_ll_bus.h"

#include "ms32c001_ll_system.h"
#include "ms32c001_ll_cortex.h"
#include "ms32c001_ll_utils.h"
#include "ms32c001_ll_pwr.h"
#include "ms32c001_ll_gpio.h"
#include "ms32c001_ll_adc.h"
#include "ms32c001_ll_iwdg.h"
#include "ms32c001_ll_tim.h"
#include "ms32c001_ll_lptim.h"

#if defined(USE_FULL_ASSERT)
#include "ms32_assert.h"
#endif /* USE_FULL_ASSERT */

extern volatile   u8   Data_a                   __attribute__((at(0x200005F0)));
extern volatile   u8   Data_b                   __attribute__((at(0x200005F1)));
extern volatile   u8   Bat_Leve                 __attribute__((at(0x200005F2)));

/* Private includes ----------------------------------------------------------*/
/* Private defines -----------------------------------------------------------*/
/* Exported variables prototypes ---------------------------------------------*/
/* Exported functions prototypes ---------------------------------------------*/
void APP_ErrorHandler(void);
void  Set_Data_1(void);
void  Set_Data_2(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT MS *****END OF FILE******************/

