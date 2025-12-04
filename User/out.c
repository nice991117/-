#include "main.h"



OutInfoTypedef    OutInfo;


uint8_t   Gear_Leve;
uint16_t  Oil_Time;
uint16_t  Oil_Max_Time;



uint8_t  R3ms;


void   OutOffDeal(void)
{  
	 OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
	 MOS_OFF; 
	 CLR_OUTSTART;
	 CLR_OUTLOAD;
	 CLR_PREHEAT;
	 OUT_IO_ATUO_DIGA();
	 Clr_Data();

}


void   Get_Oil_Map(void)
{
   
}




void   Get_Out_Volt(void)
{ 
       OutInfo.Out_Adc_Volt = GetADCValue(OUT_CHANNEL);
       OutInfo.Out_Volt = (u32)OutInfo.Out_Adc_Volt*BatInfo.Bat_Volt>>12;
}

void    Out_Deal(void)
{  
		u8 i;


	 if(OUTSTART)
   {
			 CLR_OUTSTART;
			 
			 OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
			 MOS_OFF;  
			 CLR_OUTLOAD;
			 if(ScanInfo.Usb_En || Dispinfo.Disp_Error_En){return;}
			 
			 Dispinfo.Disp_Num = 0;
			 Dispinfo.Disp_Task = Idle;

		   BatVoltage();
			 if(BatInfo.Bat_Volt <= 3300||!BatInfo.Bat_Leve)
			 { 
			   Disp_Bat_Low;
			   return;
			 }
			 
			 if(BatInfo.Bat_Volt <= 3600){OutInfo.Short_Volt = 3950;}
			 else{OutInfo.Short_Volt = 3960;}
			 
			 Smok_Start_Bat_Leve_Deal();
			 OUT_IO_DIGA_ATUO();
			 Set_Data();
			 
			 
			 i = 50;
			 while(i)
			 {
					i--;
					MOS_ON; 
					LL_IWDG_ReloadCounter(IWDG);
			 }
			 OutInfo.Out_Adc_Volt = GetADCValue(OUT_CHANNEL);
			 MOS_OFF;

			 if(OutInfo.Out_Adc_Volt <= OutInfo.Short_Volt)
			 {  
						Disp_Short;
						return;
			 }
			 
			 if(OutInfo.Out_Adc_Volt >= 4090)
			 {  
						Disp_No_Heat;
					  return;
			 }
			 
			 CHRG_DIS;
			 OutInfo.Out_Pwm_Duty  = DUTY_MAX_VOLT;
			 MOS_ON;
			 OutInfo.Bat_Low_Cnt = 0;
			 OutInfo.Int_Mos_Cnt = 0;		
			 if(OutInfo.Out_Gear == 0)
			 {
					OutInfo.Set_Out_Volt = 3150;
			 }
			 else
			 {
					OutInfo.Set_Out_Volt = 3450;
			 }
			 Disp_StartSmoke;
			 OutInfo.Smok_Time = 80;
			 OutInfo.Out_Pwm_Cycle = 0;
			 SET_OUTLOAD;
			 OutInfo.Out_Mos_Interrup_Ctr_Flag = 1;
	 }
	 if(OUTLOAD)
	 {   
			if(OutInfo.Int_Mos_Cnt>1)
			{
					OutInfo.Out_Adc_Volt = GetADCValue(OUT_CHANNEL);
					if(OutInfo.Int_Mos_Cnt>1)
					{
							if(OutInfo.Out_Adc_Volt >= 500 && OutInfo.Out_Adc_Volt < 3000)
							{
									Disp_Short;
									return;
							}
					}
			}
	    if(!OutInfo.Smok_Time)
		  {  
					Disp_SmokOver;
					return;
		  }
	   
		 if(OutInfo.Out_Duty_Main_Deal_Flag == 1)
		 {
		    OutInfo.Out_Duty_Main_Deal_Flag = 0;
			  BatVoltage();
			  if(BatInfo.Bat_Volt <= 2900){OutInfo.Bat_Low_Cnt++;}
				if(OutInfo.Bat_Low_Cnt >= 10)
				{
						OutInfo.Bat_Low_Cnt = 0; 
					  Disp_Bat_Low;
						return;  
				}
				
				OutInfo.Out_Adc_Volt = GetADCValue(OUT_CHANNEL);
				OutInfo.Out_Volt = (u32)OutInfo.Out_Adc_Volt*BatInfo.Bat_Volt>>12;
				OutInfo.Out_Pwm_Duty_Temp =  (u32)OutInfo.Set_Out_Volt*200ul/OutInfo.Out_Volt;
				if(OutInfo.Out_Pwm_Duty_Temp >= DUTY_MAX_VOLT){  OutInfo.Out_Pwm_Duty = DUTY_MAX_VOLT;}
				else if(OutInfo.Out_Pwm_Duty_Temp <= DUTY_MIN_VOLT)
				{
					 OutInfo.Out_Pwm_Duty  = DUTY_MIN_VOLT;
				}
				else
				{
					 #if 1
					 OutInfo.Out_Pwm_Duty = OutInfo.Out_Pwm_Duty_Temp;
					 #else
					 OutInfo.Out_Pwm_Duty = (u32)(OutInfo.Out_Pwm_Duty_Temp * OutInfo.Out_Pwm_Duty_Temp)/DUTY_MAX_VOLT;
					 #endif
				}
		 }
		 
	 
	 }
	 else
	 {  
		  if(OutInfo.Out_Mos_Interrup_Ctr_Flag)
			{
	      OutOffDeal();
	    }
	 }




}








