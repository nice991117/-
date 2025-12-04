#include "main.h"



void APP_uDelay(uint16_t us)
{
	
		for(int i=0; i<us; i++)      
		{
			__nop();__nop();__nop();__nop();__nop(); __nop();__nop();__nop();
			__nop();__nop();__nop();__nop();__nop(); __nop();__nop();__nop();
			__nop();__nop();__nop();__nop();__nop(); __nop();__nop();__nop();    
		}
}

void Lptim_Init(void)
{
	LL_LPTIM_InitTypeDef LPTIM_InitStruct = {0};
	
  LL_EXTI_EnableIT(LL_EXTI_LINE_29);  
  LL_EXTI_EnableEvent(LL_EXTI_LINE_29); 

  /* 使能LSI */
  LL_RCC_LSI_Enable();
  while(LL_RCC_LSI_IsReady() != 1)
  {
		
  }
  
  /* 选择LTPIM的时钟源为LSI */
  LL_RCC_SetLPTIMClockSource(LL_RCC_LPTIM1_CLKSOURCE_LSI);
  
  /* 使能LPTIM */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_LPTIM1);
  

  LPTIM_InitStruct.Prescaler = LL_LPTIM_PRESCALER_DIV32;         /* 128鍒嗛 */
  LPTIM_InitStruct.UpdateMode = LL_LPTIM_UPDATE_MODE_IMMEDIATE;  /* 绔嬪嵆鏇存柊妯″紡 */
  if (LL_LPTIM_Init(LPTIM, &LPTIM_InitStruct) != SUCCESS)
  {
    APP_ErrorHandler();
  }

  LL_RCC_LSI_Enable();
  while(LL_RCC_LSI_IsReady() != 1)
  {
		
  }
  

  LL_RCC_SetLPTIMClockSource(LL_RCC_LPTIM1_CLKSOURCE_LSI);
  

  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_LPTIM1);

  NVIC_SetPriority(LPTIM1_IRQn, 0);
  NVIC_EnableIRQ(LPTIM1_IRQn);

  LL_LPTIM_EnableIT_ARRM(LPTIM);
  

  LL_LPTIM_Enable(LPTIM);
	
}



void Lptim_Sleep(void)
{
		/* Enable LPTIM1 interrupt */
		NVIC_SetPriority(LPTIM1_IRQn, 0);
		NVIC_EnableIRQ(LPTIM1_IRQn);
		/* Enable LPTIM autoreload match interrupt */	
		LL_LPTIM_EnableIT_ARRM(LPTIM);
	
		LL_LPTIM_Disable(LPTIM);
		APP_uDelay(160); //增加160us以上延迟
		/* Enable LPTIM */
		LL_LPTIM_Enable(LPTIM);
		/* Set autoreload value */
		LL_LPTIM_SetAutoReload(LPTIM, 2800);
		/* LPTIM starts in continuous mode */
		LL_LPTIM_StartCounter(LPTIM, LL_LPTIM_OPERATING_MODE_ONESHOT);	
}




