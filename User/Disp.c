#include "user.h"


Dispinfotypedef    Dispinfo;

Ledinfotypedef     Ledinfo;

#define   PREATH_PAOMA_MAX      11



const u32   Smoke_Paoma_List[] = 
{ 
	0x00,
	c_bit_28,
	c_bit_28|c_bit_27,
	c_bit_28|c_bit_27|c_bit_26,
	c_bit_28|c_bit_27|c_bit_26|c_bit_25,
  c_bit_28|c_bit_27|c_bit_26|c_bit_25|c_bit_24,
  c_bit_27|c_bit_26|c_bit_25|c_bit_24,
  c_bit_26|c_bit_25|c_bit_24,
  c_bit_25|c_bit_24,
  c_bit_24,
};


const u32   Oil_Paoma_List[] = 
{ 
	0X00,
	c_bit_21|c_bit_20,
	c_bit_21|c_bit_20|c_bit_23|c_bit_19|c_bit_22,
	c_bit_21|c_bit_20|c_bit_23|c_bit_19|c_bit_22|c_bit_18|c_bit_17,
	c_bit_21|c_bit_20|c_bit_23|c_bit_19|c_bit_22|c_bit_18|c_bit_17,
  c_bit_21|c_bit_20|c_bit_23|c_bit_19|c_bit_22|c_bit_18|c_bit_17,
  c_bit_21|c_bit_20|c_bit_23|c_bit_19|c_bit_22|c_bit_18|c_bit_17,
  c_bit_21|c_bit_20|c_bit_23|c_bit_19|c_bit_22,
  c_bit_21|c_bit_20,
  c_bit_21,
};


const u32   Smoke_Paoma_1_List[] = 
{ 
	0x00,
  c_bit_17,
	c_bit_17|c_bit_18,
	c_bit_17|c_bit_18|c_bit_22,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29,
  c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29|c_bit_14,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29|c_bit_14|c_bit_0|c_bit_7,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29|c_bit_14|c_bit_0|c_bit_7|c_bit_12|c_bit_8|c_bit_5|c_bit_1|c_bit_15,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29|c_bit_14|c_bit_0|c_bit_7|c_bit_12|c_bit_8|c_bit_5|c_bit_1|c_bit_15|c_bit_13|c_bit_6,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29|c_bit_14|c_bit_0|c_bit_7|c_bit_12|c_bit_8|c_bit_5|c_bit_1|c_bit_15|c_bit_13|c_bit_6|c_bit_11|c_bit_9|c_bit_4|c_bit_2|c_bit_16,
	c_bit_17|c_bit_18|c_bit_22|c_bit_19|c_bit_23|c_bit_20|c_bit_21|c_bit_24|c_bit_25|c_bit_26|c_bit_27|c_bit_28|c_bit_29|c_bit_14|c_bit_0|c_bit_7|c_bit_12|c_bit_8|c_bit_5|c_bit_1|c_bit_15|c_bit_13|c_bit_6|c_bit_11|c_bit_9|c_bit_4|c_bit_2|c_bit_16|c_bit_10|c_bit_3,
};



const u32   Oil_Paoma_1_List[] = 
{ 
  c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17|c_bit_18|c_bit_19|c_bit_20,
	c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17|c_bit_18|c_bit_19|c_bit_20,
	c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17|c_bit_18|c_bit_19,
	c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17|c_bit_18,
	c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17,
	c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16,
	c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15,
  c_bit_11|c_bit_12|c_bit_13|c_bit_14,
  c_bit_11|c_bit_12|c_bit_13,
  c_bit_11|c_bit_12,
  c_bit_11,
  0X00,
};

const u32  Disp_Bre_Paoma_List[]=
{
	0,
	0x10000000ul,
	0x8000000ul,
	0x4000000ul,
	0x2000000ul,
  0x1000000ul,
};


const u32  Disp_Dis_Bre_Paoma_List[]=
{
	0xFFFFFFFFul,
	0xEFFFFFFFul,
	0xF7FFFFFFul,
	0xFBFFFFFFul,
	0xFDFFFFFFul,
  0xFEFFFFFFul,
};

const u32  Disp_Bre1_Paoma_List[]=
{
	0,
	0x60000ul,
	0xC80000ul,
	0x300000ul,
};


const u32  Disp_Dis_Bre1_Paoma_List[]=
{
	0xFFFFFFFFul,
	0xFFF9FFFFul,
	0xFF37FFFFul,
	0xFFCFFFFFul,
};


const u32  Disp_Bre2_Paoma_List[]=
{
	0,
	0x300000ul,
	0xC80000ul,
	0x60000ul,
};


