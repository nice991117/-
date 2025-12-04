#include "main.h"



void iic_delay_us(void)
{
  uint8_t i;
	for(i=0;i<2;i++)
	{
		__NOP();
	}
}
void iic_start(void) 
{ 
	SCL_1; 
	iic_delay_us();
	SDA_1; 
	iic_delay_us();
	SDA_0; 
	iic_delay_us();
	SCL_0; 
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
} 




void iic_write_w(unsigned char dat) 
{ 
//	 unsigned char m,da; 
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
	 SDA_1; /* ACK */
   iic_delay_us();	 
	 SCL_1; 
	 iic_delay_us();	
	 SCL_0; 
	 iic_delay_us();	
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





























