#include "user.h"



volatile ScanInfoTypedef  ScanInfo;

#define PORTSCAN_USB_PRESENT_MV       500U
#define PORTSCAN_USB_DEBOUNCE_TICKS   10U
#define PORTSCAN_KEY_DEBOUNCE_TICKS   2U
#define PORTSCAN_KEY_LONG_TICKS       200U
#define PORTSCAN_KEY_CLEAR_TICKS      30U
#define PORTSCAN_KEY_RELEASE_TICKS    1U
#define PORTSCAN_OUT_MODE_MAX         19U
#define PORTSCAN_OUT_MODE_RESET       7U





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
		   Disp_Smok_Stop;
	 }
}



void   Power_Rest_Scan(void)
{
		 //u8 i;
  	 Get_Usb_Ad();
		 if(BatInfo.Usb_Ad_Volt > PORTSCAN_USB_PRESENT_MV)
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
		if(MIC_IO)
		{ 
			ScanInfo.Mic_En = 1;
		}
		else
		{
			ScanInfo.Mic_En = 0;
		}

    if(!HEAT_1_IO)
    {
      ScanInfo.Heat_En = 1;
    }
		else
		{
		  ScanInfo.Heat_En = 0;
		}

}

__STATIC_INLINE void Key_ChangeOutputModeIfNeeded(void)
{
  if(Dispinfo.Disp_Task == Dis_Start && Need_Change_Flag)
  {
    if(Out_Mode < PORTSCAN_OUT_MODE_MAX)
    {
      Out_Mode++;
    }
    else
    {
      Out_Mode = PORTSCAN_OUT_MODE_RESET;
    }
    Disp_NowStar_Data;
  }
}

__STATIC_INLINE void Key_HandleReleaseConfirmed(void)
{
  ScanInfo.Key_Up_Cnt = 0;
  if(!ScanInfo.Key_Long_Flag)
  {
    Key_ChangeOutputModeIfNeeded();
  }

  ScanInfo.Key_En = 0;
  if(Need_Change_Flag)
  {
    ScanInfo.Key_Clear_Cnt = PORTSCAN_KEY_CLEAR_TICKS;
  }
  else
  {
    ScanInfo.Key_Clear_Cnt = PORTSCAN_KEY_RELEASE_TICKS;
  }
  ScanInfo.Key_Long_Cnt = 0;
  ScanInfo.Key_Long_Flag = 0;
}

__STATIC_INLINE void Key_HandleLongPress(void)
{
  if(!ScanInfo.Key_Long_Flag)
  {
    if(ScanInfo.Key_Long_Cnt < PORTSCAN_KEY_LONG_TICKS)
    {
      ScanInfo.Key_Long_Cnt++;
    }
    else
    {
      ScanInfo.Key_Long_Flag = 1;
      if(POWER_STATE)
      {
        CLR_POWEROFF;
      }
      else
      {
        SET_POWERON;
      }
      Disp_NowStar_Data;
      ScanInfo.Key_Num = 0;
      ScanInfo.Key_Clear_Cnt = 0;
    }
  }
}

__STATIC_INLINE void Key_HandlePressedState(void)
{
  if(KEY_IO)
  {
    if(ScanInfo.Key_Up_Cnt < PORTSCAN_KEY_DEBOUNCE_TICKS)
    {
      ScanInfo.Key_Up_Cnt++;
    }
    else
    {
      Key_HandleReleaseConfirmed();
    }
  }
  else
  {
    ScanInfo.Key_Down_Cnt = 0;
    Key_HandleLongPress();
  }
}

__STATIC_INLINE void Key_HandlePressConfirmed(void)
{
  ScanInfo.Key_Down_Cnt = 0;
  ScanInfo.Key_En = 1;
  if(Dispinfo.Disp_Task == Dis_Start)
  {
    Need_Change_Flag = 1;
  }
  Disp_NowStar_Data;

  if(ScanInfo.Key_Num < 1)
  {
    ScanInfo.Key_Num++;
  }
  ScanInfo.Key_Clear_Cnt = PORTSCAN_KEY_CLEAR_TICKS;
}

