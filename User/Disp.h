#ifndef _DISP_H
#define _DISP_H




#include "ms32c001_ll_gpio.h"




#define c_bit_0		0x01ul
#define c_bit_1		0x02ul
#define c_bit_2		0x04ul
#define c_bit_3		0x08ul
#define c_bit_4		0x10ul
#define c_bit_5		0x20ul
#define c_bit_6		0x40ul
#define c_bit_7		0x80ul
#define c_bit_8		0x100ul
#define c_bit_9		0x200ul
#define c_bit_10	0x400ul
#define c_bit_11	0x800ul
#define c_bit_12	0x1000ul
#define c_bit_13	0x2000ul
#define c_bit_14	0x4000ul
#define c_bit_15	0x8000ul
#define c_bit_16	0x10000ul
#define c_bit_17	0x20000ul
#define c_bit_18	0x40000ul
#define c_bit_19	0x80000ul
#define c_bit_20	0x100000ul
#define c_bit_21	0x200000ul
#define c_bit_22	0x400000ul
#define c_bit_23	0x800000ul
#define c_bit_24	0x1000000ul
#define c_bit_25	0x2000000ul
#define c_bit_26	0x4000000ul
#define c_bit_27	0x8000000ul
#define c_bit_28	0x10000000ul
#define c_bit_29	0x20000000ul
#define c_bit_30	0x40000000ul
#define c_bit_31	0x80000000ul




/**********************************************************************************************************************************************************************************************/
//PA鍙ｇ數骞充綆
#define          PA0_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_0);       }
#define          PA1_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_1);       } 
#define          PA2_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_2);       }
#define          PA3_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_3);       }
#define          PA4_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_4);       }
#define          PA5_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_5);       }
#define          PA6_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_6);       }
#define          PA7_L                {  WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_7);       }  
//PB鍙ｇ數骞充綆                                        
#define          PB0_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_0);        }
#define          PB1_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_1);        } 
#define          PB2_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_2);        }
#define          PB3_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_3);        }
#define          PB4_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_4);        }
#define          PB5_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_5);        }
#define          PB6_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_6);        }
#define          PB7_L               {  WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_7);        }
//PC鍙ｇ數骞充綆                                         
#define          PC0_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_0);       }
#define          PC1_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_1);       } 
#define          PC2_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_2);       }
#define          PC3_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_3);       }
#define          PC4_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_4);       }
#define          PC5_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_5);       }
#define          PC6_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_6);       }
#define          PC7_L               {  WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_7);       }


//PA鍙ｇ數骞抽珮
#define          PA0_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_0);       }
#define          PA1_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_1);       } 
#define          PA2_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_2);       }
#define          PA3_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_3);       }
#define          PA4_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_4);       }
#define          PA5_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_5);       }
#define          PA6_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_6);       }
#define          PA7_H                {  WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_7);       }  
//PB鍙ｇ數骞抽珮                                        
#define          PB0_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_0);        }
#define          PB1_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_1);        } 
#define          PB2_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_2);        }
#define          PB3_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_3);        }
#define          PB4_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_4);        }
#define          PB5_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_5);        }
#define          PB6_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_6);        }
#define          PB7_H                {  WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_7);        }
//PC鍙ｇ數骞抽珮                                         
#define          PC0_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_0);       }
#define          PC1_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_1);       } 
#define          PC2_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_2);       }
#define          PC3_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_3);       }
#define          PC4_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_4);       }
#define          PC5_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_5);       }
#define          PC6_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_6);       }
#define          PC7_H               {  WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_7);       }


/*****************************************************************************************MODER IO妯″紡瀵勫瓨鍣?**************************************************************************************************************/ 

//00 杈撳叆  
//01 杈撳嚭
//10 澶嶇敤
//11 妯℃嫙

#define    PA0_OUT       GPIOA->MODER |= 0X00000001;
#define    PA1_OUT       GPIOA->MODER |= 0X00000004; 
#define    PA2_OUT       GPIOA->MODER |= 0X00000010;
#define    PA3_OUT       GPIOA->MODER |= 0X00000040;
#define    PA4_OUT       GPIOA->MODER |= 0X00000100;
#define    PA5_OUT       GPIOA->MODER |= 0X00000400;
#define    PA6_OUT       GPIOA->MODER |= 0X00001000; 
#define    PA7_OUT       GPIOA->MODER |= 0X00004000;

