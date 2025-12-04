#include "main.h"



u8  R1=0,G1=0,B1=0;
u8  R2=0,G2=0,B2=0;
u8  R3=0,G3=0,B3=0;
u8  R4=0,G4=0,B4=0;
u8  R5=0,G5=0,B5=0;

u8  R6=0,G6=0,B6=0;
u8  R7=0,G7=0,B7=0;
u8  R8=0,G8=0,B8=0;
u8  R9=0,G9=0,B9=0;
u8  R10=0,G10=0,B10=0;
u8  R11=0,G11=0,B11=0;
//u8  R11=0,G11=0,B11=0;
//u8  R12=0,G12=0,B12=0;
//u8  R13=0,G13=0,B13=0;
//u8  R14=0,G14=0,B14=0;
//u8  R15=0,G15=0,B15=0;


u8  Hcd_Paoma_Cnt;		
u8  Hcd_Paoma_Num;
u8  Hcd_Paoma_Map;
u16  Hcd_Paoma_Time;
u16  Hcd_Paoma_High_Time;
u16  Hcd_Paoma_Low_Time;

u8  Hcd_Breath_Duty;
u8  Hcd_Breath_Duty1;

u8  Hcd_Breath_LM;

//static uint8_t    Hcd_List[5][3]=
//{
//   0,  50,  0,
//	 50, 50,  0,
//   50, 0 ,  0,
//	 50, 0 ,  50,
//	 0 , 27,  50,
//};

#if 1 //»¤ÑÛÄ£Ê½
static uint8_t  Hcd_List[3][3]=
{
   //ÂÌ ºì À¶
	 //200,  200, 200,    //°×  
	 100,    0,   0,    //ÂÌ      
   //40,   50,  60,    // 20,  100,  30,    //·Ûºì   //ÂÌ192£¬ºì255£¬À¶203
	   0,    0, 100,    //À¶        
	   0,  100,   0,    //ºì   
};
#else

static uint8_t  Hcd_List[5][3]=
{
   //ÂÌ ºì À¶
	 0,  0,  50,                  //À¶
	 0,  50, 0,                   //ºì
   50, 0,  0,                   //ÂÌ
	 20, 50, 30,                  //·Ûºì   //ºì255£¬ÂÌ192£¬À¶203
	 50, 50, 0,                   //»Æ
};

static uint8_t    Hcd_List[5][3]=
{
   //ÂÌ ºì À¶
	 0,  0,  5,
	 5, 0,  0,
   5, 5, 5,
	 0,  0,  0,
	 0,  0,  0,
};
#endif

void   	LED_SEND_BIT1(void)
{
        HCD_DATA_HIG;                                                                            
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");    
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");    
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");                 
		HCD_DATA_LOW;                                                        
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");                 
}	
		
void  LED_SEND_BIT0(void)
{   
	 HCD_DATA_HIG;
   __ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");     
		__ASM("NOP");                                                         
		HCD_DATA_LOW                                                          
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");      
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");       
		__ASM("NOP");__ASM("NOP");__ASM("NOP");                                

 
}	
		
		
// ·¢ËÍÒ»¸ö×Ö½Ú
//void send_byte(unsigned char byte_val)
//{
//	if(byte_val & 0x80){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//	if(byte_val & 0x40){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//  if(byte_val & 0x20){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//  if(byte_val & 0x10){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//  if(byte_val & 0x08){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//  if(byte_val & 0x04){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//  if(byte_val & 0x02){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); } 								 
//	if(byte_val & 0x01){ LED_SEND_BIT1(); }
//	               else{ LED_SEND_BIT0(); }
//	
//}



// Ð´Ò»¸ö×Ö½Ú 
void Write_IIC_Data(unsigned char  U_Data)
{
	uint8_t F_7Bit,F_6Bit,F_5Bit,F_4Bit,F_3Bit,F_2Bit,F_1Bit,F_0Bit;

	F_7Bit=0; F_6Bit=0; F_5Bit=0; F_4Bit=0;
	F_3Bit=0; F_2Bit=0; F_1Bit=0; F_0Bit=0;
//  U_Data = 0xFF;
	if(U_Data & 0x80){F_7Bit=1;}
	if(U_Data & 0x40){F_6Bit=1;}
	if(U_Data & 0x20){F_5Bit=1;}
	if(U_Data & 0x10){F_4Bit=1;}
	if(U_Data & 0x08){F_3Bit=1;}
	if(U_Data & 0x04){F_2Bit=1;}
	if(U_Data & 0x02){F_1Bit=1;}
	if(U_Data & 0x01){F_0Bit=1;}

	__disable_irq();
	NVIC_DisableIRQ(TIM14_IRQn);
	
	if(F_7Bit)
	{
		LED0807_DIN_H();    //870NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();    //330NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		LED0807_DIN_H();   //330NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	} 
	
	if(F_6Bit)
	{ 
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		__ASM("NOP");
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}

	if(F_5Bit)
	{
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		__ASM("NOP");
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	} 

	if(F_4Bit)
	{
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		__ASM("NOP");
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}

	if(F_3Bit)
	{
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}

	if(F_2Bit)
	{
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}

	if(F_1Bit)
	{
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}
	else
	{
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_H();
	}

	if(F_0Bit)
	{
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		LED0807_DIN_L();   
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
	}
	else
	{
		LED0807_DIN_L();   //600NS
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");__ASM("NOP");
		__ASM("NOP");__ASM("NOP");__ASM("NOP");
	}
	
	NVIC_EnableIRQ(TIM14_IRQn);
	__enable_irq();
	
}



void  Set_Hcd_Paoma(u8 num,u16 low,u16 high,u8 Map)
{ 
  Hcd_Paoma_Num  = num;
  Hcd_Paoma_Cnt  = 0;
	Hcd_Paoma_Time = 0;
	Hcd_Paoma_Low_Time = low;
	Hcd_Paoma_High_Time = high;
	Hcd_Paoma_Map  = Map;
	if(!Hcd_Paoma_Num)
	{
		HCD_LED_BAT_OFF();
	}
	else
	{
		HCD_LED_BAT_ON();
	}
//	if(Hcd_Paoma_Num)
//	{
//			HCD_LED_BAT_ON();
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//			Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//			Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//			Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//			Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//		  Write_IIC_Data(Hcd_List[Hcd_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Map][2]);
//	}
//	else
//	{
//	    HCD_LED_BAT_ON();
//		  //11¸öµÆ
//	}
}




//Ñ­»·ÅÜÂí
void Hcd_Disp_Deal(void)
{
	  //100msÅÜÒ»´Î
	  if(Hcd_Paoma_Num)
		{	 
			 SysInfo.Sleep_Time = 30;
			 Hcd_Paoma_Time++;
			 if(Hcd_Paoma_Time < Hcd_Paoma_Low_Time)
			 {
				  HCD_LED_BAT_OFF();
			 }
			 else if(Hcd_Paoma_Time > Hcd_Paoma_High_Time)
			 {
					Hcd_Paoma_Time = 0;
				  if(Hcd_Paoma_Num < 100)
					{
						Hcd_Paoma_Num--;
					}
					if(!Hcd_Paoma_Num)
					{
						HCD_LED_BAT_OFF();
					}
			 }
			 else
			 {
				 if(Dispinfo.Disp_Task == PowerOnReset)
				 {
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
						Write_IIC_Data(100);Write_IIC_Data(100);Write_IIC_Data(100);
				 }
				 else
				 {
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
					 Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][0]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][1]);Write_IIC_Data(Hcd_List[Hcd_Paoma_Map][2]);
				 }
				 HCD_LED_BAT_ON();
			 }
		}
}
