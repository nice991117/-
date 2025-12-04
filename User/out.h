#ifndef _OUT_H
#define _OUT_H




#define      DUTY_MAX_VOLT              200
#define      DUTY_MIN_VOLT              20

extern uint8_t  Gear_Leve;

extern uint8_t  R3ms;

#define     OUT_RMS_EN                  0
extern uint16_t  Oil_Time;
extern uint16_t  Oil_Max_Time;

typedef  struct
{
	u8   Preath_Mode;
  u8   Out_Mos_Interrup_Ctr_Flag;
	u8   Out_Ch_Sel;//输出通道选择
	u8   Out_Ch_Cnt;
	u16  Out_Pwm_Duty_Temp;
	u8   Out_Pwm_Duty;
	u8   Out2_Pwm_Duty;
	u8   Out_Pwm_Cycle;
	u8   No_Heat_Flag;
	u8   No_Heat_Cnt;
	u8   Out_Duty_Main_Deal_Flag;
	u8   Out_Duty_Err_Flag;
  u8   Bat_Low_Cnt;
	u16  Out_Adc_Volt;
	u16  Out_Adc_Volt1;
	u16  Out_Volt;
  u16  Short_Volt;
	u8   Smok_Time;
	u16  Set_Out_Volt;
	u16  Set_Out2_Volt;
	u32  Oil_Data_Map;
	u8   Out_Gear;
	u16  Puff_Cnt;
	u8   Int_Mos_Cnt;
	u8   Int_Mos2_Cnt;
}OutInfoTypedef;



extern  OutInfoTypedef    OutInfo;
void    Get_Oil_Map(void);
void    Out_Deal(void);
void    Short(void);
void    Interrup_Ctr_Mos_Deal(void);
void   OutOffDeal(void);

#endif


