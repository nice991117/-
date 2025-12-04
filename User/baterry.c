#include "main.h"


const  u16 _t_list_digit_list_d1[]=
{
		0X3F ,
		0X6  ,
		0X5B ,
		0X4F ,
		0X66 ,
		0X6D ,
		0X7D ,
		0X7  ,
		0X7F ,
		0X6F ,
};




BatInfoTypedef   BatInfo;
volatile uint32_t Vref12_Buf;


void     BatVoltage(void)
{
	
	
#if 0	
  BatInfo.adc_value= GetADCValue(BAT_CHANNEL);//sample vfent
	BatInfo.test_value_1v2 = Adc_CalBatRef();
  BatInfo.Bat_Volt =  (u32)BatInfo.test_value_1v2*4095ul/BatInfo.adc_value;
#else

  BatInfo.adc_value= GetADCValue(BAT_CHANNEL);//sample vfent
//	BatInfo.test_value_1v2 = Adc_CalBatRef();
  BatInfo.Bat_Volt =  (u32)BatInfo.test_value_1v2*4096ul/BatInfo.adc_value;

#endif	
}

//1111 1111 1111 1111
//1101 1111 1011 1111
//0xdfbf






void    Get_Bat_Leve_Map(void)
{
	   if(BatInfo.Bat_Leve >= 100)
		 {  
				Dispinfo.Disp_Bat_Data = DISP_100_MASK|DISP_BAT_MASK; 
		 }
	   else 
		 {  
			  Dispinfo.Disp_Bat_Data = _t_list_digit_list_d1[BatInfo.Bat_Leve/10]|DISP_BAT_MASK;
				Dispinfo.Disp_Bat_Data |= _t_list_digit_list_d1[BatInfo.Bat_Leve%10]<<7;
		 }
}






void  Get_Oil_Leve_Map(void)
{
//		 if(BatInfo.Oil_Leve >= 100)
//		 {  
//				Dispinfo.Disp_Oil_Data = DISP_100_MASK; 
//		 }
//	   else 
//		 {  
//			      Dispinfo.Disp_Oil_Data = _t_list_digit_list_d1[BatInfo.Oil_Leve%10];
//				    Dispinfo.Disp_Oil_Data |= _t_list_digit_list_d1[BatInfo.Oil_Leve/10]<<7;
//		 }
}



void  Get_Puff_Map(void)
{
//		if(OutInfo.Puff_Cnt < 10)
//	  {
//			Dispinfo.Puff_Data = (_t_list_digit_list_d1[OutInfo.Puff_Cnt%10]);//从左到右 第三位
//		}
//		else if(OutInfo.Puff_Cnt < 100)
//		{
//			Dispinfo.Puff_Data = (_t_list_digit_list_d1[OutInfo.Puff_Cnt/10]);//从左到右 第三位
//			Dispinfo.Puff_Data |= (_t_list_digit_list_d1[OutInfo.Puff_Cnt%10]<<7);//从左到右 第二位
//		}
//		else
//		{
//			Dispinfo.Puff_Data =  (_t_list_digit_list_d1[OutInfo.Puff_Cnt/100]);       //从左到右 第三位
//			Dispinfo.Puff_Data |= (_t_list_digit_list_d1[(OutInfo.Puff_Cnt/10)%10]<<7);  //从左到右 第二位
//			Dispinfo.Puff_Data |= (_t_list_digit_list_d1[OutInfo.Puff_Cnt%10]<<14);       //从左到右 第一位
//		}
//		Dispinfo.Puff_Data |= DISP_PUFFS_MASK;
}