#define    PA0_IN        GPIOA->MODER &= 0XFFFFFFFC;
#define    PA1_IN        GPIOA->MODER &= 0XFFFFFFF3;
#define    PA2_IN        GPIOA->MODER &= 0XFFFFFFCF;
#define    PA3_IN        GPIOA->MODER &= 0XFFFFFF3F;
#define    PA4_IN        GPIOA->MODER &= 0XFFFFFCFF;
#define    PA5_IN        GPIOA->MODER &= 0XFFFFF3FF;
#define    PA6_IN        GPIOA->MODER &= 0XFFFFCFFF;
#define    PA7_IN        GPIOA->MODER &= 0XFFFF3FFF;
  
#define    PB0_OUT       GPIOB->MODER |= 0X00000001;
#define    PB1_OUT       GPIOB->MODER |= 0X00000004; 
#define    PB2_OUT       GPIOB->MODER |= 0X00000010; 
#define    PB3_OUT       GPIOB->MODER |= 0X00000040;
#define    PB4_OUT       GPIOB->MODER |= 0X00000100;
#define    PB5_OUT       GPIOB->MODER |= 0X00000400;
#define    PB6_OUT       GPIOB->MODER |= 0X00001000;
#define    PB7_OUT       GPIOB->MODER |= 0X00004000; 

#define    PB0_IN        GPIOB->MODER &= 0XFFFFFFFC;
#define    PB1_IN        GPIOB->MODER &= 0XFFFFFFF3;
#define    PB2_IN        GPIOB->MODER &= 0XFFFFFFCF;
#define    PB3_IN        GPIOB->MODER &= 0XFFFFFF3F;
#define    PB4_IN        GPIOB->MODER &= 0XFFFFFCFF;
#define    PB5_IN        GPIOB->MODER &= 0XFFFFF3FF;
#define    PB6_IN        GPIOB->MODER &= 0XFFFFCFFF;
#define    PB7_IN        GPIOB->MODER &= 0XFFFF3FFF;
 
#define    PC0_OUT       GPIOC->MODER |= 0X00000001;
#define    PC1_OUT       GPIOC->MODER |= 0X00000004;
#define    PC2_OUT       GPIOC->MODER |= 0X00000010;
#define    PC3_OUT       GPIOC->MODER |= 0X00000040;  
#define    PC4_OUT       GPIOC->MODER |= 0X00000100;
#define    PC5_OUT       GPIOC->MODER |= 0X00000400; 
#define    PC6_OUT       GPIOC->MODER |= 0X00001000; 
#define    PC7_OUT       GPIOC->MODER |= 0X00004000; 

#define    PC0_IN        GPIOC->MODER &= 0XFFFFFFFC;
#define    PC1_IN        GPIOC->MODER &= 0XFFFFFFF3;
#define    PC2_IN        GPIOC->MODER &= 0XFFFFFFCF;
#define    PC3_IN        GPIOC->MODER &= 0XFFFFFF3F;
#define    PC4_IN        GPIOC->MODER &= 0XFFFFFCFF;
#define    PC5_IN        GPIOC->MODER &= 0XFFFFF3FF;
#define    PC6_IN        GPIOC->MODER &= 0XFFFFCFFF;
#define    PC7_IN        GPIOC->MODER &= 0XFFFF3FFF;
 





//B5  B7  C1  A6  B1  B2  B3  B4
#if 1
#define   SEG_ALL_IN        {  GPIOB->MODER &= 0xFFFFFF33UL;\
															 GPIOA->MODER &= 0xFFFFF000UL;\
                               GPIOB->BRR   |= 0X35ul;\
                               GPIOA->BRR   |= 0X0Bul;       }
#else

#define   SEG_ALL_IN        {    PC1_IN;PB1_IN;PA4_IN; PB3_IN;PB2_IN;                  }                   

#endif                                          
				

//#define   PIN8_L    PB4_L; PB4_OUT;
#define   PIN7_L 		PB5_L; PB5_OUT;
#define   PIN6_L    PA3_L; PA3_OUT;
#define   PIN5_L 		PB4_L; PB4_OUT;
#define   PIN4_L 		PB0_L; PB0_OUT;
#define   PIN3_L 		PB2_L; PB2_OUT;
#define   PIN2_L 		PA0_L; PA0_OUT;
#define   PIN1_L 		PA1_L; PA1_OUT;

