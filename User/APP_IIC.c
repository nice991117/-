#include "main.h"

 
u8 Disp_config[152] = {0}; 
u8 config[8] = {0}; 

void NOPPP(void)
{
	__ASM("NOP");
	__ASM("NOP");
}
/******************************************************************************
* Function   :  start()
* Description:  产生总线起始信号
* Input      :  
* Output     :  
*******************************************************************************/ 

 
void iic_start(void)
{
	IIC_SCL_H; 
	NOPPP();
	IIC_SDA_H; 
	NOPPP();
	IIC_SDA_L; 
	NOPPP();
	IIC_SCL_L; 
 
}

void iic_stop(void)
{
	IIC_SCL_L; 
	NOPPP();
	IIC_SDA_L; 
	NOPPP();
	IIC_SCL_H; 
	NOPPP();
	IIC_SDA_H; 
}

void AiP33A06_writecmd(uint8_t dat)
{
	iic_start();
	Drive_IC_WriteByte(slave_addr);
	Drive_IC_WriteByte(dat);
	iic_stop();
}
void AiP33A06_ACK(void)
{
  #if 1
	IIC_SDA_H;
	#else
	IIC_SCL_L;
  SDA_INPUT();
	NOPPP();
	IIC_SCL_H;
	NOPPP();
	IIC_SCL_L;
	IIC_SDA_Init(); //IIC_SDA脚  初始化
	#endif
	
 
}
void Drive_IC_WriteByte(uint8_t dat)
{
	  #if JM699064_EN
	
	  uint8_t i;
    IIC_SCL_L;
    IIC_SDA_L;
	  NOPPP();
    for(i = 0; i < 8; i++) 
	  {
        IIC_SCL_H;
			  NOPPP();
        IIC_SDA_H;
			  NOPPP();
        if(dat & 0x80) 
				{
            IIC_SDA_H;
        } 
				else 
				{
            IIC_SDA_L;
        }
				NOPPP();
        IIC_SCL_L;
				NOPPP();
        dat = dat << 1;
				IIC_SDA_L;
				NOPPP();
    }
	
	  #else
		
		 unsigned char i; 
		 IIC_SCL_L;
		 for(i=0;i<8;i++)
		 {
				if(dat&0x80)
				{
					IIC_SDA_H;
				}
				else
				{
					IIC_SDA_L;
				}
				NOPPP();
				IIC_SCL_H;
				NOPPP();
				IIC_SCL_L;
				NOPPP();
				dat=dat<<1;
		 }
		 IIC_SDA_H; /* ACK */
		 NOPPP();	 
		 IIC_SCL_H; 
		 NOPPP();	
		 IIC_SCL_L; 
		 NOPPP();	
	 #endif
}



void Drive_IC_Init(void)
{
	  #if JM699064_EN
	  //初始状态为低
    IIC_SCL_L;
    IIC_SDA_L;
	  Disp_config[0] = 0xAAU;
    Disp_config[1] = 0x00U;
    Disp_config[2] = 0x04U;
    Disp_config[3] = 0x08U;
    Disp_config[4] = 0x03U;
    Disp_config[5] = 0x1FU;
    Disp_config[6] = 0x3FU;
    Disp_config[7] = 0x3FU;
		#else
	  AiP33A06_writecmd(0x3f);//设置SEG输出电流30mA
	  AiP33A06_writecmd(0x48);//设置9行扫描
	  AiP33A06_writecmd(0x53);//设置GRID死区时间0.5us,无温度保护
	  AiP33A06_writecmd(0x6c);//设置RAM地址从ADS[7:0]自加,REX不使能
	  AiP33A06_writecmd(0x83);//开显示，开启SEG消隐功能
	  AiP33A06_writecmd(0x91);//关闭软件复位，使能掉电复位
	  AiP33A06_writecmd(0xc0);//设置ADS[7:4]位为0
	  AiP33A06_writecmd(0xe0);//设置ADS[3:0]位为0
		#endif
}
 
 
//固定地址写数据
void write_data(unsigned char addr,unsigned char pwm)
{
	
	#if JM699064_EN
	
	Disp_config[addr+8] = pwm;
	
	#else
	
	Disp_config[addr] = pwm;
	
	#endif
	
	
	
	
}


void Display_Clear(void)
{
    uint8_t i;
	  #if JM699064_EN
	
		for(i=0;i<144;i++)
		{
			Disp_config[i+8] = 0;
		}
		
		#else
		
		for(i=0;i<144;i++)
		{
			Disp_config[i] = 0;
		}
		
		#endif
}

void Max_A_Data(void)
{
	if(Breath0_1Data >= 200) Breath0_1Data = 200;
	if(Breath1_1Data >= 200) Breath1_1Data = 200;
	if(Breath1_2Data >= 200) Breath1_2Data = 200;
	if(Breath1_3Data >= 200) Breath1_3Data = 200;
	if(Breath1_4Data >= 200) Breath1_4Data = 200;
	if(Breath1_5Data >= 200) Breath1_5Data = 200;
	if(Breath1_6Data >= 200) Breath1_6Data = 200;
	if(Breath1_7Data >= 200) Breath1_7Data = 200;
	if(Breath1_8Data >= 200) Breath1_8Data = 200;
	if(Breath1_9Data >= 200) Breath1_9Data = 200;
	if(Breath1_10Data>= 200) Breath1_10Data= 200;
	if(Breath2_1Data >= 200) Breath2_1Data = 200;
	if(Breath2_2Data >= 200) Breath2_2Data = 200;
	if(Breath2_3Data >= 200) Breath2_3Data = 200;
	if(Breath2_4Data >= 200) Breath2_4Data = 200;
	if(Breath2_5Data >= 200) Breath2_5Data = 200;
	if(Breath2_6Data >= 200) Breath2_6Data = 200;
	if(Breath2_7Data >= 200) Breath2_7Data = 200;
	if(Breath2_8Data >= 200) Breath2_8Data = 200;
	if(Breath2_9Data >= 200) Breath2_9Data = 200;
	if(Breath3_1Data >= 200) Breath3_1Data = 200;
	if(Breath3_2Data >= 200) Breath3_2Data = 200;
	if(Breath3_3Data >= 200) Breath3_3Data = 200;
	if(Breath3_4Data >= 200) Breath3_4Data = 200;
	if(Breath3_5Data >= 200) Breath3_5Data = 200;
	if(Breath3_6Data >= 200) Breath3_6Data = 200;
	if(Breath3_7Data >= 200) Breath3_7Data = 200;
	if(Breath3_8Data >= 200) Breath3_8Data = 200;
	if(Breath3_9Data >= 200) Breath3_9Data = 200;
	if(Breath3_10Data>= 200) Breath3_10Data= 200;
	if(Breath4_1Data >= 200) Breath4_1Data = 200;
	if(Breath5_1Data >= 200) Breath5_1Data = 200;
	if(Breath6_1Data >= 200) Breath6_1Data = 200;
	if(Breath7_1Data >= 200) Breath7_1Data = 200;
}