const u32  Disp_Dis_Bre2_Paoma_List[]=
{
	0xFFFFFFFFul,
	0xFFCFFFFFul,
	0xFF37FFFFul,
	0xFFF9FFFFul,
};




void  Set_Disp_Num(uint8_t num,uint16_t low,uint16_t hig,uint32_t map)
{  
	Dispinfo.Disp_Num  = num;
	Dispinfo.Disp_Time = 0;
  Dispinfo.Disp_Low_Time  = low;
	Dispinfo.Disp_High_Time  = hig;
	Dispinfo.No_Disp_State = 1;
	Dispinfo.Disp_Data  = map;
	Dispinfo.No_Disp_State = 0;
	OutInfo.Out_Duty_Main_Deal_Flag = 0;
}


void Breath_En(void)
{
  Dispinfo.Breath_Num = 1;
  Dispinfo.Breath_LM = 0;
  Dispinfo.Breath_Duty = 0;
  Dispinfo.Breath_Cycle = 0;
  Dispinfo.Breath_Count = 100;
	Dispinfo.Breath_Const = 0;
  Dispinfo.Breath_En = 1;
	Dispinfo.Breath_Data = Disp_Bre_Paoma_List[Dispinfo.Breath_Num];   
	Dispinfo.Breath_Dis_Data = Disp_Dis_Bre_Paoma_List[Dispinfo.Breath_Num];
	
	Dispinfo.Breath1_Num = 1;
  Dispinfo.Breath1_LM = 0;
  Dispinfo.Breath1_Cycle = 0;
  Dispinfo.Breath1_Count = 100;
	Dispinfo.Breath1_Const = 300;
  Dispinfo.Breath1_En = 1;
	Dispinfo.Breath1_Data = Disp_Bre2_Paoma_List[Dispinfo.Breath1_Num];   
	Dispinfo.Breath1_Dis_Data = Disp_Dis_Bre2_Paoma_List[Dispinfo.Breath1_Num];
	
	Dispinfo.Disp_Data = BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data;
	Dispinfo.Disp_EN = 1;
}


void Breath_Disp(void)
{
  Dispinfo.Breath_Num = 0;Dispinfo.Breath_LM = 0;Dispinfo.Breath_Duty = 0;Dispinfo.Breath_Count = 0;Dispinfo.Breath_En = 0;
	Dispinfo.Breath1_Num = 0;Dispinfo.Breath1_LM = 0;Dispinfo.Breath1_Cycle = 0;Dispinfo.Breath1_Count = 0;Dispinfo.Breath1_En = 0;
}



void   Get_OutGear_Data(void)
{
  if(Out_Mode == 0)
	{
	  Dispinfo.Disp_OutGear_Data = DISP_ECO_LOG;
	}
	else if(Out_Mode == 1)
	{
	  Dispinfo.Disp_OutGear_Data = DISP_BOOST_LOG;
	}
}



void Set_Breath_Num(uint8_t num,uint8_t lm,uint8_t cnt,uint16_t dat)
{
	Dispinfo.Breath_Num = num;
	Dispinfo.Breath_LM = lm;
	if(Dispinfo.Breath_LM)
  {	
		Dispinfo.Breath_Duty = 50;
	}
	else
	{
		Dispinfo.Breath_Duty = 0;
	}
	Dispinfo.Breath_Cycle = 0;
	Dispinfo.Breath_Count = cnt;
	Dispinfo.Breath_Data      = dat;    
	Dispinfo.Breath_Dis_Data  = ~dat; 
	Dispinfo.Breath_En = 1;
}