void   Get_Power_Rest_BatLeve(void)
{
		BatVoltage();

		if(BatInfo.Bat_Volt >= 4120)
		{
			BatInfo.Percent_Level_Buff = 100;
		}
		else if(BatInfo.Bat_Volt <= 3250)
		{
			BatInfo.Percent_Level_Buff = 0;
		}
		else
		{
			if(BatInfo.Bat_Volt <= 3550)
			{
						BatInfo.Percent_Level_Buff = 0 + (BatInfo.Bat_Volt-3250)/60;//5%
			}
			else if(BatInfo.Bat_Volt <= 3650)
			{
						BatInfo.Percent_Level_Buff = 5 + (BatInfo.Bat_Volt-3550)/20;//5%
			}
			else if(BatInfo.Bat_Volt <= 3700)
			{
						BatInfo.Percent_Level_Buff = 10 + (BatInfo.Bat_Volt-3650)/5;//10%
			}
			else if(BatInfo.Bat_Volt <= 3720)
			{
						BatInfo.Percent_Level_Buff = 20 + (BatInfo.Bat_Volt-3700)/2;//10%
			}
			else if(BatInfo.Bat_Volt <= 3740)
			{
						BatInfo.Percent_Level_Buff = 30 + (BatInfo.Bat_Volt-3720)/2;//10%
			}
			else if(BatInfo.Bat_Volt <= 3780)
			{
						BatInfo.Percent_Level_Buff = 40 + (BatInfo.Bat_Volt-3740)/4;//10%
			}
			else if(BatInfo.Bat_Volt <= 3840)
			{
						BatInfo.Percent_Level_Buff = 50 + (BatInfo.Bat_Volt-3780)/6;//10%
			}
			else if(BatInfo.Bat_Volt <= 3900)
			{
						BatInfo.Percent_Level_Buff = 60 + (BatInfo.Bat_Volt-3840)/6;//10%
			}
			else if(BatInfo.Bat_Volt <= 3960)
			{
						BatInfo.Percent_Level_Buff = 70 + (BatInfo.Bat_Volt-3900)/6;//10%
			}
			else if(BatInfo.Bat_Volt <= 4020)
			{
						BatInfo.Percent_Level_Buff = 80 + (BatInfo.Bat_Volt-3960)/6;//10%
			}
			else
			{
						BatInfo.Percent_Level_Buff = 90 + (BatInfo.Bat_Volt-4020)/10;//10%
						if(BatInfo.Percent_Level_Buff >= 100)
						{
							BatInfo.Percent_Level_Buff = 100;
						}
			}
		}
}




void     Smok_Start_Bat_Leve_Deal(void)
{
   BatInfo.Bat_Out_Smok_Max_Time = 80000;//8S
	 if(!BatInfo.Bat_Leve_Delay_Cnt)//回复一下电量  最小时间为2.5S
   {   
		   if(BatInfo.Bat_Leve)
			 {
				 Get_Power_Rest_BatLeve();
				 if(BatInfo.Bat_Leve >= BatInfo.Percent_Level_Buff+8)
				 {
						BatInfo.Bat_Out_Smok_Max_Time = 20000;//2S
				 }
				 else if(BatInfo.Percent_Level_Buff > BatInfo.Bat_Leve+8)
				 {
						BatInfo.Bat_Out_Smok_Max_Time = 200000;//20S
				 }
				 else
				 {
					  BatInfo.Bat_Out_Smok_Max_Time = (u32)BatInfo.Bat_Out_Smok_Max_Time*BatInfo.Percent_Level_Buff;
					  BatInfo.Bat_Out_Smok_Max_Time = (u32)BatInfo.Bat_Out_Smok_Max_Time/BatInfo.Bat_Leve;	
					  if( BatInfo.Bat_Out_Smok_Max_Time < 20000)
					  {
						 	 BatInfo.Bat_Out_Smok_Max_Time = 20000;//2S
					  }
					 
						if( BatInfo.Bat_Out_Smok_Max_Time > 200000)
					  {
						 	 BatInfo.Bat_Out_Smok_Max_Time = 200000;//20S
					  }
				 }
		   }
	 }
}