void Max_All_Data(void)
{
	Breath0_1Data  = 200;
	Breath1_1Data  = 200;
	Breath1_2Data  = 200;
	Breath1_3Data  = 200;
	Breath1_4Data  = 200;
	Breath1_5Data  = 200;
	Breath1_6Data  = 200;
	Breath1_7Data  = 200;
	Breath1_8Data  = 200;
	Breath1_9Data  = 200;
	Breath1_10Data = 200;
	Breath2_1Data  = 200;
	Breath2_2Data  = 200;
	Breath2_3Data  = 200;
	Breath2_4Data  = 200;
	Breath2_5Data  = 200;
	Breath2_6Data  = 200;
	Breath2_7Data  = 200;
	Breath2_8Data  = 200;
	Breath2_9Data  = 200;
	Breath3_1Data  = 200;
	Breath3_2Data  = 200;
	Breath3_3Data  = 200;
	Breath3_4Data  = 200;
	Breath3_5Data  = 200;
	Breath3_6Data  = 200;
	Breath3_7Data  = 200;
	Breath3_8Data  = 200;
	Breath3_9Data  = 200;
	Breath3_10Data = 200;
	Breath4_1Data  = 200;
	Breath5_1Data  = 200;
	Breath6_1Data  = 200;
	Breath7_1Data  = 200;
}

void Min_All_Data(void)
{
	Breath0_1Data  = 0;
	Breath1_1Data  = 0;
	Breath1_2Data  = 0;
	Breath1_3Data  = 0;
	Breath1_4Data  = 0;
	Breath1_5Data  = 0;
	Breath1_6Data  = 0;
	Breath1_7Data  = 0;
	Breath1_8Data  = 0;
	Breath1_9Data  = 0;
	Breath1_10Data = 0;
	Breath2_1Data  = 0;
	Breath2_2Data  = 0;
	Breath2_3Data  = 0;
	Breath2_4Data  = 0;
	Breath2_5Data  = 0;
	Breath2_6Data  = 0;
	Breath2_7Data  = 0;
	Breath2_8Data  = 0;
	Breath2_9Data  = 0;
	Breath2_10Data = 0;
	Breath3_1Data  = 0;
	Breath3_2Data  = 0;
	Breath3_3Data  = 0;
	Breath3_4Data  = 0;
	Breath3_5Data  = 0;
	Breath3_6Data  = 0;
	Breath3_7Data  = 0;
	Breath3_8Data  = 0;
	Breath3_9Data  = 0;
	Breath3_10Data = 0;
	Breath4_1Data  = 0;
	Breath5_1Data  = 0;
	Breath6_1Data  = 0;
	Breath7_1Data  = 0;
}

u8 BreathStopEn;

u8 Breath0En;
u8 Breath0Lm;
u8 Breath0_1Data ;

u8 Breath1En;
u8 Breath1Lm;
u8 Breath1_1Data ;
u8 Breath1_2Data ;
u8 Breath1_3Data ;
u8 Breath1_4Data ;
u8 Breath1_5Data ;
u8 Breath1_6Data ;
u8 Breath1_7Data ;
u8 Breath1_8Data ;
u8 Breath1_9Data ;
u8 Breath1_10Data;


u8 Breath2En;
u8 Breath2Lm;
u8 Breath2_1Data ;
u8 Breath2_2Data ;
u8 Breath2_3Data ;
u8 Breath2_4Data ;
u8 Breath2_5Data ;
u8 Breath2_6Data ;
u8 Breath2_7Data ;
u8 Breath2_8Data ;
u8 Breath2_9Data ;
u8 Breath2_10Data;


u8 Breath3En;
u8 Breath3Lm;
u8 Breath3_1Data ;
u8 Breath3_2Data ;
u8 Breath3_3Data ;
u8 Breath3_4Data ;
u8 Breath3_5Data ;
u8 Breath3_6Data ;
u8 Breath3_7Data ;
u8 Breath3_8Data ;
u8 Breath3_9Data ;
u8 Breath3_10Data;

u8 Breath4En;
u8 Breath4Lm;
u8 Breath4_1Data ;

u8 Breath5En;
u8 Breath5Lm;
u8 Breath5_1Data ;

u8 Breath6En;
u8 Breath6Lm;
u8 Breath6_1Data ;

u8 Breath7En;
u8 Breath7Lm;
u8 Breath7_1Data ;

