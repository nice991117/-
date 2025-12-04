#ifndef _BATERRY_H
#define _BATERRY_H

typedef  struct
{
  
	 u16   Bat_Volt;
	 u16 adc_value;
   u16 test_value_1v2;
   u8    Bat_Low_Lock;
	 u8    Bat_Leve;
   u8    Bat_Leve_Last; 
	 u8    Bat_Leve_Cnt;
   u32   Bat_Leve_Data;	
	 u8    Bat_Leve_Delay_Cnt;
   u16   Bat_Charge_Up_Cnt;
	 u16   Bat_Charge_Ic_Up_Cnt;
   u16   Bat_Charge_Error_Up_Cnt;
	
	 u32   Bat_Out_Smok_Time;   
	 u32   Bat_Out_Smok_Max_Time;
	 u32   Bat_Out_Smok_Max_Last_Time;
	 u8    Bat_Down_En;
	
	 u8    Percent_Level;
	 u8    Percent_Level_Buff;
	 u8    Oil_Leve;
	
	 u8    Ovp_En;
	 u8    OvpOn_Cnt;
	 u8    OvpOff_Cnt;
	 u16   Usb_Ad_Volt;

	 u8    Usb_Full_Flag;
	 u8    Usb_Full_Cnt;
	 u16   Usb_Full_Disp_Time;
	 u8    Usb_Led_Twinkle_Cnt;
	 u16   Usb_Disp_Long_Cnt;
	 
	 u16   Usb_Disp_Full_Cnt;
	 
	 u8    Bat_Leve_Paoma;
	 
	 u8    Usb_Chrg_Flag;
	 u8    No_Bat_Chrg_Flag;
	 u8    No_Bat_Chrg_Time;
	 u8    No_Bat_Chrg_Cnt;
	 
}BatInfoTypedef;


extern BatInfoTypedef   BatInfo;

extern volatile uint32_t Vref12_Buf;

#define BAT_LEVE_0  3200
#define BAT_LEVE_1  3400
#define BAT_LEVE_2  3600
#define BAT_LEVE_3  3800
#define BAT_LEVE_4  4000
#define BAT_LEVE_5  4120


#define USB_BAT_LEVE_0  3300
#define USB_BAT_LEVE_1  3450
#define USB_BAT_LEVE_2  3650
#define USB_BAT_LEVE_3  3850
#define USB_BAT_LEVE_4  4050
#define USB_BAT_LEVE_5  4120


void          BatVoltage(void);
void          Get_Gear_Leve_Map(void);
void          Get_Bat_Leve_Map(void);
void          Get_Bat_Leve(void);
void          Smok_Start_Bat_Leve_Deal(void);
void  			  Get_Power_Rest_BatLeve(void);
void          Get_Puff_Map(void);
void          Get_Oil_Leve_Map(void);
extern const  u16 _t_list_digit_list_d1[];

#endif



