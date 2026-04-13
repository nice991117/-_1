#include "baterry.h"

#include "Disp.h"
#include "adc.h"
#include "app_config.h"
#include "main.h"
#include "portscan.h"
#include "sys.h"
#include "typedef.h"

// 电池电压阈值表（示例值，需根据实际校准）
static const u16 bat_thresholds[] = {
   3300,3350,3400,3430,3443,3454,3465,3474,3484,3492,
   3500,3508,3517,3525,3533,3540,3549,3557,3567,3575,
   3585,3595,3604,3614,3623,3633,3644,3653,3662,3670,
   3678,3685,3691,3697,3701,3705,3709,3713,3716,3719,
   3720,3724,3726,3727,3729,3730,3733,3735,3736,3737,
   3740,3744,3746,3750,3753,3756,3761,3765,3770,3775,
   3781,3785,3791,3797,3802,3808,3813,3820,3827,3834,
   3840,3848,3855,3861,3868,3876,3885,3893,3900,3908,
   3916,3925,3932,3942,3949,3958,3968,3979,3991,4004,
   4015,4026,4036,4045,4055,4067,4078,4080,4090,4100,
};

#define MAX_BAT_LEVEL (sizeof(bat_thresholds)/sizeof(bat_thresholds[0]))
#define BAT_THRESHOLD_SEARCH_MIN_INDEX  1U
#define BAT_THRESHOLD_SEARCH_MAX_INDEX  (APP_CFG_BAT_LEVEL_MAX - 1U)

//static inline u8 bat_min(u8 a, u8 b) {
//    return (a < b) ? a : b;
//}

const  u16 _t_list_digit_list_d1[]=
{
		0X3F,
		0X6 ,
		0X5B,
		0X4F,
		0X66,
		0X6D,
		0X7D,
		0X7 ,
		0X7F,
		0X6F,
};


BatInfoTypedef   BatInfo;

__STATIC_INLINE void Bat_RefreshActivityTimer(void)
{
  Sys_RefreshActivityTimer();
}

__STATIC_INLINE u8 Bat_IsUsbChargeRising(void)
{
  return (CHRG_IO && BatInfo.Bat_Leve < APP_CFG_BAT_LEVEL_MAX);
}

__STATIC_INLINE void Bat_CommitLevelAfterDelay(u16 limit)
{
  if(BatInfo.Bat_Leve_Cnt < limit)
  {
    BatInfo.Bat_Leve_Cnt++;
  }
  else
  {
    BatInfo.Bat_Leve_Cnt = 0;
    BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last;
    BatInfo.Bat_Chrg_Up_OnlyFlg = 0;
  }
}

__STATIC_INLINE void Bat_SyncLevelNow(void)
{
  BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last;
}

__STATIC_INLINE void Bat_RequestLevelUp(void)
{
  BatInfo.Bat_Leve_Last++;
  BatInfo.Bat_Chrg_Up_OnlyFlg = 1;
}

void    Check_Ver12_Volt(void)
{
  uint32_t vref12_buf;

  //	BatInfo.test_value_1v2 = Adc_CalBatRef();
	vref12_buf=(READ_REG(*((uint32_t *)(UID_BASE + 0x20U))));
	BatInfo.test_value_1v2=((vref12_buf>>28)*1000)+(((vref12_buf>>24)&0x0f)*100)+(((vref12_buf>>20)&0x0f)*10)+((vref12_buf>>16)&0x0f);
	if((BatInfo.test_value_1v2 > APP_CFG_BAT_VREF_MAX_MV) || (BatInfo.test_value_1v2 < APP_CFG_BAT_VREF_MIN_MV))
	{
		BatInfo.test_value_1v2 = APP_CFG_BAT_VREF_DEFAULT_MV;
	}
}

void     BatVoltage(void)
{
#if 0	
  BatInfo.adc_value= GetADCValue(BAT_CHANNEL);//sample vfent
	BatInfo.test_value_1v2 = Adc_CalBatRef();
  BatInfo.Bat_Volt =  (u32)BatInfo.test_value_1v2*4095ul/BatInfo.adc_value;
#else

  BatInfo.adc_value= GetADCValue(BAT_CHANNEL);//sample vfent
  if(BatInfo.adc_value == 0)
  {
    BatInfo.Bat_Volt = 0;
    return;
  }
  BatInfo.Bat_Volt =  (u32)BatInfo.test_value_1v2*4096ul/BatInfo.adc_value;

#endif	
}



void  Get_Bat_Leve_Map(void)
{
	u8 Temp;
	Temp = BatInfo.Bat_Leve;
	if(Temp >= 100)
	{
		BatInfo.Bat_Leve_Data = ((_t_list_digit_list_d1[9] << 7)| (_t_list_digit_list_d1[9]));
	}
	else
	{
	  BatInfo.Bat_Leve_Data = _t_list_digit_list_d1[Temp%10];
		if(Temp >= 10)
		{
		  BatInfo.Bat_Leve_Data |= (_t_list_digit_list_d1[Temp/10] << 7);
		}
		else
		{
		  ;
		}
	}
	BatInfo.Bat_Leve_Data |= DISP_PERCENT_LOGO|DISP_LIGHT_LOG;
}




