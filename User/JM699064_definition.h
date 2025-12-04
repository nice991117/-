
/**
  ******************************************************************************
  * @file    JM699064_Definition.h
  * @version V1.0.1
  * @date    XX-XX-XXXX
  * @brief   JM699064 LED驱动芯片寄存器定义及模式配置（修正宏编号）
  ******************************************************************************
  ******************************************************************************
  */

#ifndef __JM699064_DEFINITION_H
#define __JM699064_DEFINITION_H

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup JM699064_Driver
  * @{
  */

/** @addtogroup JM699064_Register_Definition
  * @{
  */

/* 寄存器表定义 */
extern uint8_t display_registers[8];

/** @brief JM699064寄存器别名定义 */
#define Write_Command       display_registers[0]  
#define Start_Address       display_registers[1]
#define Rigisters_Number    display_registers[2]
#define First_Rigister      display_registers[3]
#define Second_Register     display_registers[4]
#define R_gain              display_registers[5]   //R电流增益
#define G_gain              display_registers[6]   //G电流增益
#define B_gain              display_registers[7]   //B电流增益

/** @} */ /* JM699064_Register_Definition */


/** @addtogroup JM699064_Mode_Configuration
  * @{
  */

/** @defgroup JM699064_NonRGB_Mode 非RGB模式配置
  * @{
  */

/** @defgroup JM699064_Frequency 非RGB模式PWM频率配置
  * @{
  */
/* 3.3KHz频率配置 - 扫描行数1-9（宏编号00-08）*/
#define NO_RGB00            0x00U  /* 非RGB, 3.3KHz, 扫描行数1 */
#define NO_RGB01            0x01U  /* 非RGB, 3.3KHz, 扫描行数2 */
#define NO_RGB02            0x02U  /* 非RGB, 3.3KHz, 扫描行数3 */
#define NO_RGB03            0x03U  /* 非RGB, 3.3KHz, 扫描行数4 */
#define NO_RGB04            0x04U  /* 非RGB, 3.3KHz, 扫描行数5 */
#define NO_RGB05            0x05U  /* 非RGB, 3.3KHz, 扫描行数6 */
#define NO_RGB06            0x06U  /* 非RGB, 3.3KHz, 扫描行数7 */
#define NO_RGB07            0x07U  /* 非RGB, 3.3KHz, 扫描行数8 */
#define NO_RGB08            0x08U  /* 非RGB, 3.3KHz, 扫描行数9 */

/* 6.2KHz频率配置 - 扫描行数1-9（宏编号10-18）*/
#define NO_RGB10            0x20U  /* 非RGB, 6.2KHz, 扫描行数1 */
#define NO_RGB11            0x21U  /* 非RGB, 6.2KHz, 扫描行数2 */
#define NO_RGB12            0x22U  /* 非RGB, 6.2KHz, 扫描行数3 */
#define NO_RGB13            0x23U  /* 非RGB, 6.2KHz, 扫描行数4 */
#define NO_RGB14            0x24U  /* 非RGB, 6.2KHz, 扫描行数5 */
#define NO_RGB15            0x25U  /* 非RGB, 6.2KHz, 扫描行数6 */
#define NO_RGB16            0x26U  /* 非RGB, 6.2KHz, 扫描行数7 */
#define NO_RGB17            0x27U  /* 非RGB, 6.2KHz, 扫描行数8 */
#define NO_RGB18            0x28U  /* 非RGB, 6.2KHz, 扫描行数9 */

/* 11.4KHz频率配置 - 扫描行数1-9（宏编号20-28）*/
#define NO_RGB20            0x40U  /* 非RGB, 11.4KHz, 扫描行数1 */
#define NO_RGB21            0x41U  /* 非RGB, 11.4KHz, 扫描行数2 */
#define NO_RGB22            0x42U  /* 非RGB, 11.4KHz, 扫描行数3 */
#define NO_RGB23            0x43U  /* 非RGB, 11.4KHz, 扫描行数4 */
#define NO_RGB24            0x44U  /* 非RGB, 11.4KHz, 扫描行数5 */
#define NO_RGB25            0x45U  /* 非RGB, 11.4KHz, 扫描行数6 */
#define NO_RGB26            0x46U  /* 非RGB, 11.4KHz, 扫描行数7 */
#define NO_RGB27            0x47U  /* 非RGB, 11.4KHz, 扫描行数8 */
#define NO_RGB28            0x48U  /* 非RGB, 11.4KHz, 扫描行数9 */

/* 19.3KHz频率配置 - 扫描行数1-9（宏编号30-38）*/
#define NO_RGB30            0x60U  /* 非RGB, 19.3KHz, 扫描行数1 */
#define NO_RGB31            0x61U  /* 非RGB, 19.3KHz, 扫描行数2 */
#define NO_RGB32            0x62U  /* 非RGB, 19.3KHz, 扫描行数3 */
#define NO_RGB33            0x63U  /* 非RGB, 19.3KHz, 扫描行数4 */
#define NO_RGB34            0x64U  /* 非RGB, 19.3KHz, 扫描行数5 */
#define NO_RGB35            0x65U  /* 非RGB, 19.3KHz, 扫描行数6 */
#define NO_RGB36            0x66U  /* 非RGB, 19.3KHz, 扫描行数7 */
#define NO_RGB37            0x67U  /* 非RGB, 19.3KHz, 扫描行数8 */
#define NO_RGB38            0x68U  /* 非RGB, 19.3KHz, 扫描行数9 */

/** @} */ /* JM699064_Frequency */


/** @defgroup JM699064_Operation_Mode 工作模式配置
  * @{
  */
/* 待机模式配置（编号保持不变，非频率相关）*/
#define Standby             0xA5U  /* 待机模式, REXT内置, 直接更新, 关闭错相 */
#define Normal_Mode         0xF5U  /* 正常工作, REXT内置, 直接更新, 关闭错相 */

/* 内置/外置电阻模式配置（编号保持不变，非频率相关）*/
#define in_update_no        0xF0U  /* 正常工作, 内置电阻, 直接更新, 关闭错相 */
#define in_update_sync      0xF2U  /* 正常工作, 内置电阻, 同步更新, 关闭错相 */
#define in_update_no_phase  0xF1U  /* 正常工作, 内置电阻, 直接更新, 开启错相 */
#define in_update_sync_phase 0xF3U  /* 正常工作, 内置电阻, 同步更新, 开启错相 */

#define ext_update_no       0xF4U  /* 正常工作, 外置电阻, 直接更新, 关闭错相 */
#define ext_update_sync     0xF6U  /* 正常工作, 外置电阻, 同步更新, 关闭错相 */
#define ext_update_no_phase 0xF5U  /* 正常工作, 外置电阻, 直接更新, 开启错相 */
#define ext_update_sync_phase 0xF7U  /* 正常工作, 外置电阻, 同步更新, 开启错相 */
/** @} */ /* JM699064_Operation_Mode */

/** @} */ /* JM699064_NonRGB_Mode */


/** @addtogroup JM699064_RGB_Mode RGB模式配置
  * @{
  */

/** @defgroup JM699064_RGB_Frequency RGB模式PWM频率配置
  * @{
  */
/* 3.3KHz频率配置 - 扫描行数1-9（宏编号00-08）*/
#define RGB00               0x80U  /* RGB, 3.3KHz, 扫描行数1 */
#define RGB01               0x81U  /* RGB, 3.3KHz, 扫描行数2 */
#define RGB02               0x82U  /* RGB, 3.3KHz, 扫描行数3 */
#define RGB03               0x83U  /* RGB, 3.3KHz, 扫描行数4 */
#define RGB04               0x84U  /* RGB, 3.3KHz, 扫描行数5 */
#define RGB05               0x85U  /* RGB, 3.3KHz, 扫描行数6 */
#define RGB06               0x86U  /* RGB, 3.3KHz, 扫描行数7 */
#define RGB07               0x87U  /* RGB, 3.3KHz, 扫描行数8 */
#define RGB08               0x88U  /* RGB, 3.3KHz, 扫描行数9 */

/* 6.2KHz频率配置 - 扫描行数1-9（宏编号10-18）*/
#define RGB10               0xA0U  /* RGB, 6.2KHz, 扫描行数1 */
#define RGB11               0xA1U  /* RGB, 6.2KHz, 扫描行数2 */
#define RGB12               0xA2U  /* RGB, 6.2KHz, 扫描行数3 */
#define RGB13               0xA3U  /* RGB, 6.2KHz, 扫描行数4 */
#define RGB14               0xA4U  /* RGB, 6.2KHz, 扫描行数5 */
#define RGB15               0xA5U  /* RGB, 6.2KHz, 扫描行数6 */
#define RGB16               0xA6U  /* RGB, 6.2KHz, 扫描行数7 */
#define RGB17               0xA7U  /* RGB, 6.2KHz, 扫描行数8 */
#define RGB18               0xA8U  /* RGB, 6.2KHz, 扫描行数9 */

/* 11.4KHz频率配置 - 扫描行数1-9（宏编号20-28）*/
#define RGB20               0xC0U  /* RGB, 11.4KHz, 扫描行数1 */
#define RGB21               0xC1U  /* RGB, 11.4KHz, 扫描行数2 */
#define RGB22               0xC2U  /* RGB, 11.4KHz, 扫描行数3 */
#define RGB23               0xC3U  /* RGB, 11.4KHz, 扫描行数4 */
#define RGB24               0xC4U  /* RGB, 11.4KHz, 扫描行数5 */
#define RGB25               0xC5U  /* RGB, 11.4KHz, 扫描行数6 */
#define RGB26               0xC6U  /* RGB, 11.4KHz, 扫描行数7 */
#define RGB27               0xC7U  /* RGB, 11.4KHz, 扫描行数8 */
#define RGB28               0xC8U  /* RGB, 11.4KHz, 扫描行数9 */

/* 19.3KHz频率配置 - 扫描行数1-9（宏编号30-38）*/
#define RGB30               0xE0U  /* RGB, 19.3KHz, 扫描行数1 */
#define RGB31               0xE1U  /* RGB, 19.3KHz, 扫描行数2 */
#define RGB32               0xE2U  /* RGB, 19.3KHz, 扫描行数3 */
#define RGB33               0xE3U  /* RGB, 19.3KHz, 扫描行数4 */
#define RGB34               0xE4U  /* RGB, 19.3KHz, 扫描行数5 */
#define RGB35               0xE5U  /* RGB, 19.3KHz, 扫描行数6 */
#define RGB36               0xE6U  /* RGB, 19.3KHz, 扫描行数7 */
#define RGB37               0xE7U  /* RGB, 19.3KHz, 扫描行数8 */
#define RGB38               0xE8U  /* RGB, 19.3KHz, 扫描行数9 */
/** @} */ /* JM699064_RGB_Frequency */

/** @} */ /* JM699064_RGB_Mode */


/** @addtogroup JM699064_Register_Init 寄存器初始化
  * @{
  */

/**
  * @brief  初始化JM699064寄存器配置
  * @param  config 寄存器配置数组指针
  * @retval None
  */
static inline void Init_Registers(uint8_t *config) 
{
//    config[0] = 0xAAU;
//    config[1] = 0x00U;
//    config[2] = 0x04U;
//    config[3] = 0x08U;
//    config[4] = 0xA5U;
//    config[5] = 0x3FU;
//    config[6] = 0x00U;
//    config[7] = 0x00U;
	
		config[0] = 0xAAU;
    config[1] = 0x00U;
    config[2] = 0x04U;
    config[3] = 0x08U;
    config[4] = 0x03U;
    config[5] = 0x3FU;
    config[6] = 0x3FU;
    config[7] = 0x3FU;
	
}

/** @} */ /* JM699064_Register_Init */

/** @} */ /* JM699064_Driver */

#ifdef __cplusplus
}
#endif

#endif /* __JM699064_DEFINITION_H */

