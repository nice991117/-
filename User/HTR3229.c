#include "main.h"

BreathTypedef      Breath0,Breath1,Breath2,Breath3,Breath4,Breath5,Breath6,Breath7,Breath8,Breath9,Breath10,Breath11;

u8 Breathe_Value[25]=
{
	0,
	1,
	2,
	3,
	4,
	
	5,
	7,
	9,
	11,
	13,
	
	15,
	20,
	25,
	30,
	35,
	
	40,
	50,
	60,
	70,
	80,
	
	100,
	125,
	150,
	200,
	255,
};

u8 Usb_Breathe_Value[25]=
{
	0,
	1,
	2,
	3,
	4,
	
	5,
	6,
	7,
	8,
	9,
	
	10,
	11,
	12,
	13,
	14,
	
	15,
	16,
	17,
	18,
	19,
	
	20,
	21,
	22,
	23,
	24,
};

u8 Htr_Disp_Data[129]={0};

////呼吸数据
//u8    PWM_breath32[32]={ 	
//												0,1,2,3,5,8,12,18,
//												25,31,39,46,53,61,69,
//												78,86,96,106,116,126,138,149,
//												161,173,186,199,212,226,240,255};

//u8    PWM_breath64[64]={ 
////														0,1,2,3,4,5,6,7,
//	                          0,0,0,0,0,0,0,0,
//														8,10,12,14,16,18,20,22,
//														24,26,29,32,35,38,41,44,
//														47,50,53,57,61,65,69,73,
//														77,81,85,89,94,99,104,109,
//														114,119,124,129,134,140,146,152,
//														158,164,170,176,182,188,195,202,
//														209,216,233,230,237,244,251,255};		 

																									
/******************************************************************************
函数名称：HTR3229_WriteOneByteOnAddr
函数功能：在指定的位置上写入一个数据
入口参数：uiAddr-写入的地址；ucData-要写入的数据
返回值：无
备注：无
************************************************************************************/
	
	//地址高位最高到8 最大地址为0x8f  点亮数据地址
void HTR3229_WriteTwoByteOnAddr(unsigned char uiAddr,unsigned char ucData)
{
	unsigned char ucSlaveAddr;		   		   //命令字，重试计数
	ucSlaveAddr=0x68;  	                   //将地址页分离出来，合并在指令中
	iic_start();							             //发送起动信号
	iic_write_w(ucSlaveAddr);				       //写器件地址
	iic_write_w(uiAddr);		  			       //发送地址
	iic_write_w(ucData);			  		       //发送数值
	iic_stop();						  	             //发送停止信号
	delay_us(1);			   			             //稍等待写入完成，约0.5ms以上可保证
}

void   HTR3229_init(void)//初始化
{
    u8 i,WriteAdd,WriteDat;
		
		HTR3229_WriteTwoByteOnAddr(0xCF,0x10);//复位寄存器
		delay_us(10);
	  
		WriteAdd = 0x90;	 //
		WriteDat = 0xFF;   //CS I MAX    电流大小
		for(i=0;i<16;i++)
		{
		  HTR3229_WriteTwoByteOnAddr(WriteAdd,WriteDat);//亮度值设置
			WriteAdd++;
		  delay_us(10); 		
		}

		HTR3229_WriteTwoByteOnAddr( 0xA0,0x01);
		delay_us(10); 	

		HTR3229_WriteTwoByteOnAddr( 0xA1,0x40);    //GCC电流大小设置
		delay_us(10);
}

void   HTR3229_Disp_All(void)
{
	u8 i;
  for(i = 0;i<0x90;i++)
  {
	  HTR3229_WriteTwoByteOnAddr(i,0xff);
	}
}	




void Max_Lum_Value(void)
{
	Breath0.Lum  = Lum_Max;
	Breath1.Lum  = Lum_Max;
	Breath2.Lum  = Lum_Max;
	Breath3.Lum  = Lum_Max;
	Breath4.Lum  = Lum_Max;
	Breath5.Lum  = Lum_Max;
	Breath6.Lum  = Lum_Max;
	Breath7.Lum  = Lum_Max;
	Breath8.Lum  = Lum_Max;
	Breath9.Lum  = Lum_Max;
	Breath10.Lum = Lum_Max;
	Breath11.Lum = Lum_Max;
}

