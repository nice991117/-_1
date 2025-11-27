#include "user.h"



ScanInfoTypedef  ScanInfo;





void    Get_Usb_Ad(void)
{
	
   BatVoltage();
   BatInfo.Usb_Ad_Volt = GetADCValue(USB_CHANNEL);
   BatInfo.Usb_Ad_Volt =  (u32)BatInfo.Bat_Volt*BatInfo.Usb_Ad_Volt>>12;
}

void   Out_Stop(void)
{
   if(OUTLOAD)
	 {   
       Breath_Disp();		 
		   Disp_Smok_Stop;
	 }
}



void   Power_Rest_Scan(void)
{

  	 Get_Usb_Ad();
		 if(BatInfo.Usb_Ad_Volt > 500)
		 {
				ScanInfo.Usb_En = 1; 
				SET_USBIN;
		 }
//		
//		 if(!KEY_IO)
//		 {
//		   ScanInfo.Key_En = 1;
//		 }
//		

//		
//		if(MIC_IO)
//		{ 
//			ScanInfo.Mic_En = 1;
//		}

//    if(!HEAT_1_IO)
//    {
//      ScanInfo.Heat_En = 1;
//    }

}

void Key_Scan(void)
{
		if(ScanInfo.Key_En)
		{
		   if(KEY_IO)
			 {
				 if(ScanInfo.Key_Up_Cnt < 2)
				 {
					ScanInfo.Key_Up_Cnt++;
				 }
				 else
				 {
					ScanInfo.Key_Up_Cnt = 0;
				 }
				  ScanInfo.Key_En = 0;ScanInfo.Key_Clear_Cnt = 50;
			 }
       else
       {
			   ScanInfo.Key_Down_Cnt = 0; 
			 }
		}
		else
		{
		   if(!KEY_IO)
			 {
			   if(ScanInfo.Key_Down_Cnt < 2){ScanInfo.Key_Down_Cnt++;}
				 else
				 {
					 ScanInfo.Key_Down_Cnt = 0;
					 ScanInfo.Key_En = 1;
					 if(Dispinfo.Disp_Task == Dis_Start && (ScanInfo.Key_Num != 2))//&& (ScanInfo.Key_Num == 0) && (POWER_STATE) && (ScanInfo.Key_Num != 1)
					 {
						if(Out_Mode == 0)
						{
							Out_Mode = 1;
						}
						else
						{
							Out_Mode = 0;
						}
					 }
						

					 if(ScanInfo.Key_Num < 3){ScanInfo.Key_Num++;}					 
					 ScanInfo.Key_Clear_Cnt = 50;       

				  }
			 }
			 else
			 {
			    ScanInfo.Key_Up_Cnt = 0;

          if(!ScanInfo.Key_Clear_Cnt)   
		      {
		        if(ScanInfo.Key_Num >= 3)
			      {
			        if(POWER_STATE)
							{
								CLR_POWEROFF;
								Disp_Poweroff_Even;
							}
				     	else
				     	{
				     		SET_POWERON;
								Disp_Poweron_Even;
				     	}
			      }
						else if(ScanInfo.Key_Num == 1)
						{
						  if(POWER_STATE)
							{
							   Disp_NowStar_Data;
							}
						}
		      }
			 }
		}
		
		if(ScanInfo.Key_Clear_Cnt)
		{
			ScanInfo.Key_Clear_Cnt--;
			SysInfo.Sleep_Time = 30;
		}
		else
		{
			ScanInfo.Key_Num = 0;
		}
}

void  Mic_Scan(void)
{
  if(ScanInfo.Mic_En)
	{
	   if(!MIC_IO)
		 {  
			  ScanInfo.Mic_En = 0;
		    Out_Stop();
		 }
	}
	else
	{
	   if(MIC_IO)
		 {
		   if(ScanInfo.Mic_En_Cnt < 1){ScanInfo.Mic_En_Cnt++;SysInfo.Sleep_Time = 30;}
			 else
			 {
			    ScanInfo.Mic_En = 1;ScanInfo.Mic_En_Cnt = 0;
				  OutOffDeal();
				 if(POWER_STATE )//&& (!USBIN)
				 {
					SET_OUTSTART;
				 }
			 }
		 }else{ScanInfo.Mic_En_Cnt = 0;}
	
	}
}