void   Get_Bat_Leve(void)
{
   if(OUTLOAD)
	 {    
			SysInfo.Sleep_Time = 30;
		  BatInfo.Bat_Leve_Delay_Cnt = 25;  
		  if(BatInfo.Bat_Leve > 1)
			{
				if(++BatInfo.Bat_Out_Smok_Time > BatInfo.Bat_Out_Smok_Max_Time)// 最大掉电时间
				{
						BatInfo.Bat_Out_Smok_Time = 0;
						BatInfo.Bat_Leve--;
					  Get_Bat_Leve_Map();
				}
		  }
			return; 
	 }
	 if(BatInfo.Bat_Leve_Delay_Cnt){BatInfo.Bat_Leve_Delay_Cnt--;}
   else
	 {
		  BatVoltage();
		  if(USBIN)
			{  
				SysInfo.Sleep_Time = 30;
//				if(!BatInfo.Ovp_En)
//				{  
//					if(BatInfo.Usb_Ad_Volt >= 1150)
//					{
//						if(CHRG_IO)
//						{
//							if(++BatInfo.OvpOn_Cnt >= 10)
//							{
//								BatInfo.OvpOn_Cnt = 0;
//								BatInfo.Ovp_En = 1;
//								Disp_Ovp_EN;
//							}
//							return;
//						 }
//					 }
//				 }
//				 else
//				 {   
//						 if(!CHRG_IO)
//						 {
//							 if(++BatInfo.OvpOff_Cnt >= 10)
//							 {
//								 BatInfo.OvpOff_Cnt = 0;
//								 BatInfo.Ovp_En = 0;
//								 Disp_Usb_In;
//							 }
//						 }
//						 return;
//				 }
				if(!BatInfo.Usb_Full_Flag)
				{
				    BatInfo.Usb_Disp_Full_Cnt = 1000;
					  if(BatInfo.Bat_Leve >= 100)
						{
							BatInfo.Usb_Full_Flag = 1;
						}
					  if(BatInfo.Bat_Leve >90 && BatInfo.Bat_Leve < 100)//此时强制充
						{
							 if(BatInfo.Bat_Charge_Error_Up_Cnt <= 1300){BatInfo.Bat_Charge_Error_Up_Cnt++;}
							 else
							 {
										BatInfo.Bat_Charge_Error_Up_Cnt = 0; 
								    BatInfo.Bat_Charge_Ic_Up_Cnt = 0; 
								    BatInfo.Bat_Charge_Up_Cnt = 0; 
								    BatInfo.Bat_Out_Smok_Time = 0;
										if(BatInfo.Bat_Leve < 100)
										{
											BatInfo.Bat_Leve++;
											Get_Bat_Leve_Map();
										}
							 }
						}
					
					  if(CHRG_IO)
						{   
							 if(BatInfo.Bat_Charge_Ic_Up_Cnt <= 50){BatInfo.Bat_Charge_Ic_Up_Cnt++;}
							 else
							 {
										BatInfo.Bat_Charge_Error_Up_Cnt = 0; 
								    BatInfo.Bat_Charge_Ic_Up_Cnt = 0; 
								    BatInfo.Bat_Charge_Up_Cnt = 0; 
								    BatInfo.Bat_Out_Smok_Time = 0;
										if(BatInfo.Bat_Leve < 100)
										{
											BatInfo.Bat_Leve++;
											Get_Bat_Leve_Map();
										}
							 }
						}
						else
						{
							 if(BatInfo.Bat_Charge_Up_Cnt <= 200){BatInfo.Bat_Charge_Up_Cnt++;}
							 else
							 {     
							 		 Get_Power_Rest_BatLeve();
							 		 if(BatInfo.Percent_Level_Buff > BatInfo.Bat_Leve)
							 		 {   
							 				BatInfo.Bat_Charge_Error_Up_Cnt = 0; 
											BatInfo.Bat_Charge_Ic_Up_Cnt = 0; 
											BatInfo.Bat_Charge_Up_Cnt = 0; 
											BatInfo.Bat_Out_Smok_Time = 0;
							 				if(BatInfo.Bat_Leve < 100)
											{
												BatInfo.Bat_Leve++;
												Get_Bat_Leve_Map();
											}
							 		 }
							 }
					 }
				}
			}
			else
			{
				BatInfo.Bat_Charge_Error_Up_Cnt = 0; 
				BatInfo.Bat_Charge_Ic_Up_Cnt = 0; 
				BatInfo.Bat_Charge_Up_Cnt = 0; 
			}
	 }
}