#if 1
void   Breath_Deal(void)
{
		if(Dispinfo.Breath_En)
		{
			if(Dispinfo.Breath_Cycle < Dispinfo.Breath_Count)
			{ 
				Dispinfo.Breath_Cycle+=5;
			}
			else
			{
				 Dispinfo.Breath_Cycle = 0;
				 if(Dispinfo.Breath_LM == 0)
				 {
						if(Dispinfo.Breath_Duty <= Dispinfo.Breath_Count){Dispinfo.Breath_Duty++;}
						else
						{
								if(Dispinfo.Breath_Num)
								{
									Dispinfo.Breath_LM = 1;
									Dispinfo.Breath_LM = 0;
									Dispinfo.Breath_Duty = 0;
									Dispinfo.Breath_Num++;
									if(Dispinfo.Breath_Num > 5)
									{
										Dispinfo.Breath_Num = 1;
										Dispinfo.Breath_LM = 1;
										Dispinfo.Breath_Duty = Dispinfo.Breath_Count;
									}
									Dispinfo.Breath_Data = Disp_Bre_Paoma_List[Dispinfo.Breath_Num];   
									Dispinfo.Breath_Dis_Data = Disp_Dis_Bre_Paoma_List[Dispinfo.Breath_Num];
								}
								else
								{
									Dispinfo.Breath_En = 0;
								}
						}
				 }
//				 else if(Dispinfo.Breath_LM < Dispinfo.Breath_Const)
//				 {
//						Dispinfo.Breath_LM++;
//				 }
				 else
				 {
						 if(Dispinfo.Breath_Duty > 0){Dispinfo.Breath_Duty--;}
						 else
						 {
								//if(Dispinfo.Breath_Num&&Dispinfo.Breath_Num < 100){Dispinfo.Breath_Num--;}
								
								if(Dispinfo.Breath_Num)
								{
									Dispinfo.Breath_LM = 0;
									
									Dispinfo.Breath_LM = 1;
									Dispinfo.Breath_Duty = Dispinfo.Breath_Count;
									Dispinfo.Breath_Num++;
									if(Dispinfo.Breath_Num > 5)
									{
										Dispinfo.Breath_Num = 1;
										Dispinfo.Breath_LM = 0;
										Dispinfo.Breath_Duty = 0;
									}
									Dispinfo.Breath_Data = Disp_Bre_Paoma_List[Dispinfo.Breath_Num];   
				          Dispinfo.Breath_Dis_Data = Disp_Dis_Bre_Paoma_List[Dispinfo.Breath_Num];
								}
								else
								{
									Dispinfo.Breath_En = 0;
								}
						 }
				 }
			}
			if(Dispinfo.Breath_Cycle < Dispinfo.Breath_Duty)
			{  
				Dispinfo.Disp_Data  |= Dispinfo.Breath_Data;   
			}
			else
			{   
				Dispinfo.Disp_Data  &= Dispinfo.Breath_Dis_Data; 
			}
		}
		
		if(Dispinfo.Breath1_En)
		{
			if(Dispinfo.Breath1_Cycle < Dispinfo.Breath1_Count)
			{ 
				Dispinfo.Breath1_Cycle+=5;
			}
			else
			{
				 Dispinfo.Breath1_Cycle = 0;
				 if(Dispinfo.Breath1_LM == 0)
				 {
						if(Dispinfo.Breath1_Duty <= Dispinfo.Breath1_Count){Dispinfo.Breath1_Duty++;}
						else
						{
								if(Dispinfo.Breath1_Num)
								{
									Dispinfo.Breath1_LM = 1;
									Dispinfo.Breath1_LM = 0;
									Dispinfo.Breath1_Duty = 0;
									Dispinfo.Breath1_Num++;
									if(Dispinfo.Breath1_Num > 3)
									{
										Dispinfo.Breath1_Num = 1;
										Dispinfo.Breath1_LM = 1;
										Dispinfo.Breath1_Duty = Dispinfo.Breath1_Count;
										Dispinfo.Breath1_Data = Disp_Bre1_Paoma_List[Dispinfo.Breath1_Num];   
										Dispinfo.Breath1_Dis_Data = Disp_Dis_Bre1_Paoma_List[Dispinfo.Breath1_Num];
									}
									else
									{
										Dispinfo.Breath1_Data = Disp_Bre2_Paoma_List[Dispinfo.Breath1_Num];   
										Dispinfo.Breath1_Dis_Data = Disp_Dis_Bre2_Paoma_List[Dispinfo.Breath1_Num];
									}
								}
								else
								{
									Dispinfo.Breath1_En = 0;
								}
						}
				 }
				 else if(Dispinfo.Breath1_LM < Dispinfo.Breath1_Const)
				 {
						Dispinfo.Breath1_LM++;
				 }
				 else
				 {
						 if(Dispinfo.Breath1_Duty > 0){Dispinfo.Breath1_Duty--;}
						 else
						 {
								if(Dispinfo.Breath1_Num)
								{
									Dispinfo.Breath1_LM = 0;

									Dispinfo.Breath1_LM = Dispinfo.Breath1_Const;
									Dispinfo.Breath1_Duty = Dispinfo.Breath1_Count;
									Dispinfo.Breath1_Num++;
									if(Dispinfo.Breath1_Num > 3)
									{
										Dispinfo.Breath1_Num = 1;
										Dispinfo.Breath1_LM = 0;
										Dispinfo.Breath1_Duty = 0;
										Dispinfo.Breath1_Data = Disp_Bre2_Paoma_List[Dispinfo.Breath1_Num];   
										Dispinfo.Breath1_Dis_Data = Disp_Dis_Bre2_Paoma_List[Dispinfo.Breath1_Num];
									}
									else
									{
										Dispinfo.Breath1_Data = Disp_Bre1_Paoma_List[Dispinfo.Breath1_Num];   
										Dispinfo.Breath1_Dis_Data = Disp_Dis_Bre1_Paoma_List[Dispinfo.Breath1_Num];
								  }
								}
								else
								{
									Dispinfo.Breath1_En = 0;
								}
						 }
				 }
			}
			if(Dispinfo.Breath1_Cycle < Dispinfo.Breath1_Duty)
			{  
				Dispinfo.Disp_Data  |= Dispinfo.Breath1_Data;   
			}
			else
			{   
				Dispinfo.Disp_Data  &= Dispinfo.Breath1_Dis_Data; 
			}
		}
		
		
		
}
#endif


