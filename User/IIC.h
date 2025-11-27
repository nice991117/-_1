#ifndef _IIC__H_
#define _IIC__H_





void iic_start(void);
void iic_stop(void);
void iic_write_i(unsigned char ins);
void iic_write_w(unsigned char dat); 
void iic_write_d(unsigned char dat); 
void delay(unsigned int t);

void lcd_init(void);					//≥ı ºªØ
void display(uint8_t dat);
void iic_slave_write(unsigned short int dat);

#endif

