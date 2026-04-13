#ifndef _BATERRY_H
#define _BATERRY_H

#include "base_types.h"

typedef  struct
{
  
	 u16   Bat_Volt;
	 u16   adc_value;
   u16   test_value_1v2;
   u8    Bat_Low_Lock;
	 u8    Bat_Leve;  
   u8    Oil_Leve;
   u32   Oil_Time;
	 u8    Bat_Leve_Last; 
   u16    Bat_Leve_Cnt;
	 u16   Bat_force_up_Cnt;
   u32   Bat_Leve_Data;	
	 u8    Bat_Leve_Delay_Cnt;
	 u16   Bat_ChargeIc_Up_Cnt;
   u16   Bat_Charge_Up_Cnt;
   u16   Bat_Charge_Error_Up_Cnt;
	
	 u16   Bat_Outloading_DowmTime;
	 u8    git;
	
	 u32   Bat_Mos_On_Time;   
	 //u32   Bat_Out_Smok_Max_Time;
	 //u32   Bat_Out_Smok_Max_Last_Time;
	 u8    Bat_Down_En;
	
	 u8    Percent_Level;
	 u8    Percent_Level_Buff;
	
	
	 u8    Ovp_En;
	 u8    OvpOn_Cnt;
	 u8    OvpOff_Cnt;
	 u16   Usb_Ad_Volt;
	
	
	 u8    Usb_Full_Flag;
	 u16    Usb_Full_Flag_Cnt;
	 u8    Usb_Led_Twinkle_Cnt;
	 u8    Usb_Paoma_Cnt;
	 u8    Usb_Paoma_Time;
   u8    Charge_Disp_Flg;
	 u16   Usb_Disp_Long_Cnt;
	 
	 u16   Usb_Disp_Full_Cnt;
	 
	 
	 u8    Bat_Chrg_Up_OnlyFlg;
	 u8    Usb_Half_Acre_Flag;

	 u8    No_Bat_Chrg_Flag;

}BatInfoTypedef;




extern BatInfoTypedef   BatInfo;


void          BatVoltage(void);
void          Get_Bat_Leve_Map(void);
void          Get_Bat_Leve(void);
void          Smok_Start_Bat_Leve_Deal(void);
void  			  Get_Power_Rest_BatLeve(void);
void          Check_Ver12_Volt(void);





extern const  u16 _t_list_digit_list_d1[];





#define BAT_LEVE_0     3200
#define BAT_LEVE_1     3650
#define BAT_LEVE_2	   3700
#define BAT_LEVE_3	   3760
#define BAT_LEVE_4	   3880




#define USB_BAT_LEVE_0 3300
#define USB_BAT_LEVE_1 3750
#define USB_BAT_LEVE_2 3950
#define USB_BAT_LEVE_3 4120





#define BAT_DOWM_MAXTIME  50
#define BAT_DOWM_MINTIME  32



#endif