void Bre_Stop_Deal(void)
{
	 if(BreathStopEn)
	 {
			SysInfo.Sleep_Time = 30;
			Breath0En = 0;
			Breath1En = 0;
			Breath2En = 0;
			Breath3En = 0;
			Breath4En = 0;
			Breath5En = 0;
			Breath6En = 0;
			Breath7En = 0;
			if(Breath4_1Data || Breath7_1Data)
			{
				 if(Breath4_1Data > 2)
				 {  
					 Breath4_1Data -=2;
				 }
				 else
				 {
						Breath4_1Data =0;
				 }
				 if(Breath7_1Data > 2)
				 {  
					 Breath7_1Data -=2;
				 }
				 else
				 {
						Breath7_1Data =0;
				 }
			}
			else if(Breath1_1Data || Breath2_1Data || Breath3_1Data)
			{
				 if(Breath1_1Data > 2)
				 {  
					 Breath1_1Data -=2;
				 }
				 else
				 {
						Breath1_1Data =0;
				 }
				 Breath1_1Data  = Breath1_1Data; Breath2_1Data  = Breath1_1Data; Breath3_1Data  = Breath1_1Data;
				 Breath1_2Data  = Breath1_1Data; Breath2_2Data  = Breath1_1Data; Breath3_2Data  = Breath1_1Data;
				 Breath1_3Data  = Breath1_1Data; Breath2_3Data  = Breath1_1Data; Breath3_3Data  = Breath1_1Data;
				 Breath1_4Data  = Breath1_1Data; Breath2_4Data  = Breath1_1Data; Breath3_4Data  = Breath1_1Data;
				 Breath1_5Data  = Breath1_1Data; Breath2_5Data  = Breath1_1Data; Breath3_5Data  = Breath1_1Data;
				 Breath1_6Data  = Breath1_1Data; Breath2_6Data  = Breath1_1Data; Breath3_6Data  = Breath1_1Data;
				 Breath1_7Data  = Breath1_1Data; Breath2_7Data  = Breath1_1Data; Breath3_7Data  = Breath1_1Data;
				 Breath1_8Data  = Breath1_1Data; Breath2_8Data  = Breath1_1Data; Breath3_8Data  = Breath1_1Data;
				 Breath1_9Data  = Breath1_1Data; Breath2_9Data  = Breath1_1Data; Breath3_9Data  = Breath1_1Data;
				 Breath1_10Data = Breath1_1Data; Breath2_10Data = Breath1_1Data; Breath3_10Data = Breath1_1Data;
			}
			else if(Breath5_1Data)
			{
				 if(Breath5_1Data > 2)
				 {  
					 Breath5_1Data -=2;
				 }
				 else
				 {
						Breath5_1Data =0;
				 } 
			}
			else if(Breath0_1Data || Breath6_1Data)
			{
				 if(Breath0_1Data > 2)
				 {  
					 Breath0_1Data -=2;
				 }
				 else
				 {
						Breath0_1Data =0;
				 }
				 if(Breath6_1Data > 2)
				 {  
					 Breath6_1Data -=2;
				 }
				 else
				 {
					 Breath6_1Data =0;
				 }
			}
			else
			{
					BreathStopEn = 0;
			}
	 }
}


void Bat_Bre_Deal(void)
{
	if(Breath0En)
	{
		if(Breath0Lm == 0)
		{
			if(Breath0_1Data < 200)
			{
				Breath0_1Data+=2;
			}
			else
			{
				Breath0_1Data=200;
				Breath0Lm = 1;
			}
		}
		else
		{
			if(Breath0_1Data > 2)
			{
				Breath0_1Data-=2;
			}
			else
			{
				Breath0_1Data=0;
				Breath0Lm = 0;
			}
		}
	}
}

