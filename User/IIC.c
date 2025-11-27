#include "user.h"

void iic_delay_us(void)
{
  uint8_t i;
	for(i=0;i<10;i++)
	{
		__NOP();
	}
}

void iic_noack_delay_us(void)
{
  uint8_t i;
	for(i=0;i<40;i++)//
	{
		__NOP();
	}
}






 
void iic_write_i(unsigned char ins) 
{ 
 iic_start(); 
 iic_write_w(0x78); 
 iic_write_w(0x00); 
 iic_write_w(ins);
 iic_stop(); 
} 

void iic_write_d(unsigned char dat) 
{ 
 iic_start(); 
 iic_write_w(0x78); 
 iic_write_w(0x40); 
 iic_write_w(dat); 
 iic_stop(); 
} 

void iic_start(void) 
{ 
	SDA_1; 
	iic_delay_us();
	SCL_1; 
	iic_delay_us();
	SDA_0; 
	iic_delay_us();
	SCL_0; 
	iic_delay_us();
} 

void iic_stop(void) 
{ 
	SCL_0; 
	iic_delay_us();
	SDA_0; 
	iic_delay_us();
	SCL_1; 
	iic_delay_us();
	SDA_1; 
	iic_delay_us();
} 

void iic_write_w(unsigned char dat) 
{ 
	 //unsigned char m,da; 
	 unsigned char i; 
	 SCL_0; 
	 for(i=0;i<8;i++)
	 {
			
		  if(dat&0x80)
			{
				SDA_1;
			}
			else
			{
				SDA_0;
			}
			iic_delay_us();
			SCL_1;
			iic_delay_us();
			SCL_0;
			iic_delay_us();
			dat=dat<<1;
	 }
	 #if 1
	 SDA_1; /* ACK */
	 iic_delay_us();
	 SCL_1; 
	 iic_delay_us();
	 SCL_0; 
	 iic_delay_us();
	 #else
	 
	 SDA_IN;
	 SCL_1;
//	 iic_delay_us();
//	 SCL_0;
//	 iic_delay_us();
//	 SCL_1;
   while(SDA_IO)
	 {
		  LL_IWDG_ReloadCounter(IWDG);
	 } 
	 SCL_0;
	 SDA_OUT;
	 #endif
} 


void iic_slave_write(unsigned short int dat) 
{ 
	unsigned char i;
	SDA_1; 
	iic_noack_delay_us();
	SCL_1; 
	iic_noack_delay_us();
	SDA_0; 
	iic_noack_delay_us();
	SCL_0; 
	iic_noack_delay_us();
	
	
  for(i=0;i<16;i++)
  {
	 	iic_noack_delay_us();
		SCL_0;
		iic_noack_delay_us();
		if(dat&0x8000)
	 	{
	 		SDA_1;
	 	}
	 	else
	 	{
	 		SDA_0;
	 	}
		SCL_0;
		iic_noack_delay_us();
		SCL_1;
	 	iic_noack_delay_us();
	 	dat=dat<<1;
  }
	
	SCL_0; 
	iic_noack_delay_us();
	SDA_0; 
	iic_noack_delay_us();
	SCL_1; 
	iic_noack_delay_us();
	SDA_1; 
	iic_noack_delay_us();
} 



void lcd_init(void)					//初始化
{
	uint8_t i;
	
	iic_stop();
	iic_start();					    //开始信号
	iic_write_w(0x7c);				//从机地址
	iic_write_w(0xEA);				//
	iic_write_w(0xBF);				//
	iic_write_w(0x00);				//

	for(i=0;i<16;i++)
	iic_write_w(0x00);				//写0x00~0x1F地址内的显示数据
	iic_stop();
	
	iic_start();
	iic_write_w(0x7c);				//从机地址
	iic_write_w(0xbf);				//
	iic_write_w(0xf0);				//
	iic_write_w(0xfc);				//
	iic_write_w(0xc8);
	iic_stop();
}







