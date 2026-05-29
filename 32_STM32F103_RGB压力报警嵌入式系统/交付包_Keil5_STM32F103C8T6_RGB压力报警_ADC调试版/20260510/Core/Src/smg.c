/*
 * smg.c
 *
 *  Created on: Aug 20, 2025
 *      Author: qianch
 */

#include "gpio.h"
#include "main.h"
#include "smg.h"

#if defined(__GNUC__)
#define SMG_NO_OPTIMIZE __attribute__((optimize("O0")))
#else
#define SMG_NO_OPTIMIZE
#endif

/*
 * 共阴数字数组
 * 0,1,2,3,4,5,6,7,9
 */
const uint8_t SEG_TABLE[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D,0x07, 0x7F, 0x6F};

/*
 * 选择数码管
 * bit_num：0=第1个数码管，7=第8个数码管
 */
void HC138_SetPosition(uint8_t bit_num)
{
	if( bit_num > 7 ) return; //仅支持0-7位

	//3-8译码逻辑

	HAL_GPIO_WritePin( LED_A0_GPIO_Port, LED_A0_Pin, (bit_num & 0x01)  ?  GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin( LED_A1_GPIO_Port, LED_A1_Pin, (bit_num & 0x02)  ?  GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin( LED_A2_GPIO_Port, LED_A2_Pin, (bit_num & 0x04)  ?  GPIO_PIN_SET : GPIO_PIN_RESET);
}

// 向74HC595发送一个字节数据
void HC595_SendByte(uint8_t data)
{
  uint8_t i;

  // 发送8位数据，从高位到低位
  for (i = 0; i < 8; i++)
  {
    // 设置数据位
    if (data & 0x80)   HC595_DATA_H ;
    else 			   HC595_DATA_L ;

    // 移位时钟脉冲
    HC595_SCLK_H;
    HAL_Delay_Us_Soft(1);
    HC595_SCLK_L;

    // 数据左移一位
    data <<= 1;
  }

  // 锁存时钟脉冲，将数据输出到并行端口
  HC595_LCLK_H;
  HAL_Delay_Us_Soft(1);
  HC595_LCLK_L;
}

// 在指定位置显示1个数字 位数，数字(0-9)
void Display_Digit(uint8_t pos, uint8_t digit)
{
  // 关闭所有数码管
 HC138_SetPosition(8); // 无效位置，关闭所有输出

  // 发送段码
  HC595_SendByte(SEG_TABLE[digit % 10]);

  // 打开指定位置的数码管
  HC138_SetPosition(pos);
}
/*
 * 显示0-7 一起显示
 */
void Display_test1(void)
{
	for(unsigned num=0; num<8; num++)
	{
	    Display_Digit(num,num);
	    HAL_Delay_Us_Soft(100);
	}
}

void Display_seg1_data(uint16_t data)
{
	Display_Digit( 4 , data/1000 );
    HAL_Delay_Us_Soft(100);

	Display_Digit( 5 ,(data%1000)/100 );
    HAL_Delay_Us_Soft(100);

	Display_Digit( 6 , (data%100)/10);
    HAL_Delay_Us_Soft(100);

	Display_Digit( 7 , data%10);
    HAL_Delay_Us_Soft(100);
}

void Display_seg2_data(uint16_t data)
{
	Display_Digit( 0 , data/1000 );
    HAL_Delay_Us_Soft(100);

	Display_Digit( 1 ,(data%1000)/100 );
    HAL_Delay_Us_Soft(100);

	Display_Digit( 2 , (data%100)/10);
    HAL_Delay_Us_Soft(100);

	Display_Digit( 3 , data%10);
    HAL_Delay_Us_Soft(100);
}


/******************************************************************
 * 函数名：HAL_Delay_Us_Soft
 * 功能：软件循环微秒延时（无定时器，无SysTick依赖）
 * 参数：us - 延时时间（范围：1~10000）
 * 返回值：无
 * 适配：系统时钟72MHz（若时钟不同，调整循环系数即可）
 ******************************************************************/
SMG_NO_OPTIMIZE
void HAL_Delay_Us_Soft(uint32_t us)
{
    uint32_t count = 0;
    // 循环系数计算：72MHz时钟下，1个空循环≈1/72us，系数=72（可根据实际时钟调整）
    uint32_t coeff = HAL_RCC_GetHCLKFreq() / 1000000;  // 自动计算系数（适配任意时钟）
    count = coeff * us;

    // 空循环消耗时钟周期
    for (uint32_t i = 0; i < count; i++)
    {
        __NOP();  // 空操作（增强兼容性，避免编译器优化）
    }
}



