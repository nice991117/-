/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) Puya Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private define ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void APP_SystemClockConfig(void);

/**
  * @brief  Application Entry Function.
  * @param  None
  * @retval int
  */

uint16_t a[3]={0};
uint8_t ADC_CHA[]={0,2,3};
uint8_t tim_flag=0;
uint8_t tim_10msflag=0;

uint8_t First_Flag=0;


volatile   u8   Data_a                   __attribute__((at(0x200005F0)));
volatile   u8   Data_b                   __attribute__((at(0x200005F1)));
volatile   u8   Data_c                   __attribute__((at(0x200005F2)));
volatile   u8   Bat_Leve_Data            __attribute__((at(0x200005F3))); 
volatile   u8   Out_Leve_Data            __attribute__((at(0x200005F4))); 


u32 Data1_Verify;
u32 Data2_Verify;
u32 Data3_Verify;


void     Set_Data(void)
{
  Bat_Leve_Data = BatInfo.Bat_Leve;
	Out_Leve_Data = OutInfo.Out_Gear;
	Data_a = 0XAA;
  Data_b = 0XBB;
  Data_c = 0XCC;
}




void     Clr_Data(void)
{
  Data_a = 0X00;
  Data_b = 0X00;
  Data_c = 0X00;

}


u8     Deal_Data(void)
{
   if(Data_a == 0XAA&&Data_b == 0XBB&&Data_c == 0XCC)
   {  
			BatInfo.Bat_Leve = Bat_Leve_Data; 
		  OutInfo.Out_Gear = Out_Leve_Data;
	    return 1;
	 
	 }
	 else{return 0; }

}


u8   Test1;
u8   Test2;
u8   Test3;




void   Sys_Init(void)
{
     APP_SystemClockConfig();
  	 Gpio_Init();
		 adc_init();
	   timer14_init();
}


void delay_nus(uint16_t us)
{
	uint16_t i,j;
	for(j=0;j<us;j++)
	{
		for(i=0;i<32;i++)
		{
		__NOP();
		}
	}
}


int main(void)
{  
   //时钟初始化，设置系统时钟为24M
	 APP_SystemClockConfig();
	 LL_IWDG_ReloadCounter(IWDG);
	 OutInfo.Out_Mos_Interrup_Ctr_Flag = 0;
	 MOS_OFF;  
	 Vref12_Buf=(READ_REG(*((uint32_t *)(UID_BASE + 0x20U))));
	 BatInfo.test_value_1v2=((Vref12_Buf>>28)*1000)+(((Vref12_Buf>>24)&0x0f)*100)+(((Vref12_Buf>>20)&0x0f)*10)+((Vref12_Buf>>16)&0x0f);
	 if((BatInfo.test_value_1v2>1250)||(BatInfo.test_value_1v2<1150))
	 {
			BatInfo.test_value_1v2=1200;
	 }
	 if(Deal_Data())
	 {
	   Disp_Short;
	 }
	 else
	 {   
	 	  Disp_Power_Fast;//全屏亮三秒
		  OutInfo.Out_Gear = 0;
	 }
	 Lptim_Init();
	 Gpio_Init();
	 adc_init();
   iwdg_init();
	 timer14_init();
	 Power_Rest_Scan();
	 Power_Flag = 1;
	 Clr_Data();
   Display_Clear();
	 Drive_IC_Init();
	 while(1)
	 {	 
	     LL_IWDG_ReloadCounter(IWDG);
       Out_Deal();
	 	   Disp_Waring_Deal();
       if(SysInfo._1ms_Flag)
	 		 {
	 		    SysInfo._1ms_Flag = 0;
	 		 }
	 		 if(SysInfo._10ms_Flag)
       {
	 		   SysInfo._10ms_Flag = 0;
				 Disp_Deal();
				 Port_Scan();
				 Display_Data_Deal();
	 		 }
	 		 if(SysInfo._100ms_Flag)
       {
	 		   SysInfo._100ms_Flag = 0;
	 		   Get_Bat_Leve();
         Sleep();
	 		 }
	 }
}



	



/**
  * @brief  System clock configuration function
  * @param  None
  * @retval None
  */
static void APP_SystemClockConfig(void)
{
	
	//使能相关时钟
  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_SYSCFG);
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);
  LL_RCC_HSI_Enable();
  while(LL_RCC_HSI_IsReady() != 1)
  {
  }
  LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSISYS);
  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSISYS)
  {
  }
  LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_1);
	//初始化1ms的滴答计时器
  LL_Init1msTick(24000000);
	//开启滴答中断
	SET_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);
	//设置系统时间
  LL_SetSystemCoreClock(24000000);
}

/**
  * @brief  Error handling function
  * @param  None
  * @retval None
  */
void APP_ErrorHandler(void)
{
  /* Infinite loop */
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file：Pointer to the source file name
  * @param  line：assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User can add His own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
