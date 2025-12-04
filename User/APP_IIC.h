#ifndef __APP_IIC_H__
#define __APP_IIC_H__

#define JM699064_EN  1




#define slave_addr  0x78//写数据时的从机地址//cs1=cs2=0
#define slave_addr1 0x79//读数据时的从机地址


extern void NOPPP(void);

 
 
 

 
extern void iic_stop(void);
extern void iic_start(void);

 

void AiP33A06_writecmd(uint8_t dat);

void Drive_IC_WriteByte(uint8_t dat);
void write_data(unsigned char addr,unsigned char pwm);
void Drive_IC_Init(void);
void Display_Clear(void);
void Display_Data_Deal(void);
extern u8 Disp_config[152]; 
 
extern u8 BreathStopEn;

extern u8 Breath0En;
extern u8 Breath0Lm;
extern u8 Breath0_1Data ;
 
extern u8 Breath1En;
extern u8 Breath1Lm;
extern u8 Breath1_1Data ;
extern u8 Breath1_2Data ;
extern u8 Breath1_3Data ;
extern u8 Breath1_4Data ;
extern u8 Breath1_5Data ;
extern u8 Breath1_6Data ;
extern u8 Breath1_7Data ;
extern u8 Breath1_8Data ;
extern u8 Breath1_9Data ;
extern u8 Breath1_10Data;
  
extern u8 Breath2En;
extern u8 Breath2Lm;
extern u8 Breath2_1Data ;
extern u8 Breath2_2Data ;
extern u8 Breath2_3Data ;
extern u8 Breath2_4Data ;
extern u8 Breath2_5Data ;
extern u8 Breath2_6Data ;
extern u8 Breath2_7Data ;
extern u8 Breath2_8Data ;
extern u8 Breath2_9Data ;
extern u8 Breath2_10Data; 
 
extern u8 Breath3En;
extern u8 Breath3Lm;
extern u8 Breath3_1Data ;
extern u8 Breath3_2Data ;
extern u8 Breath3_3Data ;
extern u8 Breath3_4Data ;
extern u8 Breath3_5Data ;
extern u8 Breath3_6Data ;
extern u8 Breath3_7Data ;
extern u8 Breath3_8Data ;
extern u8 Breath3_9Data ;
extern u8 Breath3_10Data;
 
extern u8 Breath4En;
extern u8 Breath4Lm;
extern u8 Breath4_1Data ;
 
extern u8 Breath5En;
extern u8 Breath5Lm;
extern u8 Breath5_1Data ;
 
extern u8 Breath6En;
extern u8 Breath6Lm;
extern u8 Breath6_1Data ;
 
extern u8 Breath7En;
extern u8 Breath7Lm;
extern u8 Breath7_1Data ;




void Max_All_Data(void);
void Min_All_Data(void);










#endif





