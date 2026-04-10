#include "user.h"


OutInfoTypedef    OutInfo;

u8   R3_Ms;
u8   Out_Mode;//1:左口味  2：右口味 3：双口味
u8   Need_Change_Flag;

u8   Out_Led_Disp_En;

void   OutOffDeal(void)
{  
	   Breath_Disp();
     OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
	   MOS1_OFF;
//     MOS2_OFF; 
		 CLR_OUTSTART;
		 CLR_OUTLOAD;
		 //CLR_PREHEAT;
     OUT_IO_ATUO_DIGA();
	   Dispinfo.No_Disp_State = 0;
	   OutInfo.Out_Duty_Main_Deal_Flag = 0;
		 Clr_Data();
	 
}







void   Get_Out_Volt(void)
{ 

       
}




void    Out_Deal(void)
{  
	 if(OUTSTART)
   {
	     CLR_OUTSTART;
		 
		   if(USBIN || Dispinfo.Disp_Error_En || !SysInfo.Power_On_Flag){return;}
		   OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
			 Ledinfo.Led_Num = 0;
			 Dispinfo.Disp_Num = 0;
		   MOS1_OFF;//MOS2_OFF;
			 Dispinfo.Disp_Task =Idle;
			 CLR_OUTLOAD;
			 Clr_Data();
		   
			 Dispinfo.Disp_Task = 0;
		   Dispinfo.No_Disp_State = 1;
			 SEG_ALL_IN;
		   BatVoltage();
		 
			 if(BatInfo.Bat_Volt <= 3300||!BatInfo.Bat_Leve)
			 { 
				 BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last = 0;
			   Disp_Bat_Low;
			   return;
			 }
			 
			 Smok_Start_Bat_Leve_Deal();
			 Set_Data();
			 OUT_IO_DIGA_ATUO();
			 
			 
       
			 
			 OutInfo.Short_Volt = 1;
			 MOS1_ON;R3_Ms = 2;
			 while(R3_Ms)
			 {
				 OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
				 if(OutInfo.Out_Adc_Volt <= 3820)
				 {
						Disp_Low_Heat;
						break;
			   }
			 }
			 MOS1_OFF;
			 
//        if ((!HEATIN))
//       {
//         Disp_No_Heat;
//         return;
//       }
       Dispinfo.No_Disp_State = 0;
       
		    if(Dispinfo.Disp_Task == Idle)
			 {  
				 
				 OutInfo.Smok_Time = 80;
				 OutInfo.Out_Pwm_Cycle = 0;
         OutInfo.Out1_Pwm_Duty = DUTY_MAX_VOLT;
         MOS1_ON;

         if(Out_Mode == 0)
				 {OutInfo.Set_Out_Volt = 2950;}//正常输出3.20V}
				 else
				 {OutInfo.Set_Out_Volt = 3150;}//正常输出3.20V}
         
				 Breath_En();
         Dispinfo.sys_led_display_isr_cnt = 1;
         Dispinfo.sys_Display_Cnt = 1;
         Dispinfo.sys_Display_Oil_Cnt = 1;
         Dispinfo.Disp_Out_Data = 0;
				  OutInfo.Bat_Low_Cnt = 0;
			    OutInfo.No_Heat_Cnt = 0;
				  Get_Bat_Leve_Map();
          //Get_Oil_Data();
					OutInfo.R_Mos1_Time = 0; OutInfo.R_Mos2_Time = 0; 
          SET_OUTLOAD;Out_Led_Disp_En = 0;
					OutInfo.Out_Mos_Interrup_Ctr_Flag = 1;
			 }
		 
	 }
	 if(OUTLOAD)
	 { 
			{
			    if(OutInfo.R_Mos1_Time > 1)
					{
					   OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);
					   if(OutInfo.R_Mos1_Time > 1)
						 {
						    if(OutInfo.Out_Adc_Volt < 3200){ Disp_Low_Heat; return;}
						 }
					}			 
			}


		 
	   if(!OutInfo.Smok_Time)
		 { 
				Disp_SmokOver;
				return;
		 }
	   
		 if(OutInfo.Out_Duty_Main_Deal_Flag == 1)
		 {
		    OutInfo.Out_Duty_Main_Deal_Flag = 0;
			  Dispinfo.No_Disp_State = 1;
			  SEG_ALL_IN;
			  BatVoltage();
			 
     
			 
			  if(BatInfo.Bat_Volt <= 2800){OutInfo.Bat_Low_Cnt++;}
				if(OutInfo.Bat_Low_Cnt >= 5)
				{
						OutInfo.Bat_Low_Cnt = 0; 
						BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last = 0;
				    Disp_Bat_Low;
				    return;  
				}	
				
				//if(Out_Mode == 1)
				
				   OutInfo.Out_Adc_Volt = GetADCValue(OUT1_CHANNEL);Dispinfo.No_Disp_State = 0;
					 OutInfo.Out1_Volt = (u32)OutInfo.Out_Adc_Volt*BatInfo.Bat_Volt>>12;
					
					if(OutInfo.Out1_Volt >= 2000)
					{
					   OutInfo.Out_Pwm_Duty_Temp =  (u32)OutInfo.Set_Out_Volt*100ul/OutInfo.Out1_Volt;
					   
					   if(OutInfo.Out_Pwm_Duty_Temp >= DUTY_MAX_VOLT){  OutInfo.Out1_Pwm_Duty = DUTY_MAX_VOLT;}
				     else if(OutInfo.Out_Pwm_Duty_Temp <= DUTY_MIN_VOLT){OutInfo.Out1_Pwm_Duty  = DUTY_MIN_VOLT;}
					   else{OutInfo.Out1_Pwm_Duty  = ((OutInfo.Out_Pwm_Duty_Temp * OutInfo.Out_Pwm_Duty_Temp)/DUTY_MAX_VOLT) ;}
				 }	 
				
				
		 }
		 
	 
	 }
	 else
	 {  
		  if(OutInfo.Out_Mos_Interrup_Ctr_Flag)
			{
	      OutOffDeal();
	    }
	 }
}