void   Disp_Waring_Deal(void)
{
   if(Dispinfo.Disp_Warning_En)
	 {
	    Dispinfo.Disp_Warning_En = 0;
		  Get_OutGear_Data();
		  Get_Bat_Leve_Map();

		  switch(Dispinfo.Disp_Task)
			{
				case PowerOnFast:
					   Dispinfo.Disp_Error_En = 1;
             Set_Disp_Num(1,0,100,0);
				break;
				
				case PowerOnReset:
					   Dispinfo.Disp_Error_En = 1;
             Set_Disp_Num(1,0,200,DISP_ALL);//					BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data
				break;
				
				case  LowVol:
					    Dispinfo.Disp_Error_En = 1;
				      Set_Disp_Num(10,25,50,DISP_ALL);
				break;
				
				case  SmokStop:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,500,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|DISP_UI_LOG);
				break;
				
				
				case  LowRes:  //短路  口味闪烁三次
					    Dispinfo.Disp_Error_En = 1;
				      Set_Disp_Num(3,25,50,DISP_ALL);

				break;
							
				case  OverTime:
					    Dispinfo.Disp_Error_En = 1;
				      Set_Disp_Num(5,25,50,DISP_ALL);
        break;				
				
				
				case  Dis_Ovp:
				      Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,100,0);
				break;
				
				case  UsbIn:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,0,0);
				break;
				
				case  UsbOut:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,500,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|DISP_UI_LOG);
				break;
				
				case  HighRes:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(3,25,50,DISP_ALL);
				break;
				
			  case PowerOff:
			        Dispinfo.Disp_Error_En = 1;
			        //Set_Disp_Num(20,0,5,0);
				      Dispinfo.Disp_Num  = 20;
	            Dispinfo.Disp_Time = 0;
              Dispinfo.Disp_Low_Time  = 0;
	            Dispinfo.Disp_High_Time  = 5;
	            Dispinfo.Disp_Data  = DISP_ALL;
	            //OutInfo.Out_Duty_Main_Deal_Flag = 0;
			  break;
			 
			  case PowerOn:
			  	    Dispinfo.Disp_Error_En = 0;
			        Set_Disp_Num(20,0,5,0);
			  break;
				
				
				// case PreheatStop:
				// 			Dispinfo.Disp_Error_En = 0;
				//       Set_Led_Num(1,0,0,0x00);
				//       Set_Disp_Num(1,0,0,0x00);			
				// break;

        case Dis_Start:
              Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,500,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|DISP_UI_LOG);	
        break;
			}
	 }
}




