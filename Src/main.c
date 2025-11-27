#include "user.h"



volatile   u8   Data_a                   __attribute__((at(0x200005F0)));
volatile   u8   Data_b                   __attribute__((at(0x200005F1)));
volatile   u8   Data_c                   __attribute__((at(0x200005F2)));
volatile   u8   Bat_Leve_Dat            __attribute__((at(0x200005F3))); 
volatile   u8   Out_Leve_Data            __attribute__((at(0x200005F4)));
volatile   u8   Bat_Percent_Level_Buff   __attribute__((at(0x200005F5)));
volatile   u32  Oil_Time_Data            __attribute__((at(0x200005F8)));

u32 Data1_Verify;
u32 Data2_Verify;
u32 Data3_Verify;


void     Set_Data(void)
{

  Data_a = 0XAA;
  Data_b = 0XBB;
  Data_c = 0XCC;
  Bat_Leve_Dat  = BatInfo.Bat_Leve;
	Oil_Time_Data  = BatInfo.Oil_Time;
  if(Out_Mode == 1)
	{
	  Out_Leve_Data  = 1;
	}
	else
	{
	  Out_Leve_Data  = 0;
	}
}




void     Clr_Data(void)
{

  Data_a = 0X00;
  Data_b = 0X00;
  Data_c = 0X00;

}


u8     Deal_Data(void)
{
   if(Data_a == 0XAA&&Data_b == 0XBB&&Data_c == 0XCC)
   {  
		     BatInfo.Bat_Leve = Bat_Leve_Dat ;
		     OutInfo.Short_Volt = Out_Leve_Data;
		     Out_Mode = Out_Leve_Data;
		     BatInfo.Bat_Leve_Last = BatInfo.Bat_Leve;
         BatInfo.Oil_Time = Oil_Time_Data;
	       return 1;
	 }
	 else{return 0;  }

}

u8 Chrg_Cnt;
u8 Chrg_Time;
u8 Chrg_Flag;

u8  Test1;
u8  Test2;

int main(void)
{
  /* Configure Systemclock */
	LL_IWDG_ReloadCounter(IWDG);
  APP_SystemClockConfig();
	Gpio_Init();
	adc_init();
    iwdg_init();
	timer14_init();
  APP_LptimConfig();
	Power_Rest_Scan();
	MOS1_OFF;//MOS2_OFF;
	if(Deal_Data()){Disp_Low_Heat;}           //短路
	else
	{   
		  Disp_Power_Fast;
      BatInfo.Oil_Time = 0;
			Out_Mode = 0;
	} 
	SET_POWERON;
	Check_Ver12_Volt();
	SysInfo.Power_On_Flag = 1;
	Clr_Data();
	ScanInfo.Key_Up_Cnt = 0;
	ScanInfo.Key_Down_Cnt = 0;
	ScanInfo.Key_Num = 0;
	
	while(1)
	{
       Out_Deal();
		   Disp_Waring_Deal();
       if(SysInfo._1ms_Flag)
			 {
			    SysInfo._1ms_Flag = 0;
				  LL_IWDG_ReloadCounter(IWDG);
			 }
			 if(SysInfo._10ms_Flag)
       {
			   SysInfo._10ms_Flag = 0;
         DISP_Deal(); 
				 Port_Scan();
			 } 
			 if(SysInfo._100ms_Flag)
       {
			   SysInfo._100ms_Flag = 0;
			   Get_Bat_Leve();
         Sleep();
			 } 
	
	}
}






/**
  * @brief  Error handling function
  * @param  None
  * @retval None
  */
void Error_Handler(void)
{
  /* Infinite loop */
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file：Pointer to the source file name
  * @param  line：assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User can add His own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT MS *****END OF FILE******************/