//#define   PIN8_H    PB4_H; PB4_OUT;
#define   PIN7_H 		PB5_H; PB5_OUT;
#define   PIN6_H    PA3_H; PA3_OUT;
#define   PIN5_H 		PB4_H; PB4_OUT;
#define   PIN4_H 		PB0_H; PB0_OUT;
#define   PIN3_H 		PB2_H; PB2_OUT;
#define   PIN2_H 		PA0_H; PA0_OUT;
#define   PIN1_H 		PA1_H; PA1_OUT;

//-------------------------- 杩愯浜嬩欢鏋氫妇 -----------------------------------------
#if 1
typedef enum{
    Idle=0,         //绌洪棽
	  PowerOnFast,    //涓婄數鎼炰竴涓?
    PowerOnReset, 	//涓婄數
    PowerOff,     	//鍏虫満
    PowerOn,      	//寮€鏈?
	  HeatShort,			//鐭矾
    LowVol,       	//浣庣數
    LowRes,       	//浣庨樆
    HighRes,      	//楂橀樆鎴栧紑璺?
    OverTime,     	//瓒呮椂    
    UsbIn,          //USB鎺ュ叆
    UsbOut,     	  //USB鎷旀帀
    RL_In,          //鎺ュ叆璐熻浇
    RL_Out,         //绉婚櫎璐熻浇
  	SmokStop,       //鍚哥儫缁撴潫
	  PreheatStop,
    VoutGearSet,    //妗ｄ綅
	  Dis_Bat,
	  Dis_Ovp,
	  Dis_Start,
	  Dis_Smok,      //鍚哥儫
		Dis_Noheat,   
}EmRunEvent;
#endif



typedef   struct 
{
	uint8_t   No_Disp_En;
	uint8_t   No_Disp_State;//杩欑帺鎰忕疆浣嶇殑鏃跺€欎笉鑳借繘涓柇鎵弿鏄剧ず
	uint8_t   Disp_EN;
  uint8_t   Disp_Breath_En;
	uint8_t   Disp_Dis;   //鍏抽棴鏄剧ず  涓轰簡閲囬泦鏃跺€欎繚璇丄D鍊兼槸瀵圭殑
	uint8_t   Disp_offset;
  uint8_t   sys_led_display_isr_cnt;
  uint8_t   sys_Display_Cnt;
  uint8_t   sys_Display_Oil_Cnt;
  
//	u32   Disp_Data1;
	
	uint8_t    Disp_Task;
	uint8_t    Disp_Num;
	uint16_t   Disp_Time;
	uint16_t   Disp_Low_Time;
	uint16_t   Disp_High_Time;
	uint32_t   Disp_Data;
  uint32_t   Disp_Data_1;
	uint32_t   Disp_Out_Data;
	uint32_t   Disp_OutGear_Data;
	uint8_t    Disp_Warning_En;  //浜伅璀﹀憡浣胯兘
	uint8_t    Disp_Error_En;    //鏄剧ず鎶ヨ浣胯兘
	
	uint32_t   Disp_Oil_Data;
	uint32_t   Disp_Usb_Data;
	
		uint8_t    Breath_En;
	uint8_t    Breath_Count;
	uint8_t    Breath_Cycle;
	uint8_t    Breath_Duty;
	uint8_t    Breath_LM;
	uint8_t    Breath_Const;//甯镐寒鏃堕棿
	uint8_t    Breath_Num;
	
	uint32_t   Breath_Data;
  uint32_t   Breath_Dis_Data;
	
	uint8_t    Breath1_En;
	uint8_t    Breath1_Count;
	uint8_t    Breath1_Cycle;
	uint8_t    Breath1_Duty;
	uint16_t    Breath1_LM;
	uint16_t    Breath1_Const;//甯镐寒鏃堕棿
	uint8_t    Breath1_Num;
	
	uint32_t   Breath1_Data;
  uint32_t   Breath1_Dis_Data;

	
}Dispinfotypedef;


typedef   struct 
{	
	uint8_t    Led_Num;
  uint16_t   Led_Low;
  uint16_t   Led_Hig;
  uint16_t   Led_Time;
  uint8_t    Led_Map;

  uint8_t    Led_Gear_Data;
	
  uint8_t    Led_Breath_Num;
  uint8_t    Led_Breath_En;
  uint8_t    Led_Breath_Cycle;
  uint8_t    Led_Breath_Count;
  uint8_t    Led_Breath_Duty;
  uint8_t    Led_Breath_Lm;
  uint8_t    Led_Breath_Map;
	
}Ledinfotypedef;


