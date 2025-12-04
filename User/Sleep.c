#include "main.h"


u8 Sleep_Error;
u8 Wake_Interrupt_Flag;//中断唤醒标志

void   Sleep_Gpio(void)
{
     LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_ALL);//开启  GPIO ABC全部时钟
	//	  烧录口 PA2  PB6    PA2_H  PB6 不要配置   听说这吊毛默认自带上下拉  这里不能上拉 要出问题 那边有下拉
 
	   //PC0
	   LL_GPIO_ResetOutputPin(GPIOC,LL_GPIO_PIN_0);             
	   LL_GPIO_SetPinMode(GPIOC,LL_GPIO_PIN_0,LL_GPIO_MODE_INPUT);
		 LL_GPIO_SetPinPull(GPIOC,LL_GPIO_PIN_0,LL_GPIO_PULL_UP);

	
	  //PC1
  	 LL_GPIO_ResetOutputPin(GPIOC,LL_GPIO_PIN_1);             
  	 LL_GPIO_SetPinMode(GPIOC,LL_GPIO_PIN_1,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOC,LL_GPIO_PIN_1,LL_GPIO_PULL_NO);
		 
		 
     //PB7
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_7);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_7,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_7,LL_GPIO_PULL_NO);
		 
		 
		 //PB6 SWD
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_6);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_6,LL_GPIO_MODE_INPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_6,LL_GPIO_PULL_NO);


     //  PB5	
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_5);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_5,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_5,LL_GPIO_PULL_NO);
		 
     //PB4
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_4);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_4,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_4,LL_GPIO_PULL_NO);

		 //PB3
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_3);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_3,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_3,LL_GPIO_PULL_NO);
		 
		 //PB2
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_2);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_2,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_2,LL_GPIO_PULL_NO);

		 //PB1
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_1);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_1,LL_GPIO_MODE_ANALOG);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_1,LL_GPIO_PULL_NO);
		 
		 //PB0
		 LL_GPIO_ResetOutputPin(GPIOB,LL_GPIO_PIN_0);
     LL_GPIO_SetPinMode(GPIOB,LL_GPIO_PIN_0,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOB,LL_GPIO_PIN_0,LL_GPIO_PULL_NO);

			
     //PA7
		 LL_GPIO_SetOutputPin(GPIOA,LL_GPIO_PIN_7);
     LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_7,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_7,LL_GPIO_PULL_NO);
		 LL_GPIO_SetPinOutputType(GPIOA,LL_GPIO_PIN_7,LL_GPIO_OUTPUT_OPENDRAIN);
		 LL_GPIO_SetPinSpeed(GPIOA,LL_GPIO_PIN_7,LL_GPIO_SPEED_FREQ_VERY_HIGH);
		 
     //PA6   屏控制脚
		 LL_GPIO_SetOutputPin(GPIOA,LL_GPIO_PIN_6);
     LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_6,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_6,LL_GPIO_PULL_NO);
		 
		 //PA5
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_5);
     LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_5,LL_GPIO_MODE_INPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_5,LL_GPIO_PULL_DOWN);
		 
		 //PA4
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_4);
     LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_4,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_4,LL_GPIO_PULL_NO);
		 
		 //PA3
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_3);
     LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_3,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_3,LL_GPIO_PULL_NO);
		 
		 //PA2 SCL
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_2);
     LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_2,LL_GPIO_MODE_INPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_2,LL_GPIO_PULL_NO);
		 
		 //PA1
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_1);    
  	 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_1,LL_GPIO_MODE_INPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_1,LL_GPIO_PULL_UP);

		 
		 //PA0
		 LL_GPIO_ResetOutputPin(GPIOA,LL_GPIO_PIN_0);       
		 LL_GPIO_SetPinMode(GPIOA,LL_GPIO_PIN_0,LL_GPIO_MODE_OUTPUT);
		 LL_GPIO_SetPinPull(GPIOA,LL_GPIO_PIN_0,LL_GPIO_PULL_NO);
		 
		//C0 A1 A5 A2 B6
		
		LL_EXTI_InitTypeDef EXTI0_InitStruct={0};
		//双沿降沿触发
		EXTI0_InitStruct.Line = LL_EXTI_LINE_0;//
		EXTI0_InitStruct.LineCommand = ENABLE;
		EXTI0_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
		EXTI0_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
		LL_EXTI_Init(&EXTI0_InitStruct);
		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTC,LL_EXTI_CONFIG_LINE0);
		
		LL_EXTI_InitTypeDef EXTI1_InitStruct={0};
		//双沿降沿触发
		EXTI1_InitStruct.Line = LL_EXTI_LINE_1;//
		EXTI1_InitStruct.LineCommand = ENABLE;
		EXTI1_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
		EXTI1_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
		LL_EXTI_Init(&EXTI1_InitStruct);
		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTA,LL_EXTI_CONFIG_LINE1);
		
		
		LL_EXTI_InitTypeDef EXTI2_InitStruct={0};
		//双沿降沿触发
		EXTI2_InitStruct.Line = LL_EXTI_LINE_2;//
		EXTI2_InitStruct.LineCommand = ENABLE;
		EXTI2_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
		EXTI2_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
		LL_EXTI_Init(&EXTI2_InitStruct);
		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTA,LL_EXTI_CONFIG_LINE2);
		
		