void Track_Bre_Deal(void)
{
	   if(Breath1En)
		 { 
			 if(Breath1Lm == 0)
			 {
				 if(Breath1_1Data < 200)
				 {  
					 Breath1_1Data +=30;
					 if(Breath1_1Data > 200)
					 {
						 Breath1_1Data = 200;
					 } 
				 }
				 else if(Breath1_2Data < 200)
				 {  
					 Breath1_2Data +=30;
					 if(Breath1_2Data > 200)
					 {
						 Breath1_2Data = 200;
					 } 
				 }
				 else if(Breath1_3Data < 200)
				 {  
					 Breath1_3Data +=30;
					 if(Breath1_3Data > 200)
					 {
						 Breath1_3Data = 200;
					 } 
				 }
				 else if(Breath1_4Data < 200)
				 {  
					 Breath1_4Data +=30;
					 if(Breath1_4Data > 200)
					 {
						 Breath1_4Data = 200;
					 } 
				 }
				 else if(Breath1_5Data < 200)
				 {  
					 Breath1_5Data +=30;
					 if(Breath1_5Data > 200)
					 {
						 Breath1_5Data = 200;
					 } 
				 }
				 else if(Breath1_6Data < 200)
				 {  
					 Breath1_6Data +=30;
					 if(Breath1_6Data > 200)
					 {
						 Breath1_6Data = 200;
					 } 
				 }
				 else if(Breath1_7Data < 200)
				 {  
					 Breath1_7Data +=30;
					 if(Breath1_7Data > 200)
					 {
						 Breath1_7Data = 200;
					 } 
				 }
				 else if(Breath1_8Data < 200)
				 {  
					 Breath1_8Data +=30;
					 if(Breath1_8Data > 200)
					 {
						 Breath1_8Data = 200;
					 } 
				 }
				 else if(Breath1_9Data < 200)
				 {  
					 Breath1_9Data +=30;
					 if(Breath1_9Data > 200)
					 {
						 Breath1_9Data = 200;
					 } 
				 }
				 else if(Breath1_10Data < 200)
				 {  
					 Breath1_10Data +=30;
					 if(Breath1_10Data > 200)
					 {
						 Breath1_10Data = 200;
						 
						 Breath2Lm = Breath2En;
						 Breath2En = 1;
					 } 
				 }
		   }
			 else
			 {
				 if(Breath1_1Data > 5)
				 {  
					 Breath1_1Data -=5;
				 }
				 else
				 {
						Breath1_1Data =0;
					  Breath1Lm = 0;
				 }
				 if(Breath1_2Data > 5)
				 {  
					 Breath1_2Data -=5;
				 }
				 else
				 {
						Breath1_2Data =0;
				 }
				 if(Breath1_3Data > 5)
				 {  
					 Breath1_3Data -=5;
				 }
				 else
				 {
						Breath1_3Data =0;
				 }
				 if(Breath1_4Data > 5)
				 {  
					 Breath1_4Data -=5;
				 }
				 else
				 {
						Breath1_4Data =0;
				 }
				 if(Breath1_5Data > 5)
				 {  
					 Breath1_5Data -=5;
				 }
				 else
				 {
						Breath1_5Data =0;
				 }
				 if(Breath1_6Data > 5)
				 {  
					 Breath1_6Data -=5;
				 }
				 else
				 {
						Breath1_6Data =0;
				 }
				 if(Breath1_7Data > 5)
				 {  
					 Breath1_7Data -=5;
				 }
				 else
				 {
						Breath1_7Data =0;
				 }
				 if(Breath1_8Data > 5)
				 {  
					 Breath1_8Data -=5;
				 }
				 else
				 {
						Breath1_8Data =0;
				 }
				 if(Breath1_9Data > 5)
				 {  
					 Breath1_9Data -=5;
				 }
				 else
				 {
						Breath1_9Data =0;
				 }
				 if(Breath1_10Data > 5)
				 {  
					 Breath1_10Data -=5;
				 }
				 else
				 {
						Breath1_10Data =0;
				 }
			 }
	   }

		 if(Breath2En)
		 {
			 if(Breath2Lm == 0)
		   {
				 if(Breath2_1Data < 200)
				 {  
					 Breath2_1Data +=30;
					 if(Breath2_1Data > 200)
					 {
						 Breath2_1Data = 200;
					 } 
				 }
				 else if(Breath2_2Data < 200)
				 {  
					 Breath2_2Data +=30;
					 if(Breath2_2Data > 200)
					 {
						 Breath2_2Data = 200;
					 } 
				 }
				 else if(Breath2_3Data < 200)
				 {  
					 Breath2_3Data +=30;
					 if(Breath2_3Data > 200)
					 {
						 Breath2_3Data = 200;
					 } 
				 }
				 else if(Breath2_4Data < 200)
				 {  
					 Breath2_4Data +=30;
					 if(Breath2_4Data > 200)
					 {
						 Breath2_4Data = 200;
					 } 
				 }
				 else if(Breath2_5Data < 200)
				 {  
					 Breath2_5Data +=30;
					 if(Breath2_5Data > 200)
					 {
						 Breath2_5Data = 200;
					 } 
				 }
				 else if(Breath2_6Data < 200)
				 {  
					 Breath2_6Data +=30;
					 if(Breath2_6Data > 200)
					 {
						 Breath2_6Data = 200;
					 } 
				 }
				 else if(Breath2_7Data < 200)
				 {  
					 Breath2_7Data +=30;
					 if(Breath2_7Data > 200)
					 {
						 Breath2_7Data = 200;
					 } 
				 }
				 else if(Breath2_8Data < 200)
				 {  
					 Breath2_8Data +=30;
					 if(Breath2_8Data > 200)
					 {
						 Breath2_8Data = 200;
					 } 
				 }
				 else if(Breath2_9Data < 200)
				 {  
					 Breath2_9Data +=30;
					 if(Breath2_9Data > 200)
					 {
						 Breath2_9Data = 200;
					 } 
				 }
				 else if(Breath2_10Data < 200)
				 {  
					 Breath2_10Data +=30;
					 if(Breath2_10Data > 200)
					 {
						 Breath2_10Data = 200;
						 
						 Breath3Lm = Breath3En;
						 Breath3En = 1;
					 } 
				 }
		   }
			 else
			 {
					 if(Breath2_1Data > 5)
					 {  
						 Breath2_1Data -=5;
					 }
					 else
					 {
							Breath2_1Data =0;
							Breath2Lm = 0;
					 }
					 if(Breath2_2Data > 5)
					 {  
						 Breath2_2Data -=5;
					 }
					 else
					 {
							Breath2_2Data =0;
					 }
					 if(Breath2_3Data > 5)
					 {  
						 Breath2_3Data -=5;
					 }
					 else
					 {
							Breath2_3Data =0;
					 }
					 if(Breath2_4Data > 5)
					 {  
						 Breath2_4Data -=5;
					 }
					 else
					 {
							Breath2_4Data =0;
					 }
					 if(Breath2_5Data > 5)
					 {  
						 Breath2_5Data -=5;
					 }
					 else
					 {
							Breath2_5Data =0;
					 }
					 if(Breath2_6Data > 5)
					 {  
						 Breath2_6Data -=5;
					 }
					 else
					 {
							Breath2_6Data =0;
					 }
					 if(Breath2_7Data > 5)
					 {  
						 Breath2_7Data -=5;
					 }
					 else
					 {
							Breath2_7Data =0;
					 }
					 if(Breath2_8Data > 5)
					 {  
						 Breath2_8Data -=5;
					 }
					 else
					 {
							Breath2_8Data =0;
					 }
					 if(Breath2_9Data > 5)
					 {  
						 Breath2_9Data -=5;
					 }
					 else
					 {
							Breath2_9Data =0;
					 }
					 if(Breath2_10Data > 5)
					 {  
						 Breath2_10Data -=5;
					 }
					 else
					 {
							Breath2_10Data =0;
					 }
			 }
	   }
		 
		 if(Breath3En)
		 {
			 if(Breath3Lm == 0)
		   {
				 if(Breath3_1Data < 200)
				 {  
					 Breath3_1Data +=30;
					 if(Breath3_1Data > 200)
					 {
						 Breath3_1Data = 200;
					 } 
				 }
				 else if(Breath3_2Data < 200)
				 {  
					 Breath3_2Data +=30;
					 if(Breath3_2Data > 200)
					 {
						 Breath3_2Data = 200;
					 } 
				 }
				 else if(Breath3_3Data < 200)
				 {  
					 Breath3_3Data +=30;
					 if(Breath3_3Data > 200)
					 {
						 Breath3_3Data = 200;
					 } 
				 }
				 else if(Breath3_4Data < 200)
				 {  
					 Breath3_4Data +=30;
					 if(Breath3_4Data > 200)
					 {
						 Breath3_4Data = 200;
					 } 
				 }
				 else if(Breath3_5Data < 200)
				 {  
					 Breath3_5Data +=30;
					 if(Breath3_5Data > 200)
					 {
						 Breath3_5Data = 200;
					 } 
				 }
				 else if(Breath3_6Data < 200)
				 {  
					 Breath3_6Data +=30;
					 if(Breath3_6Data > 200)
					 {
						 Breath3_6Data = 200;
					 } 
				 }
				 else if(Breath3_7Data < 200)
				 {  
					 Breath3_7Data +=30;
					 if(Breath3_7Data > 200)
					 {
						 Breath3_7Data = 200;
					 } 
				 }
				 else if(Breath3_8Data < 200)
				 {  
					 Breath3_8Data +=30;
					 if(Breath3_8Data > 200)
					 {
						 Breath3_8Data = 200;
					 } 
				 }
				 else if(Breath3_9Data < 200)
				 {  
					 Breath3_9Data +=30;
					 if(Breath3_9Data > 200)
					 {
						 Breath3_9Data = 200;
					 } 
				 }
				 else if(Breath3_10Data < 200)
				 {  
					 Breath3_10Data +=30;
					 if(Breath3_10Data > 200)
					 {
						 Breath3_10Data = 200;
						 
						 Breath1Lm = Breath1En;
						 Breath1En = 1;
					 } 
				 }
		   }
			 else
			 {
				 if(Breath3_1Data > 5)
				 {  
					 Breath3_1Data -=5;
				 }
				 else
				 {
						Breath3_1Data =0;
					  Breath3Lm = 0;
				 }
				 if(Breath3_2Data > 5)
				 {  
					 Breath3_2Data -=5;
				 }
				 else
				 {
						Breath3_2Data =0;
				 }
				 if(Breath3_3Data > 5)
				 {  
					 Breath3_3Data -=5;
				 }
				 else
				 {
						Breath3_3Data =0;
				 }
				 if(Breath3_4Data > 5)
				 {  
					 Breath3_4Data -=5;
				 }
				 else
				 {
						Breath3_4Data =0;
				 }
				 if(Breath3_5Data > 5)
				 {  
					 Breath3_5Data -=5;
				 }
				 else
				 {
						Breath3_5Data =0;
				 }
				 if(Breath3_6Data > 5)
				 {  
					 Breath3_6Data -=5;
				 }
				 else
				 {
						Breath3_6Data =0;
				 }
				 if(Breath3_7Data > 5)
				 {  
					 Breath3_7Data -=5;
				 }
				 else
				 {
						Breath3_7Data =0;
				 }
				 if(Breath3_8Data > 5)
				 {  
					 Breath3_8Data -=5;
				 }
				 else
				 {
						Breath3_8Data =0;
				 }
				 if(Breath3_9Data > 5)
				 {  
					 Breath3_9Data -=5;
				 }
				 else
				 {
						Breath3_9Data =0;
				 }
				 if(Breath3_10Data > 5)
				 {  
					 Breath3_10Data -=5;
				 }
				 else
				 {
						Breath3_10Data =0;
				 }
			 }
	   }
}