__STATIC_INLINE void Key_HandleIdleState(void)
{
  if(!KEY_IO)
  {
    if(ScanInfo.Key_Down_Cnt < PORTSCAN_KEY_DEBOUNCE_TICKS)
    {
      ScanInfo.Key_Down_Cnt++;
    }
    else
    {
      Key_HandlePressConfirmed();
    }
  }
  else
  {
    ScanInfo.Key_Up_Cnt = 0;

    if(!ScanInfo.Key_Clear_Cnt)
    {
      if((!ScanInfo.Key_Long_Flag) && (ScanInfo.Key_Num == 1))
      {
        if(Need_Change_Flag)
        {
          Need_Change_Flag = 0;
          Disp_NowStar_Data;
        }
      }
    }
  }
}

__STATIC_INLINE void Key_UpdateClearWindow(void)
{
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

void Key_Scan(void)
{
  if(ScanInfo.Key_En)
  {
    Key_HandlePressedState();
  }
  else
  {
    Key_HandleIdleState();
  }

  Key_UpdateClearWindow();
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
		   if(ScanInfo.Mic_En_Cnt < 2){ScanInfo.Mic_En_Cnt++;SysInfo.Sleep_Time = 30;}
			 else
			 {
			    ScanInfo.Mic_En = 1;ScanInfo.Mic_En_Cnt = 0;
				  OutOffDeal();
				  if((!USBIN) )//
				  {
						SET_OUTSTART;
				  }
			 }
		 }else{ScanInfo.Mic_En_Cnt = 0;}
	
	}
}



void  Heat_Scan(void)
{
	//u8 i;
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
					//Heat_Short_flag = 0;
					CLR_HIGHTHEATFLAG;
					//Disp_HEAT_OUT_Even;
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
        ScanInfo.Heat_En = 1;
				ScanInfo.Heat_En_Cnt = 0;
        SET_HEATIN;
				Disp_HEAT_IN_Even;
      }
    }
		else
		{
			ScanInfo.Heat_En_Cnt = 0;
		}
  }
}

__STATIC_INLINE void Usb_Scan_WhenConnected(void)
{
  if(BatInfo.Usb_Ad_Volt < PORTSCAN_USB_PRESENT_MV)
  {
    if(ScanInfo.UsbOut_Delay_Cnt < PORTSCAN_USB_DEBOUNCE_TICKS)
    {
      ScanInfo.UsbOut_Delay_Cnt++;
    }
    else
    {
      ScanInfo.UsbOut_Delay_Cnt = 0;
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
  }
  else
  {
    ScanInfo.UsbOut_Delay_Cnt = 0;
  }
}

__STATIC_INLINE void Usb_Scan_WhenDisconnected(void)
{
  if(BatInfo.Usb_Ad_Volt >= PORTSCAN_USB_PRESENT_MV)
  {
    if(ScanInfo.UsbIn_Delay_Cnt < PORTSCAN_USB_DEBOUNCE_TICKS)
    {
      ScanInfo.UsbIn_Delay_Cnt++;
      SysInfo.Sleep_Time = 30;
    }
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
    }
  }
  else
  {
    ScanInfo.UsbIn_Delay_Cnt = 0;
  }
}

__STATIC_INLINE void Usb_Scan(void)
{
  Get_Usb_Ad();

  if(ScanInfo.Usb_En)
  {
    Usb_Scan_WhenConnected();
  }
  else
  {
    Usb_Scan_WhenDisconnected();
  }
}





void  Port_Scan(void)
{
	  if(Dispinfo.Disp_Task == PowerOnFast || Dispinfo.Disp_Task == PowerOnReset ){return;}// 
    if(Dispinfo.Disp_Task == LowRes ){return;}
    Mic_Scan();
    Key_Scan();
		if((!OUTSTART) &&(!OUTLOAD))
		{
			Heat_Scan();
		}


    Usb_Scan();
}


