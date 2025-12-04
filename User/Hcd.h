#ifndef _HCD_H
#define _HCD_H


#define    HCD_DELAY_MAX_TIME    15


//»Ã²ÊµÆMOS
#define   HCD_LED_BAT_ON()        WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_1);  
#define   HCD_LED_BAT_OFF()       WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_1);

//#define   HCD_DATA_HIG           WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_4);   
//#define   HCD_DATA_LOW           WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_4);   

#define   HCD_DATA_HIG           GPIOB->BSRR = LL_GPIO_PIN_0;   
#define   HCD_DATA_LOW           GPIOB->BRR  = LL_GPIO_PIN_0;    


#define   LED0807_DIN_H()        HCD_DATA_HIG
#define   LED0807_DIN_L()        HCD_DATA_LOW



//#define   LED_SEND_BIT1   {}

//#define   LED_SEND_BIT0





////1Âë
//#define LED_SEND_BIT1()                             \
//{                                                   \
//    HCD_DATA_HIG;                           					\
//    __ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");\
//    HCD_DATA_LOW;                         					\
//}
//#if 0
////0Âë
//#define LED_SEND_BIT0()                             \
//{                                                   \
//    HCD_DATA_HIG;                           					\
//    __nop();__nop();__nop();                        \
//    HCD_DATA_LOW;                            					\
//    __nop();__nop();__nop();__nop();__nop();__nop();\
//    __nop();__nop();__nop();__nop();__nop();__nop();\
//    __nop();__nop();__nop();__nop();__nop();__nop();\
//}
//#else
//#define LED_SEND_BIT0()                             \
//{                                                   \
//    HCD_DATA_HIG;__nop();__nop();__nop();__nop();                     					\
//    HCD_DATA_LOW; __nop();__nop();__nop();__nop();                            					\
//}
//#endif



extern u8   Hcd_Paoma_Cnt;		
extern u16  Hcd_Paoma_Time;
extern u8   Hcd_Paoma_Num;

extern u8  Hcd_Breath_Duty;
extern u8  Hcd_Breath_Duty1;

extern u8  Hcd_Breath_LM;
extern u16  Hcd_Paoma_Time;
extern u16  Hcd_Paoma_High_Time;
extern u16  Hcd_Paoma_Low_Time;
extern u8  Hcd_Paoma_Map;

void send_byte(unsigned char byte_val);
void send_color(unsigned char r, unsigned char g, unsigned char b);
void  Set_Hcd_Paoma(u8 num,u16 low,u16 high,u8 Map);
void Hcd_Disp_Deal(void);

void Write_IIC_Data(unsigned char  U_Data);


#endif