//		LL_EXTI_InitTypeDef EXTI3_InitStruct={0};
//		//双沿降沿触发
//		EXTI3_InitStruct.Line = LL_EXTI_LINE_3;//
//		EXTI3_InitStruct.LineCommand = ENABLE;
//		EXTI3_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
//		EXTI3_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
//		LL_EXTI_Init(&EXTI3_InitStruct);
//		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTB,LL_EXTI_CONFIG_LINE3);

		
//		LL_EXTI_InitTypeDef EXTI4_InitStruct={0};
//		//双沿降沿触发
//		EXTI4_InitStruct.Line = LL_EXTI_LINE_4;//
//		EXTI4_InitStruct.LineCommand = ENABLE;
//		EXTI4_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
//		EXTI4_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
//		LL_EXTI_Init(&EXTI4_InitStruct);
//		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTB,LL_EXTI_CONFIG_LINE4);
		
		
		LL_EXTI_InitTypeDef EXTI5_InitStruct={0};
		//双沿降沿触发
		EXTI5_InitStruct.Line = LL_EXTI_LINE_5;//
		EXTI5_InitStruct.LineCommand = ENABLE;
		EXTI5_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
		EXTI5_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
		LL_EXTI_Init(&EXTI5_InitStruct);
		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTA,LL_EXTI_CONFIG_LINE5);
		
		
		LL_EXTI_InitTypeDef EXTI6_InitStruct={0};
		//双沿降沿触发
		EXTI6_InitStruct.Line = LL_EXTI_LINE_6;//
		EXTI6_InitStruct.LineCommand = ENABLE;
		EXTI6_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
		EXTI6_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
		LL_EXTI_Init(&EXTI6_InitStruct);
		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTB,LL_EXTI_CONFIG_LINE6);
		
		
//		LL_EXTI_InitTypeDef EXTI7_InitStruct={0};
//		//双沿降沿触发
//		EXTI7_InitStruct.Line = LL_EXTI_LINE_7;//
//		EXTI7_InitStruct.LineCommand = ENABLE;
//		EXTI7_InitStruct.Mode = LL_EXTI_MODE_IT_EVENT;//事件模式
//		EXTI7_InitStruct.Trigger = LL_EXTI_TRIGGER_RISING_FALLING;//上升下降沿
//		LL_EXTI_Init(&EXTI7_InitStruct);
//		LL_EXTI_SetEXTISource(LL_EXTI_CONFIG_PORTB,LL_EXTI_CONFIG_LINE7);
		
		
		NVIC_SetPriority(EXTI0_1_IRQn,1);
		NVIC_EnableIRQ(EXTI0_1_IRQn);	
			
		NVIC_SetPriority(EXTI2_3_IRQn,3);
		NVIC_EnableIRQ(EXTI2_3_IRQn);
		
		NVIC_SetPriority(EXTI4_15_IRQn,4);
		NVIC_EnableIRQ(EXTI4_15_IRQn);
}


void SleepEnterStop(void)
{
  /* Enable PWR clock */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);

  /* STOP mode with low power regulator ON */
  LL_PWR_SetLprMode(LL_PWR_LPR_MODE_LPR);

  /* SRAM retention voltage aligned with digital LDO output */
  LL_PWR_SetStopModeSramVoltCtrl(LL_PWR_SRAM_RETENTION_VOLT_CTRL_LDO);

  /* Enter DeepSleep mode */
  LL_LPM_EnableDeepSleep();

  /* Request Wait For interrupt */
  __WFI();

  LL_LPM_EnableSleep();
}