void Min_Lum_Value(void)
{
	Breath0.Lum  = Lum_Min;
	Breath1.Lum  = Lum_Min;
	Breath2.Lum  = Lum_Min;
	Breath3.Lum  = Lum_Min;
	Breath4.Lum  = Lum_Min;
	Breath5.Lum  = Lum_Min;
	Breath6.Lum  = Lum_Min;
	Breath7.Lum  = Lum_Min;
	Breath8.Lum  = Lum_Min;
	Breath9.Lum  = Lum_Min;
	Breath10.Lum = Lum_Min;
	Breath11.Lum = Lum_Min;
}



void HTR3229_Set_Breath(BreathTypedef * Bre,u8 Lm,u8 Num)
{
		Bre->En = 1;
		Bre->Num = Num;
		Bre->Lm = Lm;
	  if(!Lm)
		{
			Bre->Lum = Lum_Min;
		}
		else
		{
			Bre->Lum = Lum_Max;
		}
}

void HTR3229_Breath_Stop(BreathTypedef * Bre)
{
		Bre->En = 1;
		Bre->Num = 0;
		Bre->Lm = 1;
}


void HTR3229_Breath(BreathTypedef * Bre)
{
	if(Bre->En)
	{
		if(!Bre->Lm)
		{
			if(Bre->Lum < Lum_Max)
			{
				Bre->Lum++;
			}
			else
			{
				  if(Bre->Num)
					{
						Bre->Lm = 1;
					}
					else
					{
						Bre->En = 0;
					}
			}
		}
		else
		{
			if(Bre->Lum)
			{
				Bre->Lum--;
			}
			else
			{
				if(Bre->Num && Bre->Num<100){Bre->Num--;};
				if(Bre->Num)
				{
					Bre->Lm = 0;
				}
				else
				{
					Bre->En = 0;
				}
			}
		}
	}
}