void  Heat_Scan(void)
{
  if (ScanInfo.Heat_En)
  {
      if (HEAT_1_IO)
      {
				if(ScanInfo.Heat_Dis_Cnt < 3){ScanInfo.Heat_Dis_Cnt++;}
				else
				{
					ScanInfo.Heat_Dis_Cnt = 0;
          ScanInfo.Heat_En = 0;
          CLR_HEATIN;
				}
      }
			else
			{
				ScanInfo.Heat_Dis_Cnt = 0;
			}
  }
  else
  {
    if (!HEAT_1_IO)
    {
      if (ScanInfo.Heat_En_Cnt < 3){ScanInfo.Heat_En_Cnt++;SysInfo.Sleep_Time = 30;}
      else
      {
        ScanInfo.Heat_En = 1;ScanInfo.Heat_En_Cnt = 0;
        SET_HEATIN;
      }
    }
		else
		{
			ScanInfo.Heat_En_Cnt = 0;
		}

  }
}





void  Port_Scan(void)
{
	  if(Dispinfo.Disp_Task == PowerOnFast){return;}// || Dispinfo.Disp_Task == PowerOnReset
    if(Dispinfo.Disp_Task == LowRes ){return;}
    Mic_Scan();
    Key_Scan();
    Heat_Scan();


#if 1
     Get_Usb_Ad();
#endif		 
		 
    if(ScanInfo.Usb_En)
		{    
			#if 1
		    if(BatInfo.Usb_Ad_Volt < 500)
			#else
        if(!USB_IO)
      #endif				
				{   
					  if(ScanInfo.UsbOut_Delay_Cnt < 10){ScanInfo.UsbOut_Delay_Cnt++;}
						else
						{
							ScanInfo.HeatOut_Delay_Cnt = 0;
							ScanInfo.Usb_En = 0;
							CLR_USBIN;
						  BatInfo.Usb_Full_Flag = 0;
							BatInfo.Usb_Full_Flag_Cnt = 0;
						  BatInfo.Usb_Led_Twinkle_Cnt = 0;		
							BatInfo.Bat_ChargeIc_Up_Cnt = 0;
					    BatInfo.Bat_Charge_Up_Cnt = 0;
							BatInfo.Bat_Charge_Error_Up_Cnt = 0;
							BatInfo.Bat_Leve_Cnt = 0;
							Disp_Usb_Out;
					    BatInfo.Ovp_En = 0;
						}
				}else{ScanInfo.UsbOut_Delay_Cnt = 0;}
		}
		else
		{
		   #if 1
		    if(BatInfo.Usb_Ad_Volt >= 500)
			#else
        if(USB_IO)
      #endif
			 {
			   if(ScanInfo.UsbIn_Delay_Cnt < 10){ScanInfo.UsbIn_Delay_Cnt++;SysInfo.Sleep_Time = 30;}
				 else
				 {
					  ScanInfo.UsbIn_Delay_Cnt = 0; 
					  ScanInfo.Usb_En = 1; 
				    SET_USBIN;
				    BatInfo.Usb_Full_Flag = 0;
					  BatInfo.Usb_Full_Flag_Cnt = 0;
					  BatInfo.Usb_Led_Twinkle_Cnt = 0;	
					  BatInfo.Ovp_En = 0;
					  BatInfo.Bat_ChargeIc_Up_Cnt = 0;
					  BatInfo.Bat_Charge_Up_Cnt = 0;
					  BatInfo.Bat_Charge_Error_Up_Cnt = 0;
					  BatInfo.Bat_Leve_Cnt = 0;
						BatInfo.Charge_Disp_Flg = 1;
					  Disp_Usb_In;
				 }
			 }
			 else{ScanInfo.UsbIn_Delay_Cnt = 0;}
		}
}