enum
{
  _0Yard = 0,
	_1Yard,
  _Other_Yard,

};



extern volatile Dispinfotypedef    Dispinfo;
extern volatile Ledinfotypedef     Ledinfo;



void  Set_Disp_Num(uint8_t num,uint16_t low,uint16_t hig,uint32_t map,uint32_t map_1);
//void  Set_Breath_Led_Num(uint8_t num,uint8_t lm,uint8_t count,uint8_t map);
void   Set_Breath_Num(uint8_t num,uint8_t lm,uint8_t cnt,uint16_t dat);
void   Breath_Deal(void);
void  Led_Breath_Deal(void);
void Breath_En(void);
void Breath_Disp(void);
//void   Close_Led_ALL(void);
//void   Choose_Led(void);

void   Disp_Drive(void);
void   DISP_Deal(void);
void   Set_Yard_Data(uint8_t low,uint8_t hig,uint8_t Yard_mode);

void   Disp_Driver(void);

void   Clr_Led(void);
void   Disp_Waring_Deal(void);

void   Get_OutGear_Data(void);

void   IIC_Send_Deal(void);

void   Lcd_Data_Conversion(void);
//鍏ㄤ寒
#define     DISP_ALL                    0XFFFFFFFFul

//闂數
#define     DISP_LIGHT_LOG              c_bit_9

//鐧惧垎鍙?
#define     DISP_PERCENT_LOGO           c_bit_16

//LOGO
#define     DISP_UI_LOG                 c_bit_12


#define     DISP_ECO_LOG                c_bit_29

#define     DISP_W_LOG                  c_bit_10


extern const u32   Smoke_Paoma_1_List[];
extern const u32   Smoke_Paoma_List[];
extern const u32   Oil_Paoma_List[];
extern const u32   Oil_Paoma_1_List[];
extern const u32   Battery_Level[];



//涓婄數绌洪棽鐘舵€?
#define    Disp_Power_Fast         { Dispinfo.Disp_Task = PowerOnFast;  Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}

//涓婄數 
#define    Disp_Power_Rest         { Dispinfo.Disp_Task = PowerOnReset;  Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}
//浣庣數
#define    Disp_Bat_Low            { Dispinfo.Disp_Task = LowVol;        Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}  
//绌鸿浇
#define    Disp_No_Heat            { Dispinfo.Disp_Task = HighRes;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal(); }
//浣庨樆
#define    Disp_Low_Heat           { Dispinfo.Disp_Task = LowRes;        Dispinfo.Disp_Warning_En = 1;   OutOffDeal(); }

//瓒呮椂
#define    Disp_SmokOver           { Dispinfo.Disp_Task = OverTime;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//OVP淇濇姢
#define    Disp_Ovp_EN             { Dispinfo.Disp_Task = Dis_Ovp;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//USB鎺ュ叆
#define    Disp_Usb_In             { Dispinfo.Disp_Task = UsbIn;         Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//USB鎷斿嚭
#define    Disp_Usb_Out            { Dispinfo.Disp_Task = UsbOut;        Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//鎹㈡尅
#define    Disp_Gear               { Dispinfo.Disp_Task = VoutGearSet;   Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   

//鍚哥儫缁撴潫
#define    Disp_Smok_Stop          { Dispinfo.Disp_Task = SmokStop;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   

#define    Disp_PreheatOver        { Dispinfo.Disp_Task = PreheatStop;   Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   
//褰撳墠鐘舵€佹煡鐪?
#define    Disp_NowStar_Data       { Dispinfo.Disp_Task = Dis_Start;     Dispinfo.Disp_Warning_En = 1;   OutOffDeal();} 

//寮€鏈?
#define    Disp_HEAT_IN_Even       { Dispinfo.Disp_Task = RL_In;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   
//鍏虫満
#define    Disp_HEAT_OUT_Even      { Dispinfo.Disp_Task = RL_Out;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal();} //OutOffDeal();


//鍚哥儫
#define    Disp_Smok_Even          { Dispinfo.Disp_Task = Dis_Smok;      Dispinfo.Disp_Warning_En = 1;   }   

#define    Disp_NoHeat_Even       { Dispinfo.Disp_Task = Dis_Noheat;   Dispinfo.Disp_Warning_En = 1;   } 



#endif




