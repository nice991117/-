#ifndef _DISP_H
#define _DISP_H


#define c_bit_0		0x01ul
#define c_bit_1		0x02ul
#define c_bit_2		0x04ul
#define c_bit_3		0x08ul
#define c_bit_4		0x10ul
#define c_bit_5		0x20ul
#define c_bit_6		0x40ul
#define c_bit_7		0x80ul
#define c_bit_8		0x100ul
#define c_bit_9		0x200ul
#define c_bit_10	0x400ul
#define c_bit_11	0x800ul
#define c_bit_12	0x1000ul
#define c_bit_13	0x2000ul
#define c_bit_14	0x4000ul
#define c_bit_15	0x8000ul
#define c_bit_16	0x10000ul
#define c_bit_17	0x20000ul
#define c_bit_18	0x40000ul
#define c_bit_19	0x80000ul
#define c_bit_20	0x100000ul
#define c_bit_21	0x200000ul
#define c_bit_22	0x400000ul
#define c_bit_23	0x800000ul
#define c_bit_24	0x1000000ul
#define c_bit_25	0x2000000ul
#define c_bit_26	0x4000000ul
#define c_bit_27	0x8000000ul
#define c_bit_28	0x10000000ul
#define c_bit_29	0x20000000ul
#define c_bit_30	0x40000000ul
#define c_bit_31	0x80000000ul

//-------------------------- 运行事件枚举 -----------------------------------------
#if 1
typedef enum{
    Idle=0,         //空闲
		POWER_FAST,
    POWER_REST,
    BAT_OIL_DISP,
    BAT_LOW_DISP,
    HEAT_HIGH_DISP,
    HEAT_LOW_DISP,
    SMOK_OVER_DISP,
    OUT_GEAR_DISP,
    POWER_ON_DISP,
    POWER_OFF_DISP,
    SMOK_STOP_DISP,
    PREHEAT_STOP_DISP,
    USB_IN_DISP,
    USB_OUT_DISP,
    USB_OVP_DISP,
    USB_FULL_DISP,
    HEAT_IN_DISP,
    HEAT_OUT_DISP,
    SMOKE_DISP,
    PREHEAT_DISP,
		GEAR_DISP,
		
		
}EmRunEvent;
#endif




typedef   struct 
{
	u8    Disp_EN;
	u8    Disp_offset;
  u8    sys_led_display_isr_cnt;
	
	u32   Disp_Data;
	
  u16   Disp_Data0;
	u16   Disp_Data1;
	u16   Disp_Data2;
	u16   Disp_Data3;
	
	
	u16   Breath_Step;

	u8    Disp_Task;
	u8    Disp_Num;
	u16   Disp_Time;
	u16   Disp_Low_Time;
	u16   Disp_High_Time;
	
	u8    Disp_Warning_En;  //亮灯警告使能
	u8    Disp_Error_En;    //显示报警使能
	
	u8    Breath_En;
	u8    Breath_Count;
	u8    Breath_Cycle;
	u8    Breath_Duty;
	u8    Breath_LM;
	u8    Breath_Num;
	
	u16   Disp_Bat_Data;
	u16   Disp_Gear_Data;
	u16   Disp_Oil_Data;
	u8    RGB_Cnt;
	
	u8    Disp_Level;
	
}Dispinfotypedef;




enum
{
  _0Yard = 0,
	_1Yard,
  _Other_Yard,

};

#define BREATH_CYCLE_MAX_VOLT         70


extern const u16 Disp_Level_List[];

extern Dispinfotypedef    Dispinfo;

void   Disp_Test(void);

void   Set_Disp_Num(u8 num,u16 low,u16 high);
void   Disp_Drive(void);
void   Disp_Deal(void);

void   Clr_Led(void);
void   Disp_Waring_Deal(void);

void   Disp_Data_Set(void);
void   Get_Bat_Disp_Data(void);


//全亮
#define     DISP_ALL                   0XFFFFFFFFul