void   DISP_Deal(void)
{
  if(Dispinfo.Disp_Num)
  {   
		 SysInfo.Sleep_Time = 30;
	   if(++Dispinfo.Disp_Time < Dispinfo.Disp_Low_Time) 
		 {  
			   if(Dispinfo.Disp_Task != PowerOff)
				 {
					Dispinfo.Disp_EN = 0;
				 }					 
		 }
		 else if(Dispinfo.Disp_Time > Dispinfo.Disp_High_Time)
		 {
		   Dispinfo.Disp_Time = 0;
			 if(Dispinfo.Disp_Num < 100)
			 {
					Dispinfo.Disp_Num--;
			 }
			 if(!Dispinfo.Disp_Num)
		   {
				  if(Dispinfo.Disp_Task == PowerOnFast)
					{ 
						Get_Power_Rest_BatLeve();
					  Disp_Power_Rest;
					}
          else if(Dispinfo.Disp_Task == PowerOn || Dispinfo.Disp_Task == OverTime || Dispinfo.Disp_Task == LowRes || Dispinfo.Disp_Task == LowVol)
          {
            //Dispinfo.Disp_Data = Smoke_Paoma_List[Dispinfo.Disp_Num % 11]|DISP_LIGHT_LOG;
            Disp_NowStar_Data;
          }
					else
					{  
						 if(Dispinfo.Disp_Task == PowerOnReset)
						 {
							 Get_Usb_Ad();
               if(BatInfo.Usb_Ad_Volt > 500){SysInfo.Sleep_Time = 30;}else{SysInfo.Sleep_Time = 0;}
						 }
						 Dispinfo.Disp_Task = Idle;
					   Dispinfo.Disp_Data = 0;
				  	 Dispinfo.Disp_EN = 0;
						 Dispinfo.Disp_Error_En  = 0;
					}
			 }
		 }
		 else
		 { 
			   if(Dispinfo.Disp_Task == PowerOn)
			   {
						Dispinfo.Disp_Data = Smoke_Paoma_1_List[(20 - Dispinfo.Disp_Num) % 20];
			   }
         else if(Dispinfo.Disp_Task == PowerOff)
         {
            Dispinfo.Disp_Data = Smoke_Paoma_1_List[(Dispinfo.Disp_Num-1) % 20];
         }
         Dispinfo.Disp_EN = 1;
		 }	
	}
  else if(USBIN)
	{
		SysInfo.Sleep_Time = 30;
	  if(!BatInfo.Ovp_En)
    {
      if(BatInfo.Usb_Ad_Volt >= 1150)
      {
				if(CHRG_IO)
				{
					if(++BatInfo.OvpOn_Cnt >= 50)
					{
						BatInfo.OvpOn_Cnt = 0;
						BatInfo.Ovp_En = 1;
						Disp_Ovp_EN;
					}
					return;
				 }
			 }
		 }
		 else
		 {   
				 if(!CHRG_IO||BatInfo.Usb_Ad_Volt < 1000)
				 {
					 if(++BatInfo.OvpOff_Cnt >= 50)
					 {
						 BatInfo.OvpOff_Cnt = 0;
						 BatInfo.Ovp_En = 0;
//             Set_Breath_Led_Num(100,0,100,0x17);
					 }
				 }
//				 Close_Led_ALL();
				 Dispinfo.Disp_Data = 0; 
				 Dispinfo.Disp_EN = 0;	
				 return;
		 }

		 Get_Bat_Leve_Map();
     //Choose_Led();
		 if(!BatInfo.Usb_Full_Flag)
		 {
				  if((BatInfo.Bat_Leve > 98 && BatInfo.Bat_Volt >= 4150)||(BatInfo.Bat_Leve >= 99 && CHRG_IO))
					{
						if(++BatInfo.Usb_Full_Flag_Cnt >3000)
						{	
							BatInfo.Usb_Full_Flag_Cnt= 0;
							BatInfo.Usb_Full_Flag = 1;
							BatInfo.Usb_Disp_Full_Cnt = 100;
							return;  
						}
					}
					Dispinfo.Disp_Usb_Data = BatInfo.Bat_Leve_Data;
					if(BatInfo.Usb_Paoma_Time < 50)
          {
					  BatInfo.Usb_Paoma_Time++;
						 if(BatInfo.Charge_Disp_Flg == 0)
             {
							 Dispinfo.Disp_Usb_Data |=  DISP_LIGHT_LOG;
             }
             else
             {
							 Dispinfo.Disp_Usb_Data &= (~DISP_LIGHT_LOG);
             }
					}
					else
					{
					   BatInfo.Usb_Paoma_Time = 0;
             if(BatInfo.Charge_Disp_Flg == 0)
             {
							 BatInfo.Charge_Disp_Flg = 1;
             }
             else
             {
               BatInfo.Charge_Disp_Flg = 0;
             }
					}

					Dispinfo.Disp_Data = Dispinfo.Disp_Usb_Data;  
					Dispinfo.Disp_EN = 1;
		 }
		 else
		 { 
//			  Dispinfo.Disp_Data  = 0;
//			  Dispinfo.Disp_EN = 0;
				if(BatInfo.Usb_Disp_Full_Cnt){	BatInfo.Usb_Disp_Full_Cnt --; Dispinfo.Disp_Data = (BatInfo.Bat_Leve_Data); Dispinfo.Disp_EN = 1; }
				else
				{
					Dispinfo.Disp_Data = 0;
					Dispinfo.Disp_EN = 0;
					SysInfo.Sleep_Time = 30;
				}
				
//				if(BatInfo.Bat_Volt < 4050)
//				{
//				  BatInfo.Usb_Full_Flag = 0;
//				}
		 }
		 
	}
	else if(OUTLOAD)
	{
    SysInfo.Sleep_Time = 30;
		
		if(BatInfo.Bat_Down_En == 2)
		{
		  BatInfo.Bat_Down_En = 0;
			BatInfo.Bat_Leve_Last--;
		  BatInfo.Bat_Leve = BatInfo.Bat_Leve_Last;
		}
//    //Dispinfo.Disp_Out_Data = 0;
//    if(Dispinfo.sys_led_display_isr_cnt < 20)//0.2S
//    {
//      Dispinfo.sys_led_display_isr_cnt++;
//    }
//    else
//    {
//      Dispinfo.sys_led_display_isr_cnt = 1;
//      if(Dispinfo.sys_Display_Cnt < 10)
//      {
//        Dispinfo.sys_Display_Cnt++;
//      }
//			else{Dispinfo.sys_Display_Cnt = 0;}
//      if(Dispinfo.sys_Display_Oil_Cnt < 10)
//      {
//        Dispinfo.sys_Display_Oil_Cnt++;
//      }
//			else{Dispinfo.sys_Display_Oil_Cnt = 0;}
//      Dispinfo.Disp_Out_Data = Smoke_Paoma_List[Dispinfo.sys_Display_Cnt]|Oil_Paoma_List[Dispinfo.sys_Display_Oil_Cnt];
//    }
//    Dispinfo.Disp_Data = Dispinfo.Disp_Out_Data|BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data;
//	  Dispinfo.Disp_EN = 1;
	}	
}