void enter_stop(void)
{	
	LL_TIM_DisableCounter(TIM1);
	LL_TIM_DisableCounter(TIM14);
	
  LL_TIM_ClearFlag_UPDATE(TIM1);
  LL_TIM_DisableIT_UPDATE(TIM1);

  LL_TIM_ClearFlag_UPDATE(TIM14);
  LL_TIM_DisableIT_UPDATE(TIM14);
	
	LL_APB1_GRP2_DisableClock(RCC_APBENR2_TIM1EN);
	LL_APB1_GRP2_DisableClock(RCC_APBENR2_TIM14EN);
	
	/* 关闭SysTick中断*/
	CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk); 

	Sleep_Error = 0;
  
	#if 1
	BatInfo.Usb_Ad_Volt = GetADCValue(USB_CHANNEL);
	if(BatInfo.Usb_Ad_Volt >= 300)
	#else
	if(USB_IO)
	#endif
	{
		if(!ScanInfo.Usb_En){Sleep_Error = 1;}
	}
	else
	{
		;
	}
	
	adc_disable();
	
	LL_IWDG_ReloadCounter(IWDG);	//喂狗
	
	Sleep_Gpio();
	
	
	if(MIC_IO)
	{
		if(!ScanInfo.Mic_En){Sleep_Error = 1;}
	}
  else
	{		
		;
	}
	
	Wake_Interrupt_Flag = 0;
	if(!Sleep_Error)
	{
		LPTIM_SLEEP:
		
			LL_IWDG_ReloadCounter(IWDG);
			Lptim_Sleep();
			LL_LPTIM_ClearFLAG_ARRM(LPTIM);
			SleepEnterStop();
			LL_LPTIM_ClearFLAG_ARRM(LPTIM);
			LL_IWDG_ReloadCounter(IWDG);
			LL_LPM_EnableSleep();
			LL_IWDG_ReloadCounter(IWDG);
			BatInfo.Usb_Ad_Volt = GetADCValue(USB_CHANNEL);
			adc_disable();
			if(BatInfo.Usb_Ad_Volt >= 300 || Wake_Interrupt_Flag)
			{
					;
			}
			else
			{
				goto LPTIM_SLEEP;
			}
  }
	Sleep_Error = 0;
	
	LL_IWDG_ReloadCounter(IWDG);
	LL_LPTIM_ClearFLAG_ARRM(LPTIM);
	LL_LPTIM_Disable(LPTIM);	//禁用 LPTIM	
	
	LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_0); 	
  LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_1); 	
  LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_2);
  LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_3);	
	LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_4); 	
  LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_5); 	
  LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_6);
  LL_EXTI_DisableFallingTrig(LL_EXTI_LINE_7);	
	
	LL_EXTI_DisableIT(EXTI0_1_IRQn);
	LL_EXTI_DisableIT(EXTI2_3_IRQn);
	LL_EXTI_DisableIT(EXTI4_15_IRQn); 
	
	
	// 开启定时器时钟
	LL_APB1_GRP2_EnableClock(RCC_APBENR2_TIM1EN);
	LL_APB1_GRP2_EnableClock(RCC_APBENR2_TIM14EN);

	// 开启定时器中断
  LL_TIM_ClearFlag_UPDATE(TIM1);
  LL_TIM_EnableIT_UPDATE(TIM1);

  LL_TIM_ClearFlag_UPDATE(TIM14);
  LL_TIM_EnableIT_UPDATE(TIM14);

	// 使能定时器
	LL_TIM_EnableCounter(TIM1);
	LL_TIM_EnableCounter(TIM14);
	
}





void   Sleep(void)
{
   if(BatInfo.Bat_Leve_Delay_Cnt){SysInfo.Sleep_Time = 30;}
	 else if(!SysInfo.Sleep_Time)
	 {
	    OutInfo.Out_Mos_Interrup_Ctr_Flag = 0; 
			MOS_OFF;

	    enter_stop();
	    
	    Sys_Init();
	    SysInfo.Sleep_Time = 30;
	 
	 }
}



