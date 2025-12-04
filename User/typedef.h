#ifndef _TYPEDEF_H
#define _TYPEDEF_H


///////////////////////////////////////////////////////////////////////////////
#define  ADC_CH_PB1                     0X00
#define  ADC_CH_PA3                     0X01
#define  ADC_CH_PA4                     0X02
#define  ADC_CH_PA6                     0X03
#define  ADC_CH_PA7                     0X04
#define  ADC_CH_PC0                     0X05
#define  ADC_CH_PB6                     0X06
#define  ADC_CH_PB0                     0X07

#define  ADC_CH_TS_VIN                  0X08
#define  ADC_CH_VREFINT                 0X09             
//////////////////////////////////////////////////////////////////////////////


#define    HEAT_PORT             GPIOB
#define    HEAT_PIN              LL_GPIO_PIN_0


#define    KEY_PORT              GPIOA
#define    KEY_PIN               LL_GPIO_PIN_1


#define    USB_PORT              GPIOB
#define    USB_PIN               LL_GPIO_PIN_1


#define    CHRG_PORT             GPIOC
#define    CHRG_PIN              LL_GPIO_PIN_0


#define    MIC_PORT             GPIOA
#define    MIC_PIN              LL_GPIO_PIN_5


////充电使能控制脚位
//#define    CHRGEN_PORT         GPIOB
//#define    CHRGEN_PIN          LL_GPIO_PIN_7


//#if 1
////使能充电  
//#define   CHRG_EN              PB7_IN   
////关闭充电
//#define   CHRG_DIS             PB7_PP;PB7_VOLT_LOW;        
//#else
////使能充电  
#define   CHRG_EN              ;
//关闭充电
#define   CHRG_DIS             ;


//#endif

//#define  LEDR_ON						{WRITE_REG(GPIOC->BRR,LL_GPIO_PIN_1);    }
//#define  LEDG_ON     				{WRITE_REG(GPIOB->BRR,LL_GPIO_PIN_7);    }
//#define  LEDB_ON						{WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_6);    }


//#define  LEDR_OFF						{WRITE_REG(GPIOC->BSRR,LL_GPIO_PIN_1);   }
//#define  LEDG_OFF						{WRITE_REG(GPIOB->BSRR,LL_GPIO_PIN_7);   }
//#define  LEDB_OFF						{WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_6);   }


#define    BAT_CHANNEL         ADC_CH_VREFINT
#define    OUT_CHANNEL         ADC_CH_PB0
#define    USB_CHANNEL         ADC_CH_PB1

#define    KEY_IO              LL_GPIO_IsInputPinSet(KEY_PORT,KEY_PIN)
#define    HEAT_IO             LL_GPIO_IsInputPinSet(HEAT_PORT,HEAT_PIN)
#define    MIC_IO              LL_GPIO_IsInputPinSet(MIC_PORT,MIC_PIN)
#define    CHRG_IO             LL_GPIO_IsInputPinSet(CHRG_PORT,CHRG_PIN)  
#define    USB_IO              LL_GPIO_IsInputPinSet(USB_PORT,USB_PIN)  

//输出高电平  
#define IIC_SCL_H             {WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_3);    }
//输出低电平 	
#define IIC_SCL_L	            { WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_3);    }  		
																																										 
//输出高电平 																																										 
#define IIC_SDA_H             {WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_4);    } 
//输出低电平 		
#define IIC_SDA_L	            { WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_4);    }  	


#define   MOS_ON              {WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_7);    }
#define   MOS_OFF             {WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_7);   }



void   Sys_Init(void);
#endif