void HTR3229_Drive(void)
{
	static u8 tss;
	if(Dispinfo.Disp_EN || Breath0.En || Breath1.En || Breath2.En || Breath3.En || Breath4.En || Breath5.En || Breath6.En || Breath7.En || Breath8.En || Breath9.En || Breath10.En || Breath11.En)
	{
		  SysInfo.Sleep_Time = 30;
//		  if(++tss > 3)//40ms
			{
				tss = 0;
				if(Dispinfo.Disp_Task == POWER_ON_DISP)//总共5S
				{
						if(Dispinfo.Breath_Step == 0)
						{
								HTR3229_Set_Breath(&Breath1,0,0);//太空人
						}
						else if(Dispinfo.Breath_Step == 5)
						{
								HTR3229_Set_Breath(&Breath0,0,0);//数字
						}
						else if(Dispinfo.Breath_Step == 10)
						{
								HTR3229_Set_Breath(&Breath2,0,0);//外框
						}				
						else if(Dispinfo.Breath_Step == 15)
						{
								HTR3229_Set_Breath(&Breath9,0,0); 
						}
						else if(Dispinfo.Breath_Step == 20)
						{
								HTR3229_Set_Breath(&Breath10,0,0); 
						}
						else if(Dispinfo.Breath_Step == 25)//第一段
						{
								HTR3229_Set_Breath(&Breath11,0,0); 
						}
						else if(Dispinfo.Breath_Step == 40)//
						{
								HTR3229_Set_Breath(&Breath6,0,0); 
						}
						else if(Dispinfo.Breath_Step == 45)//
						{
								HTR3229_Set_Breath(&Breath7,0,0); 
						}
						else if(Dispinfo.Breath_Step == 50)//第二段
						{
								HTR3229_Set_Breath(&Breath8,0,0); 
							  
							  HTR3229_Set_Breath(&Breath9,1,100); 
							  HTR3229_Set_Breath(&Breath10,1,100); 
								HTR3229_Set_Breath(&Breath11,1,100);  
						}
						else if(Dispinfo.Breath_Step == 65)//
						{
								HTR3229_Set_Breath(&Breath3,0,0); 
						}
						else if(Dispinfo.Breath_Step == 70)
						{
								HTR3229_Set_Breath(&Breath4,0,0); 
						}
						else if(Dispinfo.Breath_Step == 75)//第三段
						{
								HTR3229_Set_Breath(&Breath5,0,0); 
							
							  HTR3229_Set_Breath(&Breath6,1,100); 
							  HTR3229_Set_Breath(&Breath7,1,100); 
								HTR3229_Set_Breath(&Breath8,1,100); 
						}
						else if(Dispinfo.Breath_Step == 100)// 这必须要是上一个加25
						{
								HTR3229_Set_Breath(&Breath3,1,100); 
							  HTR3229_Set_Breath(&Breath4,1,100); 
								HTR3229_Set_Breath(&Breath5,1,100);
						}		
//						else if(Dispinfo.Breath_Step == 85)//  这必须要是上一个加25
//						{
//								HTR3229_Set_Breath(&Breath6,1,100); 
//							  HTR3229_Set_Breath(&Breath7,1,100); 
//								HTR3229_Set_Breath(&Breath8,1,100); 
//							
//							  HTR3229_Set_Breath(&Breath3,0,0); 
//						}
//						else if(Dispinfo.Breath_Step == 90)//
//						{
//							  HTR3229_Set_Breath(&Breath4,0,0); 
//						}
//						else if(Dispinfo.Breath_Step == 95)//
//						{
//							  HTR3229_Set_Breath(&Breath5,0,0); 
//						}
//						else if(Dispinfo.Breath_Step == 120)// 这必须要是上一个加25
//						{
//							  HTR3229_Set_Breath(&Breath3,1,100); 
//							  HTR3229_Set_Breath(&Breath4,1,100); 
//								HTR3229_Set_Breath(&Breath5,1,100); 
//						}
						if(Dispinfo.Breath_Step < 125)// 这必须要是上一个加25
						{
							Dispinfo.Breath_Step++;
							if(Dispinfo.Breath_Step == 125)
							{
								Set_Disp_Num(1,0,0,0);
							}
						}
				}
				else if(Dispinfo.Disp_Task == POWER_OFF_DISP)//2.4S
				{
						if(Dispinfo.Breath_Step == 0)
						{
								HTR3229_Set_Breath(&Breath5,1,0);
						}
						else if(Dispinfo.Breath_Step == 3)
						{
								HTR3229_Set_Breath(&Breath4,1,0);
						}
						else if(Dispinfo.Breath_Step == 6)
						{
								HTR3229_Set_Breath(&Breath3,1,0);
						}
						else if(Dispinfo.Breath_Step == 9)
						{
								HTR3229_Set_Breath(&Breath8,1,0); 
						}
						else if(Dispinfo.Breath_Step == 12)
						{
								HTR3229_Set_Breath(&Breath7,1,0); 
						}
						else if(Dispinfo.Breath_Step == 15)
						{
								HTR3229_Set_Breath(&Breath6,1,0); 
						}
						else if(Dispinfo.Breath_Step == 18)
						{
								HTR3229_Set_Breath(&Breath11,1,0); 
						}
						else if(Dispinfo.Breath_Step == 21)
						{
								HTR3229_Set_Breath(&Breath10,1,0); 
						}
						else if(Dispinfo.Breath_Step == 24)
						{
								HTR3229_Set_Breath(&Breath9,1,0); 
						}
						else if(Dispinfo.Breath_Step == 27)
						{
								HTR3229_Set_Breath(&Breath2,1,0); 
						}
						else if(Dispinfo.Breath_Step == 30)
						{
								HTR3229_Set_Breath(&Breath0,1,0); 
						}
						else if(Dispinfo.Breath_Step == 35)
						{
								HTR3229_Set_Breath(&Breath1,1,0);
						}
						if(Dispinfo.Breath_Step < 60)
						{
							Dispinfo.Breath_Step++;
							if(Dispinfo.Breath_Step == 60)
							{
								Set_Disp_Num(1,0,0,0);
							}
						}
				}
				else if(Dispinfo.Disp_Task == SMOKE_DISP)//1S
				{
					  if(Dispinfo.Breath_Step == 0)
						{
								HTR3229_Set_Breath(&Breath1,1,100);//星球一直呼吸
							
								HTR3229_Set_Breath(&Breath9,0,100);
							  HTR3229_Set_Breath(&Breath10,0,100);
							  HTR3229_Set_Breath(&Breath11,0,100);
						}
//						else if(Dispinfo.Breath_Step == 1)
//						{
//								
//						}
						else if(Dispinfo.Breath_Step == 15)
						{
								HTR3229_Set_Breath(&Breath6,0,100);
							  HTR3229_Set_Breath(&Breath7,0,100);
							  HTR3229_Set_Breath(&Breath8,0,100);
						}
						else if(Dispinfo.Breath_Step == 30)
						{
								HTR3229_Set_Breath(&Breath3,0,100);
							  HTR3229_Set_Breath(&Breath4,0,100);
							  HTR3229_Set_Breath(&Breath5,0,100);
						}
						if(Dispinfo.Breath_Step < 60)
						{
							Dispinfo.Breath_Step++;
						}
				}
//				else if(Dispinfo.Disp_Task == SMOKE_DISP)//1.6S
//				{
//					  if(Dispinfo.Breath_Step == 0)
//						{
//								HTR3229_Set_Breath(&Breath1,1,100);//星球一直呼吸
//						}
//						else if(Dispinfo.Breath_Step == 15)
//						{
//								HTR3229_Set_Breath(&Breath9,0,100);
//							  HTR3229_Set_Breath(&Breath10,0,100);
//							  HTR3229_Set_Breath(&Breath11,0,100);
//						}
//						else if(Dispinfo.Breath_Step == 30)
//						{
//								HTR3229_Set_Breath(&Breath6,0,100);
//							  HTR3229_Set_Breath(&Breath7,0,100);
//							  HTR3229_Set_Breath(&Breath8,0,100);
//						}
//						else if(Dispinfo.Breath_Step == 45)
//						{
//								HTR3229_Set_Breath(&Breath3,0,100);
//							  HTR3229_Set_Breath(&Breath4,0,100);
//							  HTR3229_Set_Breath(&Breath5,0,100);
//						}
//						if(Dispinfo.Breath_Step < 60)
//						{
//							Dispinfo.Breath_Step++;
//						}
//				}
//				else if(Dispinfo.Disp_Task == SMOKE_DISP)//2S
//				{
//						if(Dispinfo.Breath_Step == 0)
//						{
//								HTR3229_Set_Breath(&Breath1,1,100);//星球一直呼吸
//						}
//						else if(Dispinfo.Breath_Step == 25)
//						{
//								HTR3229_Set_Breath(&Breath9,0,100);
//							  HTR3229_Set_Breath(&Breath10,0,100);
//							  HTR3229_Set_Breath(&Breath11,0,100);
//						}
//						else if(Dispinfo.Breath_Step == 40)
//						{
//								HTR3229_Set_Breath(&Breath6,0,100);
//							  HTR3229_Set_Breath(&Breath7,0,100);
//							  HTR3229_Set_Breath(&Breath8,0,100);
//						}
//						else if(Dispinfo.Breath_Step == 55)
//						{
//								HTR3229_Set_Breath(&Breath3,0,100);
//							  HTR3229_Set_Breath(&Breath4,0,100);
//							  HTR3229_Set_Breath(&Breath5,0,100);
//						}
//						if(Dispinfo.Breath_Step < 60)
//						{
//							Dispinfo.Breath_Step++;
//						}
//				}
				else if(Dispinfo.Disp_Task == POWER_REST)//2S
				{
						if(Dispinfo.Breath_Step == 0)
						{
								HTR3229_Set_Breath(&Breath1,1,100);//星球一直呼吸
						}
						else if(Dispinfo.Breath_Step == 25)
						{
								HTR3229_Set_Breath(&Breath9,0,100);
							  HTR3229_Set_Breath(&Breath10,0,100);
							  HTR3229_Set_Breath(&Breath11,0,100);
						}
						else if(Dispinfo.Breath_Step == 40)
						{
								HTR3229_Set_Breath(&Breath6,0,100);
							  HTR3229_Set_Breath(&Breath7,0,100);
							  HTR3229_Set_Breath(&Breath8,0,100);
						}
						else if(Dispinfo.Breath_Step == 55)
						{
								HTR3229_Set_Breath(&Breath3,0,100);
							  HTR3229_Set_Breath(&Breath4,0,100);
							  HTR3229_Set_Breath(&Breath5,0,100);
						}
						if(Dispinfo.Breath_Step < 60)
						{
							Dispinfo.Breath_Step++;
						}
				}
				else if(Dispinfo.Disp_Task == PREHEAT_DISP)
				{
						if(Dispinfo.Breath_Step == 0)
						{
								HTR3229_Set_Breath(&Breath3,1,100);
							  HTR3229_Set_Breath(&Breath4,1,100);
							  HTR3229_Set_Breath(&Breath5,1,100);
						}
						else if(Dispinfo.Breath_Step == 15)
						{
								HTR3229_Set_Breath(&Breath9,0,100);
							  HTR3229_Set_Breath(&Breath10,0,100);
							  HTR3229_Set_Breath(&Breath11,0,100);
						}
						else if(Dispinfo.Breath_Step == 30)
						{
								HTR3229_Set_Breath(&Breath6,0,100);
							  HTR3229_Set_Breath(&Breath7,0,100);
							  HTR3229_Set_Breath(&Breath8,0,100);
						}
						if(Dispinfo.Breath_Step < 50)
						{
							Dispinfo.Breath_Step++;
						}
				}
//				else if(Dispinfo.Disp_Task == HEAT_IN_DISP)// || Dispinfo.Disp_Task == PREHEAT_DISP)
//				{
//						
//				}
				
				HTR3229_Breath(&Breath0 );
				HTR3229_Breath(&Breath1 );	
				HTR3229_Breath(&Breath2 );
				HTR3229_Breath(&Breath3 );
				HTR3229_Breath(&Breath4 );
				HTR3229_Breath(&Breath5 );
				HTR3229_Breath(&Breath6 );	
				HTR3229_Breath(&Breath7 );
				HTR3229_Breath(&Breath8 );
				HTR3229_Breath(&Breath9 );
				HTR3229_Breath(&Breath10);
				HTR3229_Breath(&Breath11);
			}
//			if(USBIN && BatInfo.Usb_Lum_Time == 100)
//			{
//				Breath0.Data  = Usb_Breathe_Value[Breath0.Lum ];
//				Breath1.Data  = Usb_Breathe_Value[Breath1.Lum ];
//				Breath2.Data  = Usb_Breathe_Value[Breath2.Lum ];
//				Breath3.Data  = Usb_Breathe_Value[Breath3.Lum ];
//				Breath4.Data  = Usb_Breathe_Value[Breath4.Lum ];
//				Breath5.Data  = Usb_Breathe_Value[Breath5.Lum ];
//				Breath6.Data  = Usb_Breathe_Value[Breath6.Lum ];
//				Breath7.Data  = Usb_Breathe_Value[Breath7.Lum ];
//				Breath8.Data  = Usb_Breathe_Value[Breath8.Lum ];
//				Breath9.Data  = Usb_Breathe_Value[Breath9.Lum ];
//				Breath10.Data = Usb_Breathe_Value[Breath10.Lum];
//			}
//			else
			{
				Breath0.Data  = Breathe_Value[Breath0.Lum ];
				Breath1.Data  = Breathe_Value[Breath1.Lum ];
				Breath2.Data  = Breathe_Value[Breath2.Lum ];
				Breath3.Data  = Breathe_Value[Breath3.Lum ];
				Breath4.Data  = Breathe_Value[Breath4.Lum ];
				Breath5.Data  = Breathe_Value[Breath5.Lum ];
				Breath6.Data  = Breathe_Value[Breath6.Lum ];
				Breath7.Data  = Breathe_Value[Breath7.Lum ];
				Breath8.Data  = Breathe_Value[Breath8.Lum ];
				Breath9.Data  = Breathe_Value[Breath9.Lum ];
				Breath10.Data = Breathe_Value[Breath10.Lum];
				Breath11.Data = Breathe_Value[Breath11.Lum];
			}
			//档位
			Htr_Disp_Data[0x01] = (Dispinfo.Disp_Data0 & c_bit_0) ? Breath0.Data:0;
			Htr_Disp_Data[0x11] = (Dispinfo.Disp_Data0 & c_bit_1) ? Breath0.Data:0;
			Htr_Disp_Data[0x21] = (Dispinfo.Disp_Data0 & c_bit_2) ? Breath0.Data:0;
			Htr_Disp_Data[0x31] = (Dispinfo.Disp_Data0 & c_bit_3) ? Breath0.Data:0;
			Htr_Disp_Data[0x41] = (Dispinfo.Disp_Data0 & c_bit_4) ? Breath0.Data:0;
			Htr_Disp_Data[0x51] = (Dispinfo.Disp_Data0 & c_bit_5) ? Breath0.Data:0;
			Htr_Disp_Data[0x61] = (Dispinfo.Disp_Data0 & c_bit_6) ? Breath0.Data:0;
			Htr_Disp_Data[0x02] = (Dispinfo.Disp_Data0 & c_bit_7) ? Breath0.Data:0;
			Htr_Disp_Data[0x12] = (Dispinfo.Disp_Data0 & c_bit_8) ? Breath0.Data:0;
			Htr_Disp_Data[0x22] = (Dispinfo.Disp_Data0 & c_bit_9) ? Breath0.Data:0;
			Htr_Disp_Data[0x32] = (Dispinfo.Disp_Data0 & c_bit_10)? Breath0.Data:0;
			Htr_Disp_Data[0x42] = (Dispinfo.Disp_Data0 & c_bit_11)? Breath0.Data:0;
			Htr_Disp_Data[0x52] = (Dispinfo.Disp_Data0 & c_bit_12)? Breath0.Data:0;
			Htr_Disp_Data[0x62] = (Dispinfo.Disp_Data0 & c_bit_13)? Breath0.Data:0;
			Htr_Disp_Data[0x71] = (Dispinfo.Disp_Data0 & c_bit_14)? Breath0.Data:0;//H1  小数点
			Htr_Disp_Data[0x72] = (Dispinfo.Disp_Data0 & c_bit_15)? Breath0.Data:0;//H2  V
			
			
			Htr_Disp_Data[0x03] = (Dispinfo.Disp_Data1 & c_bit_0) ? Breath0.Data:0;
			Htr_Disp_Data[0x13] = (Dispinfo.Disp_Data1 & c_bit_1) ? Breath0.Data:0;
			Htr_Disp_Data[0x23] = (Dispinfo.Disp_Data1 & c_bit_2) ? Breath0.Data:0;
			Htr_Disp_Data[0x33] = (Dispinfo.Disp_Data1 & c_bit_3) ? Breath0.Data:0;
			Htr_Disp_Data[0x43] = (Dispinfo.Disp_Data1 & c_bit_4) ? Breath0.Data:0;
			Htr_Disp_Data[0x53] = (Dispinfo.Disp_Data1 & c_bit_5) ? Breath0.Data:0;
			Htr_Disp_Data[0x63] = (Dispinfo.Disp_Data1 & c_bit_6) ? Breath0.Data:0;
			Htr_Disp_Data[0x04] = (Dispinfo.Disp_Data1 & c_bit_7) ? Breath0.Data:0;
			Htr_Disp_Data[0x14] = (Dispinfo.Disp_Data1 & c_bit_8) ? Breath0.Data:0;
			Htr_Disp_Data[0x24] = (Dispinfo.Disp_Data1 & c_bit_9) ? Breath0.Data:0;
			Htr_Disp_Data[0x34] = (Dispinfo.Disp_Data1 & c_bit_10)? Breath0.Data:0;
			Htr_Disp_Data[0x44] = (Dispinfo.Disp_Data1 & c_bit_11)? Breath0.Data:0;
			Htr_Disp_Data[0x54] = (Dispinfo.Disp_Data1 & c_bit_12)? Breath0.Data:0;
			Htr_Disp_Data[0x64] = (Dispinfo.Disp_Data1 & c_bit_13)? Breath0.Data:0;
			Htr_Disp_Data[0x73] = (Dispinfo.Disp_Data1 & c_bit_14)? Breath0.Data:0;//H3  百位1
			Htr_Disp_Data[0x74] = (Dispinfo.Disp_Data1 & c_bit_15)? Breath0.Data:0;//H4  闪电
			
			
			Htr_Disp_Data[0x05] = (Dispinfo.Disp_Data2 & c_bit_0) ? Breath2.Data:0;//上外框
			Htr_Disp_Data[0x15] = (Dispinfo.Disp_Data2 & c_bit_0) ? Breath2.Data:0;//上外框
			Htr_Disp_Data[0x25] = (Dispinfo.Disp_Data2 & c_bit_0) ? Breath2.Data:0;//上外框
			Htr_Disp_Data[0x35] = (Dispinfo.Disp_Data2 & c_bit_0) ? Breath2.Data:0;//上外框
			
			Htr_Disp_Data[0x45] = (Dispinfo.Disp_Data2 & c_bit_3) ? Breath0.Data:0;//星星1从左到右
			Htr_Disp_Data[0x55] = (Dispinfo.Disp_Data2 & c_bit_4) ? Breath0.Data:0;//星星2从左到右
			Htr_Disp_Data[0x65] = (Dispinfo.Disp_Data2 & c_bit_5) ? Breath0.Data:0;//星星3从左到右
			Htr_Disp_Data[0x75] = (Dispinfo.Disp_Data2 & c_bit_6) ? Breath0.Data:0;//星星4从左到右
			
			Htr_Disp_Data[0x06] = (Dispinfo.Disp_Data2 & c_bit_2) ? Breath1.Data:0;//太空人
			Htr_Disp_Data[0x16] = (Dispinfo.Disp_Data2 & c_bit_2) ? Breath1.Data:0;//太空人
			Htr_Disp_Data[0x26] = (Dispinfo.Disp_Data2 & c_bit_2) ? Breath1.Data:0;//太空人
			Htr_Disp_Data[0x36] = (Dispinfo.Disp_Data2 & c_bit_2) ? Breath1.Data:0;//太空人
			Htr_Disp_Data[0x46] = (Dispinfo.Disp_Data2 & c_bit_2) ? Breath1.Data:0;//太空人
			Htr_Disp_Data[0x56] = (Dispinfo.Disp_Data2 & c_bit_2) ? Breath1.Data:0;//太空人
			
			Htr_Disp_Data[0x66] = (Dispinfo.Disp_Data2 & c_bit_1) ? Breath2.Data:0;//下外框
			Htr_Disp_Data[0x76] = (Dispinfo.Disp_Data2 & c_bit_1) ? Breath2.Data:0;//下外框
			Htr_Disp_Data[0x07] = (Dispinfo.Disp_Data2 & c_bit_1) ? Breath2.Data:0;//下外框
			Htr_Disp_Data[0x17] = (Dispinfo.Disp_Data2 & c_bit_1) ? Breath2.Data:0;//下外框
			
			
			
			Htr_Disp_Data[0x27] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//C7左蓝1
			Htr_Disp_Data[0x47] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//E7左蓝1
			Htr_Disp_Data[0x77] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//H7左蓝1
			Htr_Disp_Data[0x38] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//D8左蓝1
			Htr_Disp_Data[0x48] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//E8左蓝1
			
			
			Htr_Disp_Data[0x67] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//G7左蓝2
			Htr_Disp_Data[0x28] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//C8左蓝2
			Htr_Disp_Data[0x58] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//F8左蓝2
			Htr_Disp_Data[0x68] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//G8左蓝2
			                                                                           
			
			Htr_Disp_Data[0x37] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//D7左蓝3
			Htr_Disp_Data[0x57] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//F7左蓝3
			Htr_Disp_Data[0x08] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//A8左蓝3
			Htr_Disp_Data[0x18] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//B8左蓝3
			
			

			Htr_Disp_Data[0x78] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//H8右蓝1
			Htr_Disp_Data[0x79] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//H9右蓝1
			Htr_Disp_Data[0x39] = (Dispinfo.Disp_Data3 & c_bit_0) ? Breath3.Data:0;//D9右蓝1
			
			
			Htr_Disp_Data[0x1A] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//B10右蓝2
			Htr_Disp_Data[0x0A] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//A10右蓝2
			Htr_Disp_Data[0x59] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//F9 右蓝2
			Htr_Disp_Data[0x19] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//B9 右蓝2
			Htr_Disp_Data[0x29] = (Dispinfo.Disp_Data3 & c_bit_1) ? Breath4.Data:0;//C9 右蓝2
			
			
			Htr_Disp_Data[0x09] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//A9 右蓝3
			Htr_Disp_Data[0x49] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//E9 右蓝3
			Htr_Disp_Data[0x69] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//G9 右蓝3
			Htr_Disp_Data[0x2A] = (Dispinfo.Disp_Data3 & c_bit_2) ? Breath5.Data:0;//C10右蓝3
			
			
			Htr_Disp_Data[0x3A] = (Dispinfo.Disp_Data3 & c_bit_3) ? Breath6.Data:0;//D10右绿1
			Htr_Disp_Data[0x6A] = (Dispinfo.Disp_Data3 & c_bit_3) ? Breath6.Data:0;//G10右绿1
			Htr_Disp_Data[0x3B] = (Dispinfo.Disp_Data3 & c_bit_3) ? Breath6.Data:0;//D11右绿1
			
			Htr_Disp_Data[0x4A] = (Dispinfo.Disp_Data3 & c_bit_4) ? Breath7.Data:0;//E10右绿2
			Htr_Disp_Data[0x0B] = (Dispinfo.Disp_Data3 & c_bit_4) ? Breath7.Data:0;//A11右绿2
			Htr_Disp_Data[0x2B] = (Dispinfo.Disp_Data3 & c_bit_4) ? Breath7.Data:0;//C11右绿2
			
			Htr_Disp_Data[0x5A] = (Dispinfo.Disp_Data3 & c_bit_5) ? Breath8.Data:0;//F10右绿3
			Htr_Disp_Data[0x7A] = (Dispinfo.Disp_Data3 & c_bit_5) ? Breath8.Data:0;//H10右绿3
			Htr_Disp_Data[0x1B] = (Dispinfo.Disp_Data3 & c_bit_5) ? Breath8.Data:0;//B11右绿3
			
			
			Htr_Disp_Data[0x4B] = (Dispinfo.Disp_Data3 & c_bit_3) ? Breath6.Data:0;//E11左绿1
			Htr_Disp_Data[0x7B] = (Dispinfo.Disp_Data3 & c_bit_3) ? Breath6.Data:0;//H11左绿1
			Htr_Disp_Data[0x2C] = (Dispinfo.Disp_Data3 & c_bit_3) ? Breath6.Data:0;//C12左绿1
			
			Htr_Disp_Data[0x4C] = (Dispinfo.Disp_Data3 & c_bit_4) ? Breath7.Data:0;//E12左绿2
			Htr_Disp_Data[0x1C] = (Dispinfo.Disp_Data3 & c_bit_4) ? Breath7.Data:0;//B12左绿2
			Htr_Disp_Data[0x5B] = (Dispinfo.Disp_Data3 & c_bit_4) ? Breath7.Data:0;//F11左绿2
			
			Htr_Disp_Data[0x3C] = (Dispinfo.Disp_Data3 & c_bit_5) ? Breath8.Data:0;//D12左绿3
			Htr_Disp_Data[0x0C] = (Dispinfo.Disp_Data3 & c_bit_5) ? Breath8.Data:0;//A12左绿3
			Htr_Disp_Data[0x6B] = (Dispinfo.Disp_Data3 & c_bit_5) ? Breath8.Data:0;//G11左绿3
			
			
			
			Htr_Disp_Data[0x5C] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//F12左红1
			Htr_Disp_Data[0x0D] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//A13左红1
			Htr_Disp_Data[0x3D] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//D13左红1
			

			Htr_Disp_Data[0x6C] = (Dispinfo.Disp_Data3 & c_bit_7) ? Breath10.Data:0;//G12左红2
			Htr_Disp_Data[0x1D] = (Dispinfo.Disp_Data3 & c_bit_7) ? Breath10.Data:0;//B13左红2
			
			
			Htr_Disp_Data[0x7C] = (Dispinfo.Disp_Data3 & c_bit_8) ? Breath11.Data:0;//H12左红3
			Htr_Disp_Data[0x2D] = (Dispinfo.Disp_Data3 & c_bit_8) ? Breath11.Data:0;//C13左红3
			
			
			Htr_Disp_Data[0x4E] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//E14右红1
			Htr_Disp_Data[0x5E] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//F14右红1
			Htr_Disp_Data[0x0E] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//A14右红1
			Htr_Disp_Data[0x4D] = (Dispinfo.Disp_Data3 & c_bit_6) ? Breath9.Data:0;//E13右红1
			
			
			Htr_Disp_Data[0x2E] = (Dispinfo.Disp_Data3 & c_bit_7) ? Breath10.Data:0;//C14右红2
			Htr_Disp_Data[0x6D] = (Dispinfo.Disp_Data3 & c_bit_7) ? Breath10.Data:0;//G13右红2
			Htr_Disp_Data[0x5D] = (Dispinfo.Disp_Data3 & c_bit_7) ? Breath10.Data:0;//F13右红2
			
			
			Htr_Disp_Data[0x7D] = (Dispinfo.Disp_Data3 & c_bit_8) ? Breath11.Data:0;//H13右红3
			Htr_Disp_Data[0x1E] = (Dispinfo.Disp_Data3 & c_bit_8) ? Breath11.Data:0;//B14右红3
			Htr_Disp_Data[0x3E] = (Dispinfo.Disp_Data3 & c_bit_8) ? Breath11.Data:0;//D14右红3

   
//			iic_start();							             //发送起动信号
//			iic_write_w(0x68);				             //写器件地址    //将地址页分离出来，合并在指令中
//			iic_write_w(uiAddr);		  			       //发送地址
//			iic_write_w(ucData);			  		       //发送数值
//			iic_stop();						  	             //发送停止信号  
//      HTR3229_init();
			unsigned char WriteAdd = 0x90;	 //
		  unsigned char WriteDat = 0xFF;   //CS I MAX    电流大小
			for(unsigned char i=0;i<16;i++)
			{
				HTR3229_WriteTwoByteOnAddr(WriteAdd,WriteDat);//亮度值设置
				WriteAdd++;
				delay_us(1); 		
			}

			HTR3229_WriteTwoByteOnAddr( 0xA0,0x01);
			delay_us(1); 	

			HTR3229_WriteTwoByteOnAddr( 0xA1,0x40);    //GCC电流大小设置
			delay_us(1);
			for(unsigned char i=0;i<129;i++)//
			{
				iic_start();					   //开始
				iic_write_w(0x68);
			
				iic_write_w(i);		  			       //发送地址
  			iic_write_w(Htr_Disp_Data[i]);			  		       //发送数值
				iic_stop();     //结束
			}
			//HTR3229_I2C_Write_128(0x00);
	}
	else
	{
			
	}
}                                                                  









