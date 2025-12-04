#include "main.h"


Dispinfotypedef    Dispinfo;

void   Set_Disp_Num(u8 num,u16 low,u16 high)
{
  Dispinfo.Disp_Time = 0;
  Dispinfo.Disp_Num = num;
	Dispinfo.Disp_Low_Time = low;
  Dispinfo.Disp_High_Time = high;
}


void   Disp_Deal(void)
{
  if(BatInfo.Usb_Full_Flag)
	{
		if(BatInfo.Usb_Disp_Full_Cnt)
		{
			BatInfo.Usb_Disp_Full_Cnt--;
		}
  }
	if(Dispinfo.Disp_Num)
  {   
		 SysInfo.Sleep_Time = 30;
	   if(++Dispinfo.Disp_Time < Dispinfo.Disp_Low_Time) 
     {
				if(ScanInfo.Usb_En)
				{
					if(BatInfo.Usb_Full_Flag)
					{
						Breath4En = 0;
						Breath4_1Data = 0xff;
						if(BatInfo.Usb_Disp_Full_Cnt)
						{
							Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
						}
						else
						{
							Dispinfo.Disp_Data0 = 0;
							Dispinfo.Disp_Data1 = 0;
						}
					}
					else
					{
						Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data&0x7FFFul;
					}
				}
				else if(Dispinfo.Disp_Task == SMOK_OVER_DISP)
				{
					 Dispinfo.Disp_Data0 = 0;
					 Dispinfo.Disp_Data1 = 0;
				}
				else if(Dispinfo.Disp_Task == HEAT_LOW_DISP || Dispinfo.Disp_Task == HEAT_HIGH_DISP)
				{
					 Dispinfo.Disp_Data0 = 0;
					 Dispinfo.Disp_Data1 = 0;
				}
				else if(Dispinfo.Disp_Task == BAT_LOW_DISP)
				{
					 Dispinfo.Disp_Data0 = 0;
				}
				else if(Dispinfo.Disp_Task == USB_OUT_DISP)
				{
					 Dispinfo.Disp_Data0 = 0;
				}
		 }
		 else if(Dispinfo.Disp_Time > Dispinfo.Disp_High_Time)
		 {
		   Dispinfo.Disp_Time = 0;
			 if(Dispinfo.Disp_Num&&Dispinfo.Disp_Num<100)
			 {
					Dispinfo.Disp_Num--;
			 }
			 if(!Dispinfo.Disp_Num)
		   {
			      if(Dispinfo.Disp_Task == POWER_FAST)
		        { 
							Get_Power_Rest_BatLeve();
							BatInfo.Bat_Leve = BatInfo.Percent_Level_Buff;
		          Disp_Power_Rest;
		        } 
						else
						{
							if(Dispinfo.Disp_Task == GEAR_DISP || Dispinfo.Disp_Task == SMOK_STOP_DISP)
							{
								Max_All_Data();
								BreathStopEn = 1;
							}
							else
							{
								Breath0En = 0;
						    Breath1En = 0;
						    Breath2En = 0;
						    Breath3En = 0;
						    Breath4En = 0;
						    Breath5En = 0;
						    Breath6En = 0;
						    Breath7En = 0;
								Min_All_Data();
							}
							Dispinfo.Disp_Task = Idle;
						}
					  Dispinfo.Disp_Error_En = 0;
			 }
			 else
			 {
						if(Dispinfo.Disp_Task == POWER_REST)
					  {
						 		Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
							  Dispinfo.Disp_Task = Idle;
							  Dispinfo.Disp_Error_En = 0;
					  }
			 }
		 }
		 else
		 {
			  if(ScanInfo.Usb_En)
				{
					if(BatInfo.Usb_Full_Flag)
					{
						Breath4En = 0;
						Breath4_1Data = 0xff;
						if(BatInfo.Usb_Disp_Full_Cnt)
						{
							Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
						}
						else
						{
							Dispinfo.Disp_Data0 = 0;
							Dispinfo.Disp_Data1 = 0;
						}
					}
					else
					{
						Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
					}
				}
			  else if(Dispinfo.Disp_Task == SMOK_OVER_DISP)
				{
					 Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
					 Dispinfo.Disp_Data1 = 0x1000;
				}
				else if(Dispinfo.Disp_Task == HEAT_LOW_DISP || Dispinfo.Disp_Task == HEAT_HIGH_DISP)
				{
					 Dispinfo.Disp_Data0 = 0xffff;
		       Dispinfo.Disp_Data1 = 0x1000;
				}
				else if(Dispinfo.Disp_Task == BAT_LOW_DISP)
				{
					 Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				}
				else if(Dispinfo.Disp_Task == USB_OUT_DISP)
				{
					 Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				}
		 }
	}
}