void Get_Power_Rest_BatLeve(void)
{
  //u8	Temp = 1;
		BatVoltage();
    if(BatInfo.Bat_Volt <= APP_CFG_BAT_REST_EMPTY_MV)
    {
      BatInfo.Bat_Leve_Last = 0;
    }/* 边界保护 */
    else if(BatInfo.Bat_Volt >= APP_CFG_BAT_REST_FULL_MV)
    {
      BatInfo.Bat_Leve_Last = APP_CFG_BAT_LEVEL_MAX;
    }
    else
    {
//      for (Temp = 1; Temp < 99; Temp++)
//      {
//        if (BatInfo.Bat_Volt < bat_thresholds[Temp])
//        {
//           BatInfo.Bat_Leve_Last = Temp;
//          break;
//        }
//      }
			  uint8_t low = BAT_THRESHOLD_SEARCH_MIN_INDEX;
        uint8_t high = BAT_THRESHOLD_SEARCH_MAX_INDEX;
        
        while(low <= high) {
            uint8_t mid = (low + high) / 2;
            if(BatInfo.Bat_Volt >= bat_thresholds[mid]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        BatInfo.Bat_Leve_Last = low;
    }
    Bat_SyncLevelNow();
}




void     Smok_Start_Bat_Leve_Deal(void)
{
			if(!BatInfo.Bat_Leve_Delay_Cnt)
			{
					if(BatInfo.Bat_Leve <= 1)
					{
						BatInfo.Bat_Leve_Last = 1;
					}
					else
          {
            if (BatInfo.Bat_Volt < bat_thresholds[BatInfo.Bat_Leve_Last - 1])
            {
							if(BatInfo.Bat_Down_En == 1)
							{
								BatInfo.Bat_Down_En = 0;
								BatInfo.Bat_Leve_Last--;
								BatInfo.Bat_Outloading_DowmTime = 0;
							}
            }
          }
          Bat_SyncLevelNow();
			}
}







void   Get_Bat_Leve(void)
{
   if(OUTLOAD)
	 {    
			BatInfo.Bat_Leve_Delay_Cnt = APP_CFG_BAT_OUTLOAD_DELAY_TICKS;
		  if(BatInfo.Bat_Leve > 1)
			{
		    if(BatInfo.Bat_Outloading_DowmTime < APP_CFG_BAT_OUTLOAD_DOWN_MAXTIME){BatInfo.Bat_Outloading_DowmTime++;}
		    else
		    {
		    	BatInfo.Bat_Outloading_DowmTime = 0;
					BatInfo.Bat_Down_En = 2;
//		    	BatInfo.Bat_Leve_Last--;
//		    	BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last;
		    }
		  }
			return; 
	 }
	 if(BatInfo.Bat_Leve_Delay_Cnt){BatInfo.Bat_Leve_Delay_Cnt--;Bat_RefreshActivityTimer();}
   else
	 {  
		 
		  BatVoltage();
		  if(USBIN)
			{
				Bat_RefreshActivityTimer();
				
				if(BatInfo.Ovp_En){return;}
				
				if(Bat_IsUsbChargeRising())
				{
					if(BatInfo.Bat_Chrg_Up_OnlyFlg == 0)
          {
             Bat_RequestLevelUp();
          }
				}
				if(BatInfo.Bat_Leve < APP_CFG_BAT_LEVEL_MAX)
				{
          if(BatInfo.Bat_Chrg_Up_OnlyFlg == 0)
          {
           if (BatInfo.Bat_Volt >= bat_thresholds[BatInfo.Bat_Leve] + APP_CFG_BAT_CHARGE_STEP_HYST_MV)
           {
             Bat_RequestLevelUp();
           }
					 else
					 {
					    if(++BatInfo.Bat_force_up_Cnt > APP_CFG_BAT_FORCE_UP_TICKS)
							{
									BatInfo.Bat_force_up_Cnt = 0;
                  Bat_RequestLevelUp();
							}
					 }
          }
        }
        else
				{
				  ;
				}					
			}	 
		  else
			{
					;
			}
				if(BatInfo.Bat_Leve_Last != BatInfo.Bat_Leve)
			{
				if(USBIN)
				{
					if(Bat_IsUsbChargeRising())
					{
            Bat_CommitLevelAfterDelay(APP_CFG_BAT_COMMIT_FAST_TICKS);//5s
					}
					else
					{
            Bat_CommitLevelAfterDelay(APP_CFG_BAT_COMMIT_SLOW_TICKS);//36.5s
				  }
				}
				else
				{
//					if(BatInfo.Bat_Leve_Cnt < 5 )//2.5s
//				  {
//				  	BatInfo.Bat_Leve_Cnt++;
//				  }
//				  else
//				  {
//				  	BatInfo.Bat_Leve_Cnt = 0;
//				  	BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last;
//            BatInfo.Bat_Chrg_Up_OnlyFlg = 0;
//				  }
				}

			}
			else
			{
				BatInfo.Bat_Leve_Cnt = 0;
			}
	}
}




