//Disp_Data0


//小数点
#define     DISP_POINT_MASK            0X4000ul
// 
#define     DISP_V_MASK                0X8000ul 

#define     DISP_1_8V_MASK             0xFF86ul

//Disp_Data1
//100
#define     DISP_100_MASK              0XDFBF
//电量
#define     DISP_BAT_MASK              0X8000ul 

//Disp_Data2
//外框
#define     DISP_BEZEL_MASK            0x0003ul
//LOGO
#define     DISP_LOGO_MASKE            0x0004ul

#define     DISP_STAR1_MASKE           0x0008ul
#define     DISP_STAR2_MASKE           0x0018ul
#define     DISP_STAR3_MASKE           0x0038ul
#define     DISP_STAR4_MASKE           0x0078ul

////百分号
//#define     DISP_PER_MASK              0X4000ul

//上电 
#define    Disp_Power_Fast         { Dispinfo.Disp_Task = POWER_FAST;          Dispinfo.Disp_Warning_En = 1;    OutOffDeal();}
//上电  
#define    Disp_Power_Rest         { Dispinfo.Disp_Task = POWER_REST;          Dispinfo.Disp_Warning_En = 1;    OutOffDeal();}
//低电
#define    Disp_Bat_Low            { Dispinfo.Disp_Task = BAT_LOW_DISP;        Dispinfo.Disp_Warning_En = 1;    OutOffDeal();BatInfo.Bat_Leve = 0;BatInfo.Bat_Out_Smok_Time = 0;}  
//空载
#define    Disp_No_Heat            { Dispinfo.Disp_Task = HEAT_HIGH_DISP;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal(); }

//短路
#define    Disp_Short              { Dispinfo.Disp_Task = HEAT_LOW_DISP;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}  
//超时
#define    Disp_SmokOver           { Dispinfo.Disp_Task = SMOK_OVER_DISP;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//OVP保护
#define    Disp_Ovp_EN             { Dispinfo.Disp_Task = USB_OVP_DISP;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//USB拔出
#define    Disp_Usb_Out            { Dispinfo.Disp_Task = USB_OUT_DISP;        Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//USB接入
#define    Disp_Usb_In             { Dispinfo.Disp_Task = USB_IN_DISP;          Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//负载拔出
#define    Disp_Heat_Out            { Dispinfo.Disp_Task = HEAT_OUT_DISP;        Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//负载接入
#define    Disp_Heat_In             { Dispinfo.Disp_Task = HEAT_IN_DISP;         Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    

//显示
#define    Disp_Bat                 { Dispinfo.Disp_Task = BAT_OIL_DISP;         Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}    



//吸烟结束
#define    Disp_Smok_Stop          { Dispinfo.Disp_Task = SMOK_STOP_DISP;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   

#define    Disp_Preheat_Stop       { Dispinfo.Disp_Task = PREHEAT_STOP_DISP;   Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   

#define    Disp_Power_On           { Dispinfo.Disp_Task = POWER_ON_DISP;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}   
//
#define    Disp_Power_Off          { Dispinfo.Disp_Task = POWER_OFF_DISP;      Dispinfo.Disp_Warning_En = 1;   OutOffDeal();}  

#define    Disp_Usb_Full           { Dispinfo.Disp_Task = USB_FULL_DISP;       Dispinfo.Disp_Warning_En = 1;   OutOffDeal();} 
	
#define    DISP_Gear                {  Dispinfo.Disp_Task = GEAR_DISP;          Dispinfo.Disp_Warning_En = 1;    OutOffDeal();}

#define    Disp_StartSmoke          { Dispinfo.Disp_Task = SMOKE_DISP;         Dispinfo.Disp_Warning_En = 1;    } 
																																				     
#define    Disp_PreheatSmoke        { Dispinfo.Disp_Task = PREHEAT_DISP;       Dispinfo.Disp_Warning_En = 1;    } 






#endif