void Dot_Bre_Deal(void)
{
	if(Breath4En)
	{
		if(Breath4Lm == 0)
		{
			if(Breath4_1Data < 200)
			{
				Breath4_1Data+=2;
			}
			else
			{
				Breath4_1Data=200;
				Breath4Lm = 1;
			}
		}
		else
		{
			if(Breath4_1Data > 2)
			{
				Breath4_1Data-=2;
			}
			else
			{
				Breath4_1Data=0;
				Breath4Lm = 0;
			}
		}
	}
}

void S_BTC_Bre_Deal(void)
{
	if(Breath5En)
	{
		if(Breath5Lm == 0)
		{
			if(Breath5_1Data < 30)
			{
				Breath5_1Data+=1;
			}
			else if(Breath5_1Data < 200)
			{
				Breath5_1Data+=2;
			}
			else
			{
				Breath5_1Data=200;
				Breath5Lm = 1;
			}
		}
		else
		{
			if(Breath5_1Data > 2)
			{
				Breath5_1Data-=2;
			}
			else
			{
				Breath5_1Data=0;
				Breath5Lm = 0;
			}
		}
	}
}

void B_BTC_Bre_Deal(void)
{
	if(Breath6En)
	{
		if(Breath6Lm == 0)
		{
			if(Breath6_1Data < 30)
			{
				Breath6_1Data+=1;
			}
			else if(Breath6_1Data < 200)
			{
				Breath6_1Data+=2;
			}
			else
			{
				Breath6_1Data=200;
				Breath6Lm = 1;
			}
		}
		else
		{
			if(Breath6_1Data > 2)
			{
				Breath6_1Data-=2;
			}
			else
			{
				Breath6_1Data=0;
				Breath6Lm = 0;
			}
		}
	}
}

void Num_Bre_Deal(void)
{
	if(Breath7En)
	{
		if(Breath7Lm == 0)
		{
			if(Breath7_1Data < 30)
			{
				Breath7_1Data+=1;
			}
			else if(Breath7_1Data < 200)
			{
				Breath7_1Data+=2;
			}
			else
			{
				Breath7_1Data=200;
				Breath7Lm = 1;
			}
		}
		else
		{
			if(Breath7_1Data > 2)
			{
				Breath7_1Data-=2;
			}
			else
			{
				Breath7_1Data=0;
				Breath7Lm = 0;
			}
		}
	}
}





