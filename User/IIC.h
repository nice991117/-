#ifndef _IIC_H_
#define _IIC_H_


#define    SDA_PORT             GPIOA
#define    SDA_PIN              LL_GPIO_PIN_3


#define    SCL_PORT             GPIOA
#define    SCL_PIN              LL_GPIO_PIN_1


#define   HTR3229_SDA_HIG        LL_GPIO_SetOutputPin(SDA_PORT,SDA_PIN); 
#define   HTR3229_SDA_LOW        LL_GPIO_ResetOutputPin(SDA_PORT,SDA_PIN);  

#define   HTR3229_SCL_HIG        LL_GPIO_SetOutputPin(SCL_PORT,SCL_PIN);    
#define   HTR3229_SCL_LOW        LL_GPIO_ResetOutputPin(SCL_PORT,SCL_PIN);  


#define  SCL_1  HTR3229_SCL_HIG
#define  SDA_1  HTR3229_SDA_HIG

#define  SCL_0  HTR3229_SCL_LOW
#define  SDA_0  HTR3229_SDA_LOW



void iic_delay_us(void);
void iic_start(void) ;
void iic_stop(void) ;
void iic_write_w(unsigned char dat) ;
void iic_write_i(unsigned char ins) ;
void iic_write_d(unsigned char dat) ;











#endif


