#include "user.h"


volatile Dispinfotypedef    Dispinfo;

volatile Ledinfotypedef     Ledinfo;

#define   PREATH_PAOMA_MAX      11

void Disp_SetWarningEvent(uint8_t task)
{
	Dispinfo.Disp_Task = task;
	Dispinfo.Disp_Warning_En = 1;
	OutOffDeal();
}

void Disp_SetEvent(uint8_t task)
{
	Dispinfo.Disp_Task = task;
	Dispinfo.Disp_Warning_En = 1;
}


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
	c_bit_4,
	c_bit_3|c_bit_5,
	c_bit_2|c_bit_6,
	c_bit_1|c_bit_7,
  c_bit_0|c_bit_8,
};


const u32  Disp_Dis_Bre_Paoma_List[]=
{
	0xFFFFFFFFul,
	0xFFFFFFEFul,
	0xFFFFFFD7ul,
	0xFFFFFFBBul,
	0xFFFFFF7Dul,
  0xFFFFFEFEul,
};

const u32  Disp_Bre1_Paoma_List[]=
{
	0,
	c_bit_13,
	c_bit_12|c_bit_14,
	c_bit_11|c_bit_15,
	c_bit_10|c_bit_16,
	c_bit_10|c_bit_16,
};


const u32  Disp_Dis_Bre1_Paoma_List[]=
{
	0xFFFFFFFFul,
	0xFFFFDFFFul,
	0xFFFFAFFFul,
	0xFFFF77FFul,
	0xFFFEFBFFul,
	0xFFFEFBFFul,
};


const  u32 Battery_Level[]=
{
		0,
		c_bit_11,
		c_bit_11|c_bit_12,
		c_bit_11|c_bit_12|c_bit_13,
		c_bit_11|c_bit_12|c_bit_13|c_bit_14,
		c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15,
		c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16,
		c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17,
		c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17|c_bit_18,
		c_bit_11|c_bit_12|c_bit_13|c_bit_14|c_bit_15|c_bit_16|c_bit_17|c_bit_18|c_bit_19,
};




void  Set_Disp_Num(uint8_t num,uint16_t low,uint16_t hig,uint32_t map,uint32_t map_1)
{  
	Dispinfo.Disp_Num  = num;
	Dispinfo.Disp_Time = 0;
  Dispinfo.Disp_Low_Time  = low;
	Dispinfo.Disp_High_Time  = hig;
	Dispinfo.No_Disp_State = 1;
	Dispinfo.Disp_Data  = map;
  Dispinfo.Disp_Data_1 = map_1;
	Dispinfo.No_Disp_State = 0;
	OutInfo.Out_Duty_Main_Deal_Flag = 0;
}


void Breath_En(void)
{
  Dispinfo.Breath_Num = 1;
  Dispinfo.Breath_LM = 0;
  Dispinfo.Breath_Duty = 0;
  Dispinfo.Breath_Cycle = 0;
  Dispinfo.Breath_Count = 50;
	Dispinfo.Breath_Const = 0;
  Dispinfo.Breath_En = 1;
	Dispinfo.Breath_Data = Disp_Bre_Paoma_List[Dispinfo.Breath_Num];   
	Dispinfo.Breath_Dis_Data = Disp_Dis_Bre_Paoma_List[Dispinfo.Breath_Num];
	
	
	Dispinfo.Disp_Data = BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG;
	Dispinfo.Disp_EN = 1;
}


void Breath_Disp(void)
{
  Dispinfo.Breath_Num = 0;Dispinfo.Breath_LM = 0;Dispinfo.Breath_Duty = 0;Dispinfo.Breath_Count = 0;Dispinfo.Breath_En = 0;
	Dispinfo.Breath1_Num = 0;Dispinfo.Breath1_LM = 0;Dispinfo.Breath1_Cycle = 0;Dispinfo.Breath1_Count = 0;Dispinfo.Breath1_En = 0;
}



