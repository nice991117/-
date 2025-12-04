#ifndef _HTR3229_H
#define _HTR3229_H



typedef   struct 
{
  unsigned char En;  
	unsigned char Lm;  
	unsigned char Num; 
	unsigned char Data;
	unsigned char Lum;
}BreathTypedef;

extern BreathTypedef      Breath0,Breath1,Breath2,Breath3,Breath4,Breath5,Breath6,Breath7,Breath8,Breath9,Breath10,Breath11;

#define Lum_Min 0
#define Lum_Max 24

void   HTR3229_init(void);//≥ı ºªØ
void   HTR3229_WriteTwoByteOnAddr(unsigned char uiAddr,unsigned char ucData);
void   Min_Lum_Value(void);
void   Max_Lum_Value(void);
void   HTR3229_Set_Breath(BreathTypedef * Bre,u8 Lm,u8 Num);
void   HTR3229_Breath_Stop(BreathTypedef * Bre);
void   HTR3229_Drive(void);


#endif

