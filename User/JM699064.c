#include "main.h"

uint8_t display_registers[8];


	uint8_t Disp_config[152] = {0};


/**
  * @brief  向IC发送8位数据，从高位开始
  * @param  8位数据
  * @retval None
  */
void IC_Send_8bit(uint8_t dat) 
{
    uint8_t i;
    IC_SCL_CLR();
    IC_SDA_CLR();
    for(i = 0; i < 8; i++) 
	  {
        IC_SCL_SET();
        IC_SDA_SET();
        
        if(dat & 0x80) {
            IC_SDA_SET();
        } else {
            IC_SDA_CLR();
        }
        IC_SCL_CLR();
        dat = dat << 1;
				IC_SDA_CLR();
    }
}


/**
  * @brief  初始化SDA与SCL
  * @param  8位数据
  * @retval None
  */
void Init_JM699064(void) 
{
    // 初始状态为低
    IC_SCL_CLR();
    IC_SDA_CLR();
	  uint8_t initjm[8];
	  Init_Registers(initjm);
	  for (int i = 0; i < 8; i++) 
	  {
        //display_registers[i] = initjm[i];
			Disp_config[i] = initjm[i];//这里前8位直接赋值给他 后续给数据前8个就不管了
    }
	//JM699064初始化,非RGB模式，待机
}

void No_RGB_Mode(void){
	First_Rigister  = 0x08;
	Second_Register = 0xF5;
	R_gain          = 0x3F;
}


#if 0

/**
  * @brief  清空显示
  * @param  None
  * @retval None
  */
void Display_None(void) 
{
    uint8_t i,sum = 0;
    // 前8字节：寄存器配置（9扫，非RGB模式，3.3KHz）
	  uint8_t config[152];
	  for(i = 0; i < 152; i++) 
	  {
			if(i < 8)
			{
				config[i] = display_registers[i];
			}
			else
			{
				config[i] = 0x00;
			}
			sum += config[i];
			IC_Send_8bit(config[i]);
		}
    // 计算校验和（覆盖全部152字节）
    sum = ~sum; // 取反得到校验和
    IC_Send_8bit(sum);        // 校验和
    IC_Send_8bit(0x00);       // 结束标志（单芯片）
//		delay_ms(1);
}




/**
  * @brief  点亮所有LED
  * @param  None
  * @retval None
  * @note   函数末尾添加2ms延时，保证通讯稳定			
  */
void Display_all(void) 
{
//    uint8_t i,sum = 0;
//    // 前8字节：寄存器配置（9扫，非RGB模式，3.3KHz）
//		for(i = 0; i < 152; i++) 
//	  {
//			if(i < 8)
//			{
//				Disp_config[i] = display_registers[i];
//			}
//			else
//			{
//				Disp_config[i] = 0xff;
//			}

//		}
}
#endif

//灭 全亮  单点  全亮全灭就不管seg和grid

void  Set_Disp_Data_Mode(uint8_t Mode,uint8_t seg, uint8_t grid, uint8_t gray)
{
	uint8_t i;


	switch(Mode)
	{
		case DISP_ALL_OFF:     
			   
		case DISP_ALL_ON:
			
		for(i = 8;i< 152;i++)
		{
		  Disp_config[i] = gray;
		}
		
		
		break;
		
		case DISP_OTHER_ON:
			        // 坐标合法性校验
              if (seg < 1 || seg > 16 || grid < 1 || grid > 9) return;
              // 计算目标像素索引：8(寄存器偏移) + (行-1)*16(每行16列) + (列-1)
              uint8_t idx = 8 + (grid - 1) * 16 + (seg - 1);
              if (idx < 152) 
		          Disp_config[idx] = gray; // 设置目标像素灰度值
		break;

	}

}




void   Display_Data_Deal(void)
{
    uint8_t i,sum = 0;
 		for(i= 0; i < 152; i++) 
	  {
			sum += Disp_config[i];// 计算校验和（覆盖全部152字节）
			IC_Send_8bit(Disp_config[i]);
		}  	
     sum = ~sum; //取反得到校验和
     IC_Send_8bit(sum);        //校验和
     IC_Send_8bit(0x00);       //结束标志（单芯片）
     //		delay_ms(2);        //不需要延时 延时10ms了
}








/**
  * @brief   设置单个LED的灰度值（非RGB模式）
  * @param   seg     列坐标（1~16） ，对应LED的列位置
  * @param   grid    行坐标（1~9）  ，对应LED的行位置
  * @param   gray    灰度值（0~255），值越大亮度越高
  * @retval  None
  * @note    
  * 1. 函数通过以下步骤实现灰度设置：
  *    - 从全局寄存器数组 `display_registers` 读取前8字节配置数据（寄存器初始化参数）
  *    - 构造152字节的数据帧：前8字节为寄存器配置，后续144字节为灰度数据（初始全0）
  *    - 根据坐标计算目标像素索引，设置对应的灰度值
  *    - 计算校验和并发送完整数据帧至IC
  * 2. 坐标范围校验：seg∈[1,16]，grid∈[1,9]，超出范围时直接返回
  */




void Set_gray(uint8_t seg, uint8_t grid, uint8_t gray)
{
    uint8_t i, sum = 0;
    // 创建数据帧：前8字节为寄存器配置，后续为灰度数据
    uint8_t config[152] = {0};
    // 读取全局寄存器配置（非RGB模式参数）
    for (i = 0; i < 8; i++) 
		{
			config[i] = display_registers[i];
		}
    // 坐标合法性校验
    if (seg < 1 || seg > 16 || grid < 1 || grid > 9) return;
    // 计算目标像素索引：8(寄存器偏移) + (行-1)*16(每行16列) + (列-1)
    uint8_t idx = 8 + (grid - 1) * 16 + (seg - 1);
    if (idx < 152) 
		config[idx] = gray; // 设置目标像素灰度值
    // 计算校验和（前152字节累加和取反）
    for(sum = i = 0; i < 152; i++)
		{
			IC_Send_8bit(config[i]);// 发送完整数据帧：寄存器配置 + 灰度数据 + 校验和 + 结束标志
			sum += config[i];
		}
    sum = ~sum; 
    IC_Send_8bit(sum);        // 校验和
    IC_Send_8bit(0x00);       // 单芯片模式结束标志
//    delay_ms(1);              // 延时确保通信稳定
}



/**
  * @brief   待机模式
  * @param   None
  * @retval  None
  */
void Stand_by(void) 
{
    uint8_t i, sum = 0;
    // 创建数据帧：前8字节为寄存器配置，后续为灰度数据
    uint8_t config[152] = {0};// 初始化灰度数据为0（熄灭状态）
	  config[0] = 0xAAU;
    config[1] = 0x00U;
    config[2] = 0x04U;
    config[3] = 0x08U;
    config[4] = 0xA5U;
    config[5] = 0x00U;
    config[6] = 0x00U;
    config[7] = 0x00U;
    // 计算校验和（前152字节累加和取反）
    for (sum = i = 0; i < 152; i++) 
		{
			IC_Send_8bit(config[i]); // 发送完整数据帧：寄存器配置 + 灰度数据 + 校验和 + 结束标志
			sum += config[i];
		}
    sum = ~sum; 
    IC_Send_8bit(sum);        // 校验和
    IC_Send_8bit(0x00);       // 单芯片模式结束标志
//    delay_ms(1);              // 延时确保通信稳定
}


