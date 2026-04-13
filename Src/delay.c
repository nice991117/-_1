#include "delay.h"

#include "user.h"




void delay_us(uint16_t us)
{
	uint16_t i,j;
	for(j=0;j<us;j++)
	{
		for(i=0;i<32;i++)
		{
		__NOP();
		}
	}
}




