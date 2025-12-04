#include "main.h"



ScanInfoTypedef  ScanInfo;
u8 Power_Flag;


void    Get_Usb_Ad(void)
{
	 #if 1
   BatVoltage();
	
   BatInfo.Usb_Ad_Volt = GetADCValue(USB_CHANNEL);
	 
   BatInfo.Usb_Ad_Volt =  (u32)BatInfo.Bat_Volt*BatInfo.Usb_Ad_Volt>>12;
 
	 #else
	 u16	Val_Adc=0;
   u16	Usb_AD_Temp=0;
   
   Val_Adc = GetADCValue(BAT_CHANNEL);
   
   Usb_AD_Temp =  GetADCValue(USB_CHANNEL);
   
   BatInfo.Usb_Ad_Volt = (u32)1200*Usb_AD_Temp/Val_Adc; //理论2500表示在充电中，3000以上表示为充满
	 #endif
}

void   Out_Stop(void)
{

   if(OUTLOAD)
	 {
	    Disp_Smok_Stop;
	 }

}



void   Power_Rest_Scan(void)
{
	  if(MIC_IO)
		{ 
			ScanInfo.Mic_En = 1; 
		}
}

void    Port_Scan(void)
{
	  if(Dispinfo.Disp_Task == POWER_FAST || Dispinfo.Disp_Task == POWER_REST){return;}
		
		if(MIC_IO)
		{
		     if(!ScanInfo.Mic_En)
				 {
					 SysInfo.Sleep_Time = 30;
					 if(++ScanInfo.Mic_Delay_Cnt > 3)
					 {
							ScanInfo.Mic_Delay_Cnt = 0; 
							ScanInfo.Mic_En = 1;
							CLR_PREHEAT;
							SET_OUTSTART;
						
					 }
				 }
				 else
				 {
					 ScanInfo.Mic_Delay_Cnt = 0;
				 }
		}
		else
		{
				if(ScanInfo.Mic_En)
				{
				    SysInfo.Sleep_Time = 30;
						if(++ScanInfo.Mic_Delay_Cnt > 3)
					  {
							ScanInfo.Mic_Delay_Cnt = 0; 
							ScanInfo.Mic_En = 0;
							Out_Stop();
						}
				}
				else
				{
						ScanInfo.Mic_Delay_Cnt = 0; 
				} 
		}
		
		
		
		if(!KEY_IO)
		{
		     if(!ScanInfo.Key_En)
				 {
					 SysInfo.Sleep_Time = 30;
					 if(++ScanInfo.Key_Delay_Cnt > 3)
					 {
							ScanInfo.Key_Delay_Cnt = 0; 
							ScanInfo.Key_En = 1;
						  if(!ScanInfo.Usb_En && !OUTLOAD && !OUTSTART && !Dispinfo.Disp_Error_En)
							{
								if(Breath0_1Data)//有显示
								{
									if(OutInfo.Out_Gear)
									{
										OutInfo.Out_Gear = 0;
									}
									else
									{
										OutInfo.Out_Gear = 1;	
									}
							  }
								DISP_Gear;
							}
					 }
				 }
				 else
				 {
					 ScanInfo.Key_Delay_Cnt = 0;
				 }
		}
		else
		{
				if(ScanInfo.Key_En)
				{
				    SysInfo.Sleep_Time = 30;
						if(++ScanInfo.Key_Delay_Cnt > 3)
					  {
							ScanInfo.Key_Delay_Cnt = 0; 
							ScanInfo.Key_En = 0;
						}
				}
				else
				{
						ScanInfo.Key_Delay_Cnt = 0; 
				} 
		}
		
		
		


#if 1
     Get_Usb_Ad();
		 if(BatInfo.Usb_Ad_Volt > 500)
#else
		 if(!USB_IO)
#endif				 
		 {
				if(!ScanInfo.Usb_En)  
				{   
					  SysInfo.Sleep_Time = 30;
						if(++ScanInfo.Usb_Delay_Cnt > 10)
						{
				        ScanInfo.Usb_Delay_Cnt = 0; 
								ScanInfo.Usb_En = 1; 
								SET_USBIN;
								BatInfo.Usb_Disp_Full_Cnt = 0;
								BatInfo.Usb_Full_Flag = 0;
							  BatInfo.Usb_Full_Cnt = 0;
								BatInfo.Usb_Led_Twinkle_Cnt = 0;
								BatInfo.Ovp_En = 0;
								BatInfo.Usb_Full_Disp_Time = 1000;
								Disp_Usb_In;
						 }
				}
				else
				{
					ScanInfo.Usb_Delay_Cnt = 0;
				}
		}
		else
		{
		   if(ScanInfo.Usb_En)  
			 {
			   SysInfo.Sleep_Time = 30;
				 if(++ScanInfo.Usb_Delay_Cnt > 10)
				 {
							ScanInfo.Usb_Delay_Cnt = 0;
					    ScanInfo.Usb_En = 0;
							CLR_USBIN;
							BatInfo.Usb_Full_Flag = 0;
					    BatInfo.Usb_Full_Cnt = 0;
							BatInfo.Usb_Disp_Full_Cnt = 0;
							BatInfo.Bat_Charge_Up_Cnt = 0;
							BatInfo.Bat_Charge_Ic_Up_Cnt = 0;
							BatInfo.Bat_Charge_Error_Up_Cnt = 0; 
							if(!BatInfo.Ovp_En)
							{
								Disp_Usb_Out;
							}
							BatInfo.Ovp_En = 0;
				 }
			 }
			 else
			 {
					ScanInfo.Usb_Delay_Cnt = 0;
			 }
		}

}