void   Disp_Waring_Deal(void)
{
	if(Dispinfo.Disp_Warning_En)//等待发送结束
	 {
	    Dispinfo.Disp_Warning_En = 0;
		  SysInfo.Sleep_Time = 30;
			Drive_IC_Init();
		  Get_Bat_Leve_Map();
		  BreathStopEn =0;
		  switch(Dispinfo.Disp_Task)
			{
        case POWER_FAST  :   
						 Dispinfo.Disp_Error_En = 1;
						 Set_Disp_Num(1,0,50);
						 Dispinfo.Disp_Data0 = 0;
		         Dispinfo.Disp_Data1 = 0;
						 Breath0En = 0;
						 Breath1En = 0;
						 Breath2En = 0;
						 Breath3En = 0;
						 Breath4En = 0;
						 Breath5En = 0;
						 Breath6En = 0;
						 Breath7En = 0;
						 Min_All_Data();
				break;
				
				case POWER_REST  :   
						 Dispinfo.Disp_Error_En = 1;
						 Set_Disp_Num(2,0,200);//全屏亮三秒
				     Dispinfo.Disp_Data0 = 0xffff;
		         Dispinfo.Disp_Data1 = 0xffff;
						 Breath0En = 0;
						 Breath1En = 0;
						 Breath2En = 0;
						 Breath3En = 0;
						 Breath4En = 0;
						 Breath5En = 0;
						 Breath6En = 0;
						 Breath7En = 0;
						 Max_All_Data();
				break;
				
				case GEAR_DISP:
					   Dispinfo.Disp_Error_En = 0;
				     Set_Disp_Num(15,0,100);
						 Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				     if(OutInfo.Out_Gear)
						 {
								Dispinfo.Disp_Data1 = 0xffff;
						 }
						 else
						 {
								Dispinfo.Disp_Data1 = 0xefff;
						 }
						 if(!Breath1En)
						 {
							 Min_All_Data();
							 Breath0_1Data  = 200;
							 Breath2_1Data  = 200;
							 Breath3_1Data  = 200;
							 Breath5_1Data  = 200;
							 Breath6_1Data  = 200;
							 Breath0En = 0;Breath0Lm = 0;//数字
							 Breath1En = 1;Breath1Lm = 0;//轨道1
							 Breath2En = 0;Breath2Lm = 0;//轨道2
							 Breath3En = 0;Breath3Lm = 0;//轨道3
							 Breath4En = 1;Breath4Lm = 0;//小圆点
							 Breath5En = 0;Breath5Lm = 0;//其他比特币
							 Breath6En = 0;Breath6Lm = 0;//中间比特币
							 Breath7En = 1;Breath7Lm = 0;//数字01
						 }
				break;
						 

				case SMOKE_DISP      : 
					   Dispinfo.Disp_Error_En = 0;
						 Set_Disp_Num(100,0,100);
				     Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				     if(OutInfo.Out_Gear)
						 {
								Dispinfo.Disp_Data1 = 0xffff;
						 }
						 else
						 {
								Dispinfo.Disp_Data1 = 0xefff;
						 }
						 if(!Breath1En)
						 {
							 Min_All_Data();
							 Breath0_1Data  = 200;
							 Breath2_1Data  = 200;
							 Breath3_1Data  = 200;
							 Breath5_1Data  = 200;
							 Breath6_1Data  = 200;
							 Breath0En = 0;Breath0Lm = 0;//数字
							 Breath1En = 1;Breath1Lm = 0;//轨道1
							 Breath2En = 0;Breath2Lm = 0;//轨道2
							 Breath3En = 0;Breath3Lm = 0;//轨道3
							 Breath4En = 1;Breath4Lm = 0;//小圆点
							 Breath5En = 0;Breath5Lm = 0;//其他比特币
							 Breath6En = 0;Breath6Lm = 0;//中间比特币
							 Breath7En = 1;Breath7Lm = 0;//数字01
						 }
				break;
				
				case SMOK_STOP_DISP      : 
					   Dispinfo.Disp_Error_En = 0;
				     Set_Disp_Num(8,0,100);
				     Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				     if(OutInfo.Out_Gear)
						 {
								Dispinfo.Disp_Data1 = 0xffff;
						 }
						 else
						 {
								Dispinfo.Disp_Data1 = 0xefff;
						 }
						 if(!Breath1En)
						 {
							 Min_All_Data();
							 Breath0_1Data  = 200;
							 Breath2_1Data  = 200;
							 Breath3_1Data  = 200;
							 Breath5_1Data  = 200;
							 Breath6_1Data  = 200;
							 Breath0En = 0;Breath0Lm = 0;//数字
							 Breath1En = 1;Breath1Lm = 0;//轨道1
							 Breath2En = 0;Breath2Lm = 0;//轨道2
							 Breath3En = 0;Breath3Lm = 0;//轨道3
							 Breath4En = 1;Breath4Lm = 0;//小圆点
							 Breath5En = 0;Breath5Lm = 0;//其他比特币
							 Breath6En = 0;Breath6Lm = 0;//中间比特币
							 Breath7En = 1;Breath7Lm = 0;//数字01
						 }
				break;

				case SMOK_OVER_DISP      :  
					   Dispinfo.Disp_Error_En = 1;
						 Set_Disp_Num(2,25,50);
				     //当前电量
				     Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
		         Dispinfo.Disp_Data1 = 0x1000;
						 Breath0En = 0;
						 Breath1En = 0;
						 Breath2En = 0;
						 Breath3En = 0;
						 Breath4En = 0;
						 Breath5En = 0;
						 Breath6En = 0;
						 Breath7En = 0;
						 Max_All_Data();
				break;
				
				case HEAT_LOW_DISP        :  //短路保护
					   Dispinfo.Disp_Error_En = 1;
						 Set_Disp_Num(5,25,50);
						 Dispinfo.Disp_Data0 = 0xffff;
		         Dispinfo.Disp_Data1 = 0x1000;
						 Breath0En = 0;
						 Breath1En = 0;
						 Breath2En = 0;
						 Breath3En = 0;
						 Breath4En = 0;
						 Breath5En = 0;
						 Breath6En = 0;
						 Breath7En = 0;
						 Max_All_Data();
				break;
				
				case HEAT_HIGH_DISP        :  
					   Dispinfo.Disp_Error_En = 0; 
						 Set_Disp_Num(2,25,50);
						 Dispinfo.Disp_Data0 = 0xffff;
		         Dispinfo.Disp_Data1 = 0x1000;
						 Breath0En = 0;
						 Breath1En = 0;
						 Breath2En = 0;
						 Breath3En = 0;
						 Breath4En = 0;
						 Breath5En = 0;
						 Breath6En = 0;
						 Breath7En = 0;
						 Max_All_Data();
				break;
				
				case BAT_LOW_DISP        :  
					   Dispinfo.Disp_Error_En = 1; 
				     Set_Disp_Num(10,50,100);
				     Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				     if(OutInfo.Out_Gear)
						 {
								Dispinfo.Disp_Data1 = 0xffff;
						 }
						 else
						 {
								Dispinfo.Disp_Data1 = 0xefff;
						 }
						 if(!Breath1En)
						 {
							 Min_All_Data();
							 Breath0_1Data  = 200;
							 Breath2_1Data  = 200;
							 Breath3_1Data  = 200;
							 Breath5_1Data  = 200;
							 Breath6_1Data  = 200;
							 Breath0En = 0;Breath0Lm = 0;//数字
							 Breath1En = 1;Breath1Lm = 0;//轨道1
							 Breath2En = 0;Breath2Lm = 0;//轨道2
							 Breath3En = 0;Breath3Lm = 0;//轨道3
							 Breath4En = 1;Breath4Lm = 0;//小圆点
							 Breath5En = 0;Breath5Lm = 0;//其他比特币
							 Breath6En = 0;Breath6Lm = 0;//中间比特币
							 Breath7En = 1;Breath7Lm = 0;//数字01
						 }
				break;
				 
				case USB_IN_DISP         : 
					   Dispinfo.Disp_Error_En = 0;
						 Set_Disp_Num(100,50,100); 
						 Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				     if(OutInfo.Out_Gear)
						 {
								Dispinfo.Disp_Data1 = 0x1400;
						 }
						 else
						 {
								Dispinfo.Disp_Data1 = 0x0400;
						 }
						 Min_All_Data();
						 Breath0_1Data  = 200;//数字
						 Breath6_1Data  = 200;//中间比特币
						 Breath0En = 0;//数字
						 Breath1En = 0;//轨道1
						 Breath2En = 0;//轨道2
						 Breath3En = 0;//轨道3
						 Breath4En = 1;Breath4Lm = 0;//小圆点
						 Breath5En = 0;//其他比特币
						 Breath6En = 0;//中间比特币
						 Breath7En = 0;//数字01
				break;
				
				case USB_OUT_DISP        : 
					   Dispinfo.Disp_Error_En = 0;
						 Set_Disp_Num(3,50,100);
					   Dispinfo.Disp_Data0 = Dispinfo.Disp_Bat_Data;
				     if(OutInfo.Out_Gear)
						 {
								Dispinfo.Disp_Data1 = 0x1400;
						 }
						 else
						 {
								Dispinfo.Disp_Data1 = 0x0400;
						 }
						 Min_All_Data();
						 Breath0_1Data  = 200;//数字
						 Breath6_1Data  = 200;//中间比特币
						 Breath0En = 0;//数字
						 Breath1En = 0;//轨道1
						 Breath2En = 0;//轨道2
						 Breath3En = 0;//轨道3
						 Breath4En = 1;Breath4Lm = 0;//小圆点
						 Breath5En = 0;//其他比特币
						 Breath6En = 0;//中间比特币
						 Breath7En = 0;//数字01
				break;
				
				case USB_OVP_DISP       :  
					   Dispinfo.Disp_Error_En = 0;
						 Set_Disp_Num(100,0,100);
				break;
				

				
			}
	 }
}











