#ifndef __JM699064_H
#define __JM699064_H



/*****************************************************************************
* 设置端口高低电平  
******************************************************************************/

#define IC_SCL_SET()    {WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_7);   }
#define IC_SCL_CLR()    {WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_7);    }
#define IC_SDA_SET()    {WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_5);   }
#define IC_SDA_CLR()    {WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_5);    }


extern uint8_t display_registers[8]; 
void IC_Send_8bit(uint8_t dat);
void Init_JM699064(void);                                      			    			   //IC初始化
void No_RGB_Mode(void);										        	    			   //非RGB模式
void Display_None(void);																   //LED全熄 
void Stand_by(void);																       //进入待机模式
void Display_all(void);   																   //点亮所有LED
void Set_gray(uint8_t seg, uint8_t grid, uint8_t gray);                                    //设置单个LED灰度
void Display_you_want(uint8_t seg, uint8_t grid);						 				   //点亮单个LED

extern 	uint8_t Disp_config[152];
void  Set_Disp_Data_Mode(uint8_t Mode,uint8_t seg, uint8_t grid, uint8_t gray);
void   Display_Data_Deal(void);



//全灭
#define    DISP_ALL_OFF              0
//全亮
#define    DISP_ALL_ON               1
//其他显示 这里是单点
#define    DISP_OTHER_ON            2


#endif