void   Display_Data_Deal(void)
{
//		JM_Breath(&Breath0 );
//		JM_Breath(&Breath1 );
//		JM_Breath(&Breath2 );
//		JM_Breath(&Breath3 );
//		JM_Breath(&Breath4 );
//		JM_Breath(&Breath5 );
//	
//		Breath0Data  = Breathe_100_Value[Breath0.Lum ];	
//		Breath1Data  = Breathe_100_Value[Breath1.Lum ];	
//		Breath2Data  = Breathe_100_Value[Breath2.Lum ];	
//		Breath3Data  = Breathe_100_Value[Breath3.Lum ];	
//		Breath4Data  = Breathe_100_Value[Breath4.Lum ];	
//		Breath5Data  = Breathe_100_Value[Breath5.Lum ];	

		 Bre_Stop_Deal();
	   Bat_Bre_Deal();
		 Track_Bre_Deal();//轨道
	   S_BTC_Bre_Deal();
	   B_BTC_Bre_Deal();
	   Dot_Bre_Deal();
		 Num_Bre_Deal();
		//SEG =((i-8)%16)+1
		//GRID=((i-8)/16)+1
		//i=(GRID编号 - 1) × 16 + (SEG编号 - 1) + 8
	  //数字+闪电符号
		
//		Max_A_Data();
		
		
		Disp_config[8  ] = (Dispinfo.Disp_Data0 & c_bit_0 ) ? Breath0_1Data : 0; // D1   (GRID1+SEG1 )			
		Disp_config[9  ] = (Dispinfo.Disp_Data0 & c_bit_1 ) ? Breath0_1Data : 0; // D2   (GRID1+SEG2 )
		Disp_config[10 ] = (Dispinfo.Disp_Data0 & c_bit_2 ) ? Breath0_1Data : 0; // D3   (GRID1+SEG3 )
		Disp_config[11 ] = (Dispinfo.Disp_Data0 & c_bit_3 ) ? Breath0_1Data : 0; // D4   (GRID1+SEG4 )
		Disp_config[12 ] = (Dispinfo.Disp_Data0 & c_bit_4 ) ? Breath0_1Data : 0; // D5   (GRID1+SEG5 )
		Disp_config[13 ] = (Dispinfo.Disp_Data0 & c_bit_5 ) ? Breath0_1Data : 0; // D6   (GRID1+SEG6 )
		Disp_config[14 ] = (Dispinfo.Disp_Data0 & c_bit_6 ) ? Breath0_1Data : 0; // D7   (GRID1+SEG7 )
		Disp_config[15 ] = (Dispinfo.Disp_Data0 & c_bit_7 ) ? Breath0_1Data : 0; // D8   (GRID1+SEG8 )	
		Disp_config[16 ] = (Dispinfo.Disp_Data0 & c_bit_8 ) ? Breath0_1Data : 0; // D9   (GRID1+SEG9 )	
		Disp_config[17 ] = (Dispinfo.Disp_Data0 & c_bit_9 ) ? Breath0_1Data : 0; // D10  (GRID1+SEG10)
		Disp_config[18 ] = (Dispinfo.Disp_Data0 & c_bit_10) ? Breath0_1Data : 0; // D11  (GRID1+SEG11)
		Disp_config[19 ] = (Dispinfo.Disp_Data0 & c_bit_11) ? Breath0_1Data : 0; // D12  (GRID1+SEG12)
		Disp_config[20 ] = (Dispinfo.Disp_Data0 & c_bit_12) ? Breath0_1Data : 0; // D13  (GRID1+SEG13)
		Disp_config[21 ] = (Dispinfo.Disp_Data0 & c_bit_13) ? Breath0_1Data : 0; // D14  (GRID1+SEG14)
		Disp_config[22 ] = (Dispinfo.Disp_Data0 & c_bit_14) ? Breath0_1Data : 0; // D15  (GRID1+SEG15)  //百位1
		Disp_config[23 ] = (Dispinfo.Disp_Data0 & c_bit_14) ? Breath0_1Data : 0; // D16  (GRID1+SEG16)  //百位1
		Disp_config[24 ] = (Dispinfo.Disp_Data0 & c_bit_15) ? Breath0_1Data : 0; // D17  (GRID2+SEG1 )  //闪电
		
		Disp_config[25 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_1Data : 0; // D18  (GRID2+SEG2 )//第1组
		Disp_config[26 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_2Data : 0; // D19  (GRID2+SEG3 )//第1组
		Disp_config[27 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_3Data : 0; // D20  (GRID2+SEG4 )//第1组
		Disp_config[126] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_3Data : 0; // D119 (GRID8+SEG7 )//其他比特币  D21
		Disp_config[28 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_4Data : 0; // D21  (GRID2+SEG5 )//第1组
		Disp_config[29 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_5Data : 0; // D22  (GRID2+SEG6 )//第1组
		Disp_config[119] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_5Data : 0; // D112 (GRID7+SEG16)//其他比特币  D22
		Disp_config[30 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_6Data : 0; // D23  (GRID2+SEG7 )//第1组
		Disp_config[31 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_7Data : 0; // D24  (GRID2+SEG8 )//第1组	
		Disp_config[32 ] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath1_8Data : 0; // D25  (GRID2+SEG9 )//第1组
		
		Disp_config[33 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_1Data : 0; // D26  (GRID2+SEG10)//第2组
		Disp_config[34 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_2Data : 0; // D27  (GRID2+SEG11)//第2组
		Disp_config[35 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_3Data : 0; // D28  (GRID2+SEG12)//第2组
		Disp_config[36 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_4Data : 0; // D29  (GRID2+SEG13)//第2组		
		Disp_config[37 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_5Data : 0; // D30  (GRID2+SEG14)//第2组
		Disp_config[38 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_6Data : 0; // D31  (GRID2+SEG15)//第2组
		Disp_config[39 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_7Data : 0; // D32  (GRID2+SEG16)//第2组
		Disp_config[40 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_8Data : 0; // D33  (GRID3+SEG1 )//第2组
		Disp_config[41 ] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath2_9Data : 0; // D34  (GRID3+SEG2 )//第2组
		
		Disp_config[42 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_1Data : 0; // D35  (GRID3+SEG3 )//第2组
		Disp_config[43 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_2Data : 0; // D36  (GRID3+SEG4 )//第2组
		Disp_config[44 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_3Data : 0; // D37  (GRID3+SEG5 )//第2组
		Disp_config[45 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_4Data : 0; // D38  (GRID3+SEG6 )//第2组
		Disp_config[46 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_5Data : 0; // D39  (GRID3+SEG7 )//第2组
		Disp_config[47 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_6Data : 0; // D40  (GRID3+SEG8 )//第2组	
		Disp_config[48 ] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath2_7Data : 0; // D41  (GRID3+SEG9 )//第2组  
		                                                           
		Disp_config[49 ] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath3_1Data : 0; // D42  (GRID3+SEG10)//第3组
		Disp_config[133] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath3_1Data : 0; // D126 (GRID8+SEG14)//其他比特币   D49
		Disp_config[50 ] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath3_2Data : 0; // D43  (GRID3+SEG11)//第3组
		Disp_config[51 ] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath3_3Data : 0; // D44  (GRID3+SEG12)//第3组
		Disp_config[52 ] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath3_4Data : 0; // D45  (GRID3+SEG13)//第3组
		Disp_config[53 ] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath3_5Data : 0; // D46  (GRID3+SEG14)//第3组 
		                                                            
		Disp_config[54 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_1Data : 0; // D47  (GRID3+SEG15)//第1组
		Disp_config[55 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_2Data : 0; // D48  (GRID3+SEG16)//第1组
		Disp_config[56 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_3Data : 0; // D49  (GRID4+SEG1 )//第1组
		Disp_config[57 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_4Data : 0; // D50  (GRID4+SEG2 )//第1组
		Disp_config[58 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_5Data : 0; // D51  (GRID4+SEG3 )//第1组
		Disp_config[59 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_6Data : 0; // D52  (GRID4+SEG4 )//第1组
		Disp_config[60 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_7Data : 0; // D53  (GRID4+SEG5 )//第1组
		Disp_config[61 ] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath1_8Data : 0; // D54  (GRID4+SEG6 )//第1组	
		
		Disp_config[62 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_1Data : 0; // D55  (GRID4+SEG7 )//第3组
		Disp_config[63 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_2Data : 0; // D56  (GRID4+SEG8 )//第3组
		Disp_config[64 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_3Data : 0; // D57  (GRID4+SEG9 )//第3组
		Disp_config[124] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_3Data : 0; // D117 (GRID8+SEG5 )//其他比特币  D57
		Disp_config[65 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_4Data : 0; // D58  (GRID4+SEG10)//第3组
		Disp_config[66 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_5Data : 0; // D59  (GRID4+SEG11)//第3组
		Disp_config[131] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_5Data : 0; // D124 (GRID8+SEG12)//其他比特币   D59
		Disp_config[67 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_6Data : 0; // D60  (GRID4+SEG12)//第3组
		Disp_config[68 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_7Data : 0; // D61  (GRID4+SEG13)//第3组
		Disp_config[69 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_8Data : 0; // D62  (GRID4+SEG14)//第3组
		Disp_config[70 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_9Data : 0; // D63  (GRID4+SEG15)//第3组
		Disp_config[71 ] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath3_10Data : 0; // D64  (GRID4+SEG16)//第3组
		
		Disp_config[72 ] = (Dispinfo.Disp_Data1 & c_bit_6) ? Breath2_1Data : 0; // D65  (GRID5+SEG1 )//第2组
		Disp_config[73 ] = (Dispinfo.Disp_Data1 & c_bit_6) ? Breath2_2Data : 0; // D66  (GRID5+SEG2 )//第2组
		Disp_config[74 ] = (Dispinfo.Disp_Data1 & c_bit_6) ? Breath2_3Data : 0; // D67  (GRID5+SEG3 )//第2组
		Disp_config[75 ] = (Dispinfo.Disp_Data1 & c_bit_6) ? Breath2_4Data : 0; // D68  (GRID5+SEG4 )//第2组	
		                                                           
		Disp_config[76 ] = (Dispinfo.Disp_Data1 & c_bit_7) ? Breath1_1Data : 0; // D69  (GRID5+SEG5 )//第1组
		Disp_config[77 ] = (Dispinfo.Disp_Data1 & c_bit_7) ? Breath1_2Data : 0; // D70  (GRID5+SEG6 )//第1组
		Disp_config[78 ] = (Dispinfo.Disp_Data1 & c_bit_7) ? Breath1_3Data : 0; // D71  (GRID5+SEG7 )//第1组
		Disp_config[79 ] = (Dispinfo.Disp_Data1 & c_bit_7) ? Breath1_4Data : 0; // D72  (GRID5+SEG8 )//第1组
		Disp_config[80 ] = (Dispinfo.Disp_Data1 & c_bit_7) ? Breath1_5Data : 0; // D73  (GRID5+SEG9 )//第1组	
		
		Disp_config[81 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_1Data : 0; // D74  (GRID5+SEG10)//第1组
		Disp_config[82 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_2Data : 0; // D75  (GRID5+SEG11)//第1组
		Disp_config[83 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_3Data : 0; // D76  (GRID5+SEG12)//第1组
		Disp_config[84 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_4Data : 0; // D77  (GRID5+SEG13)//第1组
		Disp_config[85 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_5Data : 0; // D78  (GRID5+SEG14)//第1组
		Disp_config[86 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_6Data : 0; // D79  (GRID5+SEG15)//第1组
		Disp_config[87 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_7Data : 0; // D80  (GRID5+SEG16)//第1组
		Disp_config[88 ] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath1_8Data : 0; // D81  (GRID6+SEG1 )//第1组
		
		Disp_config[89 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_1Data : 0; // D82  (GRID6+SEG2 )//第2组
		Disp_config[90 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_2Data : 0; // D83  (GRID6+SEG3 )//第2组
		Disp_config[91 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_3Data : 0; // D84  (GRID6+SEG4 )//第2组
		Disp_config[92 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_4Data : 0; // D85  (GRID6+SEG5 )//第2组
		Disp_config[93 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_5Data : 0; // D86  (GRID6+SEG6 )//第2组	                                                                                           
		Disp_config[94 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_6Data : 0; // D87  (GRID6+SEG7 )//第2组	
		Disp_config[95 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_7Data : 0; // D88  (GRID6+SEG8 )//第2组			
		Disp_config[96 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_8Data : 0; // D89  (GRID6+SEG9 )//第2组		
		Disp_config[97 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_9Data : 0; // D90  (GRID6+SEG10)//第2组	
		Disp_config[98 ] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath2_10Data : 0; // D91  (GRID6+SEG11)//第2组		
		
		Disp_config[99 ] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D92  (GRID6+SEG12)//小圆点
		Disp_config[100] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D93  (GRID6+SEG13)//小圆点
		Disp_config[101] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D94  (GRID6+SEG14)//小圆点
		Disp_config[102] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D95  (GRID6+SEG15)//小圆点
		Disp_config[103] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D96  (GRID6+SEG16)//小圆点
		Disp_config[104] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D97  (GRID7+SEG1 )//小圆点		
		Disp_config[105] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D98  (GRID7+SEG2 )//小圆点
		Disp_config[106] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D99  (GRID7+SEG3 )//小圆点
		Disp_config[107] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D100 (GRID7+SEG4 )//小圆点
		Disp_config[108] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D101 (GRID7+SEG5 )//小圆点
		Disp_config[109] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D102 (GRID7+SEG6 )//小圆点
		Disp_config[110] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D103 (GRID7+SEG7 )//小圆点
		Disp_config[111] = (Dispinfo.Disp_Data1 & c_bit_10) ? Breath4_1Data : 0; // D104 (GRID7+SEG8 )//小圆点		
		
		Disp_config[112] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D105 (GRID7+SEG9 )//其他比特币	
		Disp_config[113] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D106 (GRID7+SEG10)//其他比特币
		Disp_config[114] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D107 (GRID7+SEG11)//其他比特币
		Disp_config[115] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D108 (GRID7+SEG12)//其他比特币
		Disp_config[116] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D109 (GRID7+SEG13)//其他比特币
		Disp_config[117] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D110 (GRID7+SEG14)//其他比特币
		Disp_config[118] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D111 (GRID7+SEG15)//其他比特币	
		Disp_config[120] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D113 (GRID8+SEG1 )//其他比特币
		Disp_config[121] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D114 (GRID8+SEG2 )//其他比特币
		Disp_config[122] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D115 (GRID8+SEG3 )//其他比特币
		Disp_config[123] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D116 (GRID8+SEG4 )//其他比特币
		Disp_config[125] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D118 (GRID8+SEG6 )//其他比特币
		Disp_config[127] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D120 (GRID8+SEG8 )//其他比特币	
		Disp_config[128] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D121 (GRID8+SEG9 )//其他比特币   
		Disp_config[129] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D122 (GRID8+SEG10)//其他比特币
		Disp_config[130] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D123 (GRID8+SEG11)//其他比特币  
		Disp_config[132] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D125 (GRID8+SEG13)//其他比特币   
		Disp_config[134] = (Dispinfo.Disp_Data1 & c_bit_11) ? Breath5_1Data : 0; // D127 (GRID8+SEG15)//其他比特币	  
		
		Disp_config[135] = (Dispinfo.Disp_Data1 & c_bit_12) ? Breath6_1Data : 0; // D128 (GRID8+SEG16)//中间比特币
		Disp_config[136] = (Dispinfo.Disp_Data1 & c_bit_12) ? Breath6_1Data : 0; // D129 (GRID9+SEG1 )//中间比特币
		Disp_config[137] = (Dispinfo.Disp_Data1 & c_bit_12) ? Breath6_1Data : 0; // D130 (GRID9+SEG2 )//中间比特币	
		Disp_config[138] = (Dispinfo.Disp_Data1 & c_bit_12) ? Breath6_1Data : 0; // D131 (GRID9+SEG3 )//中间比特币	
		
		Disp_config[139] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D132 (GRID9+SEG4 )//数字01
		Disp_config[140] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D133 (GRID9+SEG5 )//数字01
		Disp_config[141] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D134 (GRID9+SEG6 )//数字01
		Disp_config[142] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D135 (GRID9+SEG7 )//数字01
		Disp_config[143] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D136 (GRID9+SEG8 )//数字01
		Disp_config[144] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D137 (GRID9+SEG9 )//数字01
		Disp_config[145] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D138 (GRID9+SEG10)//数字01
		Disp_config[146] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D139 (GRID9+SEG11)//数字01
		Disp_config[147] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D140 (GRID9+SEG12)//数字01
		Disp_config[148] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D141 (GRID9+SEG13)//数字01
		Disp_config[149] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D142 (GRID9+SEG14)//数字01
		Disp_config[150] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D143 (GRID9+SEG15)//数字01
		Disp_config[151] = (Dispinfo.Disp_Data1 & c_bit_13) ? Breath7_1Data : 0; // D144 (GRID9+SEG16)//数字01
		            
	  #if JM699064_EN                                                                          
	  uint8_t i,sum = 0;                                                                       
 		for(i= 0; i < 152; i++) 
	  {
			sum += Disp_config[i];// 计算校验和（覆盖全部152字节）
			Drive_IC_WriteByte(Disp_config[i]);
		}  	
    sum = ~sum; //取反得到校验和
    Drive_IC_WriteByte(sum);        //校验和
    Drive_IC_WriteByte(0x00);       //结束标志（单芯片）
	
		
		#else
//	  Drive_IC_Init();
	  uint8_t i = 0;
	  iic_start();
		Drive_IC_WriteByte(slave_addr);
		Drive_IC_WriteByte(0x6c);
 		for(i=0;i<144;i++)
	  {
			Drive_IC_WriteByte(Disp_config[i]);
		}
		iic_stop();
		#endif
}