void   Get_OutGear_Data(void)
{
  if(Out_Mode >=10 )
	{
	  Dispinfo.Disp_OutGear_Data = _t_list_digit_list_d1[(Out_Mode%10)] | c_bit_7|c_bit_8;
	}
	else
	{
	  Dispinfo.Disp_OutGear_Data = _t_list_digit_list_d1[(Out_Mode%10)];
	}
  Dispinfo.Disp_OutGear_Data |= DISP_W_LOG;
	
	if(POWER_STATE)
	{
		Dispinfo.Disp_OutGear_Data &= ~DISP_LIGHT_LOG;
	}
	else
	{
		Dispinfo.Disp_OutGear_Data |= DISP_LIGHT_LOG;
	}
}

void  Get_OilDisp_Data(void)
{
	if(BatInfo.Oil_Time > 120000)
	{
		Dispinfo.Disp_Oil_Data = 0;
	}
	else if(BatInfo.Oil_Time > 80000)
	{
		Dispinfo.Disp_Oil_Data = c_bit_23;
	}
	else if(BatInfo.Oil_Time > 40000)
	{
	  Dispinfo.Disp_Oil_Data = c_bit_22|c_bit_23;
	}
	else
	{
		Dispinfo.Disp_Oil_Data = c_bit_21|c_bit_22|c_bit_23;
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
				Dispinfo.Breath_Cycle+=1;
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
										Dispinfo.Breath_Data = Disp_Bre1_Paoma_List[Dispinfo.Breath_Num];   
										Dispinfo.Breath_Dis_Data = Disp_Dis_Bre1_Paoma_List[Dispinfo.Breath_Num];										
									}
									else
									{
										Dispinfo.Breath_Data = Disp_Bre_Paoma_List[Dispinfo.Breath_Num];   
										Dispinfo.Breath_Dis_Data = Disp_Dis_Bre_Paoma_List[Dispinfo.Breath_Num];	
									}
								}
								else
								{
									Dispinfo.Breath_En = 0;
								}
						}
				 }
				 else if(Dispinfo.Breath_LM < Dispinfo.Breath_Const)
				 {
						Dispinfo.Breath_LM++;
				 }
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
										Dispinfo.Breath_Data = Disp_Bre_Paoma_List[Dispinfo.Breath_Num];   
										Dispinfo.Breath_Dis_Data = Disp_Dis_Bre_Paoma_List[Dispinfo.Breath_Num];
                    if(Dispinfo.Disp_Task == SmokStop)
										{
										  Breath_Disp();
										}											
									}
									else
									{
										Dispinfo.Breath_Data = Disp_Bre1_Paoma_List[Dispinfo.Breath_Num];   
										Dispinfo.Breath_Dis_Data = Disp_Dis_Bre1_Paoma_List[Dispinfo.Breath_Num];
									}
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
				Dispinfo.Disp_Data_1  |= Dispinfo.Breath_Data;   
			}
			else
			{   
				Dispinfo.Disp_Data_1  &= Dispinfo.Breath_Dis_Data; 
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
      Get_OilDisp_Data();
		  switch(Dispinfo.Disp_Task)
			{
				case PowerOnFast:
					   Dispinfo.Disp_Error_En = 1;
             Set_Disp_Num(1,0,100,0,0);
				break;
				
				case PowerOnReset:
					   Dispinfo.Disp_Error_En = 1;
             Set_Disp_Num(1,0,400,DISP_ALL,DISP_ALL);//					BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data
				break;
				
				case  LowVol:
					    Dispinfo.Disp_Error_En = 1;
				      Set_Disp_Num(10,25,50,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG,DISP_ALL);
				break;
				
				case  SmokStop:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,500,Dispinfo.Disp_Data,Dispinfo.Disp_Data_1);
				break;
				
				
				case  LowRes:  //短路  口味闪烁三次
					    Dispinfo.Disp_Error_En = 1;
				      Set_Disp_Num(3,25,50,DISP_ALL,DISP_ALL);

				break;
							
				case  OverTime:
					    Dispinfo.Disp_Error_En = 1;
				      Set_Disp_Num(2,25,50,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG,DISP_ALL);
        break;				
				
				
				case  Dis_Ovp:
				      Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,100,0,0);
				break;
				
				case  UsbIn:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,0,0,0);
				break;
				
				case  UsbOut:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(3,25,50,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG,DISP_ALL);
				break;
				
				case  HighRes:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(3,25,50,DISP_ALL,DISP_ALL);
				break;
				
			  case RL_In:
			        Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,200,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG,0);
			  break;
			 
			  case RL_Out:
			  	    Dispinfo.Disp_Error_En = 0;
			        Set_Disp_Num(1,0,50,0,0);
			  break;
				
				
				// case PreheatStop:
				// 			Dispinfo.Disp_Error_En = 0;
				//       Set_Led_Num(1,0,0,0x00);
				//       Set_Disp_Num(1,0,0,0x00);			
				// break;

        case Dis_Start:
              Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(1,0,500,BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG,DISP_ALL);	
        break;
				
				case Dis_Noheat:
					    Dispinfo.Disp_Error_En = 0;
				      Set_Disp_Num(2,25,50,DISP_ALL,DISP_ALL);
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
					else
					{  
						 Dispinfo.Disp_Task = Idle;
					   Dispinfo.Disp_Data = 0;
             Dispinfo.Disp_Data_1 =0;
						 Need_Change_Flag = 0;
				  	 Dispinfo.Disp_EN = 0;
						 Dispinfo.Disp_Error_En  = 0;
					}
			 }
		 }
		 else
		 { 
			 if(Dispinfo.Disp_Task == PowerOnReset)
			 {
					if(Dispinfo.Disp_Time >= 200)
					{
						Dispinfo.Disp_Data = BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data|DISP_UI_LOG;
					}
			 }
       Dispinfo.Disp_EN = 1;
		 }	
	}
  else if(USBIN)
	{
		SysInfo.Sleep_Time = 30;
	  if(!BatInfo.Ovp_En)
    {
      if (BatInfo.Usb_Ad_Volt >= 1150)
      {
        if (CHRG_IO)
        {
          if (++BatInfo.OvpOn_Cnt >= 50)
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
      if (!CHRG_IO || BatInfo.Usb_Ad_Volt < 1000)
      {
        if (++BatInfo.OvpOff_Cnt >= 50)
        {
          BatInfo.OvpOff_Cnt = 0;
          BatInfo.Ovp_En = 0;
        }
      }
      Dispinfo.Disp_Data = 0;
      Dispinfo.Disp_Data_1 = 0;
      Dispinfo.Disp_EN = 0;
      return;
    }

     Get_Bat_Leve_Map();
		 if(!BatInfo.Usb_Full_Flag)
		 {
				  if((Bat_Leve >= 9 && BatInfo.Bat_Volt >= 4100)||(Bat_Leve >= 9 && CHRG_IO))
					{
						if(++BatInfo.Usb_Full_Flag_Cnt >3000)
						{
							BatInfo.Usb_Full_Flag_Cnt= 0;
							
							BatInfo.Usb_Full_Flag = 1;
							BatInfo.Usb_Disp_Full_Cnt = 500;
							return;
						}
					}
					Dispinfo.Disp_Usb_Data = BatInfo.Bat_Leve_Data|Dispinfo.Disp_OutGear_Data|Dispinfo.Disp_Oil_Data;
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
          Dispinfo.Disp_Data_1 = DISP_ALL;
					Dispinfo.Disp_EN = 1;
		 }
		 else
		 { 
				if(BatInfo.Usb_Disp_Full_Cnt){	BatInfo.Usb_Disp_Full_Cnt --;  Dispinfo.Disp_Data |= DISP_LIGHT_LOG;Dispinfo.Disp_EN = 1; }
				else
				{
					Dispinfo.Disp_Data = 0;
          Dispinfo.Disp_Data_1 = 0;
					Dispinfo.Disp_EN = 0;
					SysInfo.Sleep_Time = 30;
				}
		 }
	}
	else if(OUTLOAD)
	{
    SysInfo.Sleep_Time = 30;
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
        #if 1
         switch(Dispinfo.Disp_offset)
				 {	
					case 1:PIN1_L;
						if(Dispinfo.Disp_Data_1 & c_bit_0) {PIN2_H;}//
						if(Dispinfo.Disp_Data_1 & c_bit_1) {PIN3_H;}//
						if(Dispinfo.Disp_Data_1 & c_bit_2) {PIN4_H;}//
						if(Dispinfo.Disp_Data_1 & c_bit_3) {PIN5_H;}//
            if(Dispinfo.Disp_Data_1 & c_bit_4) {PIN6_H;}//
            if(Dispinfo.Disp_Data_1 & c_bit_5) {PIN7_H;}//
         break;

         case 2:PIN2_L
					  if(Dispinfo.Disp_Data_1   & c_bit_6 ) {PIN1_H;}//
					  if(Dispinfo.Disp_Data_1   & c_bit_7 ) {PIN3_H;}//
					  if(Dispinfo.Disp_Data_1   & c_bit_8 ) {PIN4_H;}//
            if(Dispinfo.Disp_Data     & c_bit_11 ) {PIN5_H;}//
            if(Dispinfo.Disp_Data     & c_bit_12 ){PIN6_H;}//
            if(Dispinfo.Disp_Data     & c_bit_13 ){PIN7_H;}//
					break;

          case 3:PIN3_L
            if(Dispinfo.Disp_Data   & c_bit_14 ) {PIN1_H;}//
					  if(Dispinfo.Disp_Data   & c_bit_15 ) {PIN2_H;}//
					  if(Dispinfo.Disp_Data   & c_bit_16 ) {PIN4_H;}//
            if(Dispinfo.Disp_Data   & c_bit_17 ) {PIN5_H;}//
            if(Dispinfo.Disp_Data   & c_bit_18 ) {PIN6_H;}//
            if(Dispinfo.Disp_Data   & c_bit_19 ) {PIN7_H;}//
          break;
							 
					case 4:PIN4_L;
            if(Dispinfo.Disp_Data     & c_bit_20 ) {PIN1_H;}//
					  if(Dispinfo.Disp_Data     & c_bit_21 ) {PIN2_H;}//
					  if(Dispinfo.Disp_Data     & c_bit_22 ) {PIN3_H;}//
            if(Dispinfo.Disp_Data_1   & c_bit_9  ) {PIN5_H;}//
            if(Dispinfo.Disp_Data     & c_bit_23 ) {PIN6_H;}//
            if(Dispinfo.Disp_Data_1   & c_bit_10 ) {PIN7_H;}//
					break;
					
					case 5:PIN5_L;
            if(Dispinfo.Disp_Data_1   & c_bit_11 ) {PIN1_H;}//
					  if(Dispinfo.Disp_Data_1   & c_bit_12 ) {PIN2_H;}//
					  if(Dispinfo.Disp_Data_1   & c_bit_13 ) {PIN3_H;}//
            if(Dispinfo.Disp_Data_1   & c_bit_14 ) {PIN4_H;}//
            if(Dispinfo.Disp_Data_1   & c_bit_15 ) {PIN6_H;}//
            if(Dispinfo.Disp_Data_1   & c_bit_16 ) {PIN7_H;}//
					break;
					
					case 6:PIN6_L;
            if(Dispinfo.Disp_Data   & c_bit_7 ) {PIN1_H;}//
					  if(Dispinfo.Disp_Data   & c_bit_8 )  {PIN2_H;}//
					  if(Dispinfo.Disp_Data   & c_bit_0 )  {PIN3_H;}//
            if(Dispinfo.Disp_Data   & c_bit_1 )  {PIN4_H;}//
            if(Dispinfo.Disp_Data   & c_bit_2 ) {PIN5_H;}//
            if(Dispinfo.Disp_Data   & c_bit_3 ) {PIN7_H;}//
					break;

          case 7:PIN7_L;
						if(Dispinfo.Disp_Data   & c_bit_4 ) {PIN1_H;}//
					  if(Dispinfo.Disp_Data   & c_bit_5 ) {PIN2_H;}//
					  if(Dispinfo.Disp_Data   & c_bit_6 ) {PIN3_H;}//
            if(Dispinfo.Disp_Data   & c_bit_9 ) {PIN4_H;}//
            if(Dispinfo.Disp_Data   & c_bit_10 ){PIN5_H;}//
          break;	 		 
				}
				if(Dispinfo.Disp_offset < 7){Dispinfo.Disp_offset++;}else{Dispinfo.Disp_offset = 1;}
      #endif

	 }
   else
   {
     Dispinfo.Disp_offset = 0;
   }
 } 
}









