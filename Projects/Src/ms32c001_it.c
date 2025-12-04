/**
  ******************************************************************************
  * @file    ms32c001_it.c
  * @author  MCU Application Team
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 MS Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by MS under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * @attention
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
#include "ms32c001_it.h"

/* Private includes ----------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private user code ---------------------------------------------------------*/
/* External variables --------------------------------------------------------*/

/******************************************************************************/
/*           Cortex-M0+ Processor Interruption and Exception Handlers         */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  while (1)
  {
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{         
	

	
}
void EXTI0_1_IRQHandler(void)
{
  /* Handle EXTI interrupt request */
  if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_0))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_0);
		Wake_Interrupt_Flag = 1;
  }
	if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_1))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_1);
		Wake_Interrupt_Flag = 1;
  }
}
void EXTI2_3_IRQHandler(void)
{
  /* Handle EXTI interrupt request */
  if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_2))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_2);
		Wake_Interrupt_Flag = 1;
  }
	if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_3))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_3);
  }
}
void EXTI4_15_IRQHandler(void)
{
  /* Handle EXTI interrupt request */
  if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_4))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_4);
  }
	if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_5))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_5);
		Wake_Interrupt_Flag = 1;
  }
	if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_6))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_6);
		Wake_Interrupt_Flag = 1;
  }
	if(LL_EXTI_IsActiveFlag(LL_EXTI_LINE_7))
  {
    LL_EXTI_ClearFlag(LL_EXTI_LINE_7);
  }
}



u8    Disp_Event;

void TIM14_IRQHandler(void)
{
	if((LL_TIM_ReadReg(TIM14,SR) & LL_TIM_SR_UIF) == 1 && LL_TIM_IsEnabledIT_UPDATE(TIM14))
  {
    LL_TIM_ClearFlag_UPDATE(TIM14);
		if(SysInfo.Time_100us < 1){SysInfo.Time_100us++;}
		else
		{	
		   SysInfo.Time_100us = 1;
			 if(OutInfo.Out_Mos_Interrup_Ctr_Flag)
			 {
					if(OutInfo.Out_Pwm_Cycle < DUTY_MAX_VOLT){OutInfo.Out_Pwm_Cycle++;}
					else{OutInfo.Out_Pwm_Cycle  = 0;}
					if(OutInfo.Out_Pwm_Cycle <= OutInfo.Out_Pwm_Duty)
					{
						MOS_ON;
						BatInfo.Bat_Out_Smok_Time++;
						if(OutInfo.Int_Mos_Cnt<10)
						{
							OutInfo.Int_Mos_Cnt++;
						}
					}
					else
					{
						MOS_OFF;
						OutInfo.Int_Mos_Cnt = 0;
					}
					if(OutInfo.Out_Pwm_Cycle == 12)
					OutInfo.Out_Duty_Main_Deal_Flag = 1;
				}
			  if(SysInfo.Time_1ms < 10){SysInfo.Time_1ms++;}
			  else
			  {
					 SysInfo.Time_1ms = 1;
					 SysInfo._1ms_Flag = 1;
					 if(SysInfo.Time_10ms < 10){SysInfo.Time_10ms++;}
					 else
					 {
						  SysInfo.Time_10ms = 1;
							SysInfo._10ms_Flag = 1;
							if(SysInfo.Time_100ms < 10){SysInfo.Time_100ms++;}
							else
							{
								SysInfo.Time_100ms = 1;
								SysInfo._100ms_Flag = 1;
								if(OUTLOAD)
								{
									if(OutInfo.Smok_Time){OutInfo.Smok_Time--;}
								}
								if(SysInfo.Sleep_Time){SysInfo.Sleep_Time--;}
							}
						} 
					}
			}
			
  }
}


void LPTIM1_IRQHandler(void)
{
		if((LL_LPTIM_IsActiveFlag_ARRM(LPTIM) == 1) && (LL_LPTIM_IsEnabledIT_ARRM(LPTIM) == 1))
		{
			/* Clear autoreload match flag */
			LL_LPTIM_ClearFLAG_ARRM(LPTIM);
		}
}

//100us

void TIM1_BRK_UP_TRG_COM_IRQHandler(void)
{
	if((LL_TIM_ReadReg(TIM1,SR) & LL_TIM_SR_UIF) == 1 && LL_TIM_IsEnabledIT_UPDATE(TIM1))
  {
    LL_TIM_ClearFlag_UPDATE(TIM1);
  }
}