u8   Disp_Cycle_Cnt;


void   Disp_Driver(void)
{  
	
	if(Dispinfo.No_Disp_State){return;}
	

	if(Disp_Cycle_Cnt < 1){Disp_Cycle_Cnt++;}
	else
	{  
     Disp_Cycle_Cnt = 1;		
	   //Dispinfo.Disp_Breath_En = 1;
	   SEG_ALL_IN;
   if(Dispinfo.Disp_EN)
	 {
		 
#if 0
	    switch(Dispinfo.Disp_offset)
			{
				case 0: if(Dispinfo.Disp_Data & c_bit_0)  {PIN3_L;PIN5_H;}     break;//A4  3 5
			  case 1: if(Dispinfo.Disp_Data & c_bit_1)  {PIN1_L;PIN5_H;}     break;//E3  1 5
				case 2: if(Dispinfo.Disp_Data & c_bit_2)  {PIN4_L;PIN5_H;}     break;//B4  4 5
				case 3: if(Dispinfo.Disp_Data & c_bit_3)  {PIN5_L;PIN4_H;}     break;//D3  5 4 
				case 4: if(Dispinfo.Disp_Data & c_bit_4)  {PIN3_L;PIN4_H;}     break;//C3  3 4 
				case 5: if(Dispinfo.Disp_Data & c_bit_5)  {PIN2_L;PIN5_H;}     break;//F3  2 5
				case 6: if(Dispinfo.Disp_Data & c_bit_6)  {PIN2_L;PIN4_H;}     break;//B3  2 4 
				case 7: if(Dispinfo.Disp_Data & c_bit_7)  {PIN1_L;PIN4_H;}     break;//A3  1 4
				case 8: if(Dispinfo.Disp_Data & c_bit_8)  {PIN5_L;PIN3_H;}     break;//F2  5 3
				case 9: if(Dispinfo.Disp_Data & c_bit_9)  {PIN4_L;PIN3_H;}     break;//E2  4 3
				case 10:if(Dispinfo.Disp_Data & c_bit_10) {PIN2_L;PIN3_H;}     break;//D2  2 3
			  case 11:if(Dispinfo.Disp_Data & c_bit_11) {PIN1_L;PIN3_H;}     break;//C2  1 3
				case 12:if(Dispinfo.Disp_Data & c_bit_12) {PIN5_L;PIN2_H;}     break;//B2  5 2
				case 13:if(Dispinfo.Disp_Data & c_bit_13) {PIN2_L;PIN1_H;}     break;//A1  2 1
				case 14:if(Dispinfo.Disp_Data & c_bit_14) {PIN3_L;PIN1_H;}     break;//B1  3 1
				case 15:if(Dispinfo.Disp_Data & c_bit_15) {PIN4_L;PIN1_H;}     break;//C1  4 1
				case 16:if(Dispinfo.Disp_Data & c_bit_16) {PIN5_L;PIN1_H;}     break;//D1  5 1  
				case 17:if(Dispinfo.Disp_Data & c_bit_17) {PIN1_L;PIN2_H;}     break;//E1  1 2
				case 18:if(Dispinfo.Disp_Data & c_bit_18) {PIN3_L;PIN2_H;}     break;//F1  3 2
				case 19:if(Dispinfo.Disp_Data & c_bit_19) {PIN4_L;PIN2_H;}     break;//A2	 4 2		 
			
			}
			if(Dispinfo.Disp_offset < 19){Dispinfo.Disp_offset++;}else{Dispinfo.Disp_offset = 0;}
#else


        #if 1
         switch(Dispinfo.Disp_offset)
				 {	

					case 0:PIN8_L;
							 if(Dispinfo.Disp_Data & c_bit_0) {PIN1_H;}//A8
							 if(Dispinfo.Disp_Data & c_bit_1) {PIN2_H;}//B8
							 if(Dispinfo.Disp_Data & c_bit_2) {PIN3_H;}//C8
							 if(Dispinfo.Disp_Data & c_bit_3) {PIN4_H;}//D8
							 if(Dispinfo.Disp_Data & c_bit_4) {PIN5_H;}//E8
							 if(Dispinfo.Disp_Data & c_bit_5) {PIN6_H;}//F8
							 if(Dispinfo.Disp_Data & c_bit_6) {PIN7_H;}//G8
					break;
							 
					case 1:PIN7_L;
						     if(Dispinfo.Disp_Data & c_bit_7)  {PIN1_H;}//A7
 						     if(Dispinfo.Disp_Data & c_bit_8)  {PIN2_H;}//B7
								 if(Dispinfo.Disp_Data & c_bit_9)  {PIN3_H;}//C7
						     if(Dispinfo.Disp_Data & c_bit_10) {PIN4_H;}//D7
                 if(Dispinfo.Disp_Data & c_bit_11) {PIN5_H;}//E7
								 if(Dispinfo.Disp_Data & c_bit_12) {PIN6_H;}//F7
                 if(Dispinfo.Disp_Data & c_bit_13) {PIN8_H;}//G7
					break;
					
					case 2:PIN6_L;
						     if(Dispinfo.Disp_Data & c_bit_14) {PIN1_H;}//A6
								 if(Dispinfo.Disp_Data & c_bit_15) {PIN2_H;}//B6
								 if(Dispinfo.Disp_Data & c_bit_16) {PIN3_H;}//C6
					break;
					
					case 3:PIN1_L;
						     if(Dispinfo.Disp_Data & c_bit_17) {PIN2_H;}//A1
					       if(Dispinfo.Disp_Data & c_bit_18) {PIN3_H;}//B1
							   if(Dispinfo.Disp_Data & c_bit_19) {PIN4_H;}//C1
							   if(Dispinfo.Disp_Data & c_bit_20) {PIN5_H;}//D1
                 if(Dispinfo.Disp_Data & c_bit_21) {PIN6_H;}//E1
								 if(Dispinfo.Disp_Data & c_bit_20) {PIN7_H;}//F1
                 if(Dispinfo.Disp_Data & c_bit_19) {PIN8_H;}//G1
					break;
					
					
					case 4:PIN2_L;
						     if(Dispinfo.Disp_Data & c_bit_18) {PIN1_H;}//A2
					       if(Dispinfo.Disp_Data & c_bit_22) {PIN3_H;}//B2
							   if(Dispinfo.Disp_Data & c_bit_19) {PIN4_H;}//C2
							   if(Dispinfo.Disp_Data & c_bit_23) {PIN5_H;}//D2
                 if(Dispinfo.Disp_Data & c_bit_19) {PIN6_H;}//E2
								 if(Dispinfo.Disp_Data & c_bit_24) {PIN7_H;}//F2
                 if(Dispinfo.Disp_Data & c_bit_24) {PIN8_H;}//G2
					break;

          case 5:PIN3_L;
						     if(Dispinfo.Disp_Data & c_bit_24) {PIN1_H;}//A3
					       if(Dispinfo.Disp_Data & c_bit_24) {PIN2_H;}//B3
							   if(Dispinfo.Disp_Data & c_bit_25) {PIN4_H;}//C3
							   if(Dispinfo.Disp_Data & c_bit_25) {PIN5_H;}//D3
                 if(Dispinfo.Disp_Data & c_bit_25) {PIN6_H;}//E3
								 if(Dispinfo.Disp_Data & c_bit_25) {PIN7_H;}//F3
                 if(Dispinfo.Disp_Data & c_bit_26) {PIN8_H;}//G3
					break;
								 
					case 6:PIN4_L;
                 if(Dispinfo.Disp_Data & c_bit_26) {PIN1_H;}//A4
					       if(Dispinfo.Disp_Data & c_bit_26) {PIN2_H;}//B4
							   if(Dispinfo.Disp_Data & c_bit_27) {PIN3_H;}//C4
							   if(Dispinfo.Disp_Data & c_bit_27) {PIN5_H;}//D4
                 if(Dispinfo.Disp_Data & c_bit_27) {PIN6_H;}//E4
								 if(Dispinfo.Disp_Data & c_bit_28) {PIN7_H;}//F4
                 if(Dispinfo.Disp_Data & c_bit_28) {PIN8_H;}//G4
          break;	

					case 7:PIN5_L;
                 if(Dispinfo.Disp_Data & c_bit_29) {PIN1_H;}//A5
					       if(Dispinfo.Disp_Data & c_bit_29) {PIN2_H;}//B5
							   if(Dispinfo.Disp_Data & c_bit_29) {PIN3_H;}//C5
							   if(Dispinfo.Disp_Data & c_bit_29) {PIN4_H;}//D5
                 if(Dispinfo.Disp_Data & c_bit_14) {PIN6_H;}//E5
								 if(Dispinfo.Disp_Data & c_bit_14) {PIN7_H;}//F5
                 if(Dispinfo.Disp_Data & c_bit_14) {PIN8_H;}//G5
					break;
						 		 
					case 8:PIN6_L;
								 if(Dispinfo.Disp_Data & c_bit_15) {PIN2_H;}//B6
								 if(Dispinfo.Disp_Data & c_bit_16) {PIN3_H;}//C6
          break;
								 
//					case 9:PIN6_L;
//				          if(Dispinfo.Disp_Data & c_bit_15) {PIN2_H;}//B6
//				          if(Dispinfo.Disp_Data & c_bit_16) {PIN3_H;}//C6
//          break;
								 
				}
				 if((Dispinfo.Disp_Data & c_bit_14))//Out_Mode == 1 && 
				 {
						if(Dispinfo.Disp_offset < 8){Dispinfo.Disp_offset++;}else{Dispinfo.Disp_offset = 0;}
			   }
				 else
				 {
				    if(Dispinfo.Disp_offset < 7){Dispinfo.Disp_offset++;}else{Dispinfo.Disp_offset = 0;}
				 }
			 #else
         switch(Dispinfo.Disp_offset)
				 {	 
					case 0:PIN1_L;    
						     if(Dispinfo.Disp_Data & c_bit_17) {PIN2_H;}//E1
 						     if(Dispinfo.Disp_Data & c_bit_11) {PIN3_H;}//C2

					break;
								 
					case 1:PIN1_L; 
								 if(Dispinfo.Disp_Data & c_bit_7)  {PIN4_H;}//A3
						     if(Dispinfo.Disp_Data & c_bit_1)  {PIN5_H;}//E3
          break;  					
					
					case 2:PIN2_L;
						     if(Dispinfo.Disp_Data & c_bit_13) {PIN1_H;}//A1
						     if(Dispinfo.Disp_Data & c_bit_10) {PIN3_H;}//D2

					break;
								 
					case 3:PIN2_L;
								 if(Dispinfo.Disp_Data & c_bit_6)  {PIN4_H;}//B3
					       if(Dispinfo.Disp_Data & c_bit_5)  {PIN5_H;}//F3
          break;					
					
					case 4:PIN3_L;
						     if(Dispinfo.Disp_Data & c_bit_14) {PIN1_H;}//B1
							   if(Dispinfo.Disp_Data & c_bit_18) {PIN2_H;}//F1

					break;
								 
					case 5:PIN3_L;
						     if(Dispinfo.Disp_Data & c_bit_4)  {PIN4_H;}//C3
					       if(Dispinfo.Disp_Data & c_bit_0)  {PIN5_H;}//A4
          break; 					
					
					case 6:PIN4_L;
						     if(Dispinfo.Disp_Data & c_bit_15) {PIN1_H;}//C1
					       if(Dispinfo.Disp_Data & c_bit_19) {PIN2_H;}//A2

					break;
					case 7:PIN4_L;
							   if(Dispinfo.Disp_Data & c_bit_9)  {PIN3_H;}//E2
							   if(Dispinfo.Disp_Data & c_bit_2)  {PIN5_H;}//B4
          break;					
					
					
					case 8:PIN5_L;
						     if(Dispinfo.Disp_Data & c_bit_16) {PIN1_H;}//D1
						     if(Dispinfo.Disp_Data & c_bit_12) {PIN2_H;}//B2  

					break;
					
          case 9: PIN5_L;
						     if(Dispinfo.Disp_Data & c_bit_8)  {PIN3_H;}//F2
					       if(Dispinfo.Disp_Data & c_bit_3)  {PIN4_H;}//D3 
          break; 					
				}
				 if(Dispinfo.Disp_offset < 9){Dispinfo.Disp_offset++;}else{Dispinfo.Disp_offset = 0;}
       #endif 
				 
				 

#endif

	 }else{Dispinfo.Disp_offset = 0;}
 } 
}









