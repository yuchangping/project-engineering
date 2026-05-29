/***********************************************
Brand: WHEELTEC
Website: wheeltec.net
Taobao shop: shop114407458.taobao.com
Aliexpress: https://minibalance.aliexpress.com/store/4455017
Version:1.0
Update: 2021-12-09

All rights reserved
***********************************************/
#include "show.h"
#include "usart.h"
unsigned char i, temp;
unsigned char Send_Count;
float Vol;
extern u8 success_flag;
extern u8 auto_run;
extern float D_Angle_Balance;
/**************************************************************************
**************************************************************************/
void oled_show(void)
{
	OLED_ShowString(00, 00, "B-KP");
	OLED_ShowNumber(40, 00, Balance_KP, 3, 12);
	OLED_ShowString(57, 00, "."),
		OLED_ShowNumber(61, 00, (int)(Balance_KP * 10) % 10, 1, 12);

	OLED_ShowString(95, 00, "A:");
	OLED_ShowNumber(108, 00, Amplitude1, 2, 12);

	OLED_ShowString(00, 10, "B-KD");
	OLED_ShowNumber(40, 10, Balance_KD, 3, 12);
	OLED_ShowString(57, 10, "."),
		OLED_ShowNumber(61, 10, (int)(Balance_KD * 10) % 10, 1, 12);

	OLED_ShowString(95, 10, "A:");
	OLED_ShowNumber(108, 10, Amplitude2, 2, 12);
	OLED_ShowString(00, 20, "P-KP");
	OLED_ShowNumber(40, 20, Position_KP, 3, 12);
	OLED_ShowString(57, 20, "."),
		OLED_ShowNumber(61, 20, (int)(Position_KP * 10) % 10, 1, 12);

	OLED_ShowString(95, 20, "A:");
	OLED_ShowNumber(108, 20, Amplitude3, 2, 12);
	OLED_ShowString(00, 30, "P-KD");
	OLED_ShowNumber(40, 30, Position_KD, 3, 12);
	OLED_ShowString(57, 30, "."),
		OLED_ShowNumber(61, 30, (int)(Position_KD * 10) % 10, 1, 12);

	OLED_ShowString(95, 30, "A:");
	OLED_ShowNumber(108, 30, Amplitude4, 2, 12);
	if (Menu == 1)
	{
		OLED_ShowChar(75, 00, 'Y', 12, 1);
		OLED_ShowChar(75, 10, 'N', 12, 1);
		OLED_ShowChar(75, 20, 'N', 12, 1);
		OLED_ShowChar(75, 30, 'N', 12, 1);
	}
	else if (Menu == 2)
	{
		OLED_ShowChar(75, 00, 'N', 12, 1);
		OLED_ShowChar(75, 10, 'Y', 12, 1);
		OLED_ShowChar(75, 20, 'N', 12, 1);
		OLED_ShowChar(75, 30, 'N', 12, 1);
	}
	else if (Menu == 3)
	{
		OLED_ShowChar(75, 00, 'N', 12, 1);
		OLED_ShowChar(75, 10, 'N', 12, 1);
		OLED_ShowChar(75, 20, 'Y', 12, 1);
		OLED_ShowChar(75, 30, 'N', 12, 1);
	}
	else if (Menu == 4)
	{
		OLED_ShowChar(75, 00, 'N', 12, 1);
		OLED_ShowChar(75, 10, 'N', 12, 1);
		OLED_ShowChar(75, 20, 'N', 12, 1);
		OLED_ShowChar(75, 30, 'Y', 12, 1);
	}

	OLED_ShowString(80, 40, "T:");
	{
		int pwm = 0;
		u32 mag = 0;
		u8 sign = ' ';

		if (pwm < 0)
			sign = '-', mag = (u32)(-pwm);
		else if (pwm > 0)
			sign = '+', mag = (u32)pwm;
		else
			sign = '0', mag = 0;

		OLED_ShowString(80, 40, "F:");
		OLED_ShowChar(95, 40, sign, 12, 1);
		OLED_ShowNumber(101, 40, mag, 4, 12);
	}
	OLED_ShowString(00, 40, "VOL:");
	OLED_ShowString(41, 40, ".");
	OLED_ShowString(63, 40, "V");
	OLED_ShowNumber(28, 40, Voltage / 100, 2, 12);
	OLED_ShowNumber(51, 40, Voltage % 100, 2, 12);

	if (Voltage % 100 < 10)
		OLED_ShowNumber(45, 40, 0, 2, 12);
	OLED_ShowString(80, 50, "P:");
	OLED_ShowNumber(95, 50, Encoder, 5, 12);
	OLED_ShowString(0, 50, "ADC:");
	OLED_ShowNumber(30, 50, Angle_Balance, 4, 12);
	OLED_Refresh_Gram();
}

/**************************************************************************
**************************************************************************/
void DataScope(void)
{
	DataScope_Get_Channel_Data(Encoder, 1);
	// DataScope_Get_Channel_Data(Position_Differential, 2);
	DataScope_Get_Channel_Data(Angle_Balance, 2);
	// DataScope_Get_Channel_Data(D_Angle_Balance, 3);
	Send_Count = DataScope_Data_Generate(2);
	HAL_UART_Transmit(&huart1, (uint8_t *)DataScope_OutPut_Buffer, Send_Count, 10);
}

void show_Tips(void)
{
	OLED_ShowChinese_12(28, 0, 0, 1);
	OLED_ShowChinese_12(42, 0, 1, 1);
	OLED_ShowChinese_12(56, 0, 2, 1);
	OLED_ShowChinese_12(70, 0, 3, 1);
	OLED_ShowChinese_12(84, 0, 4, 1);
	OLED_ShowChinese_12(98, 0, 5, 1);
	OLED_ShowChinese_12(112, 0, 6, 1);
	OLED_ShowChinese_12(0, 16, 7, 1);
	OLED_ShowChinese_12(14, 16, 8, 1);
	OLED_ShowChinese_12(28, 16, 9, 1);
	OLED_ShowChinese_12(42, 16, 10, 1);
	OLED_ShowChinese_12(56, 16, 11, 1);
	OLED_ShowChinese_12(70, 16, 12, 1);
	OLED_ShowChinese_12(84, 16, 13, 1);
	OLED_ShowChinese_12(98, 16, 14, 1);
	OLED_ShowChinese_12(112, 16, 15, 1);
	OLED_ShowChinese_12(0, 32, 16, 1);
	OLED_ShowChinese_12(14, 32, 17, 1);
	OLED_ShowChinese_12(28, 32, 18, 1);
	OLED_ShowChinese_12(42, 32, 19, 1);
	OLED_ShowChinese_12(56, 32, 20, 1);
	OLED_ShowChinese_12(70, 32, 21, 1);
	OLED_ShowChinese_12(84, 32, 22, 1);
	OLED_ShowChinese_12(98, 32, 23, 1);
	OLED_ShowChinese_12(112, 32, 24, 1);
	OLED_ShowChinese_12(0, 48, 25, 1);
	OLED_ShowChinese_12(14, 48, 26, 1);
	OLED_ShowChinese_12(28, 48, 27, 1);
	OLED_ShowChinese_12(42, 48, 28, 1);
	OLED_ShowChinese_12(46, 48, 28, 1);
	OLED_ShowChinese_12(50, 48, 28, 1);

	OLED_Refresh_Gram();
}

void step_0(void)
{
	OLED_ShowChinese_12(0, 0, 12, 1);
	OLED_ShowChinese_12(14, 0, 29, 1);
	OLED_ShowChinese_12(28, 0, 30, 1);
	OLED_ShowChinese_12(42, 0, 31, 1);
	OLED_ShowChinese_12(56, 0, 32, 1);
	OLED_ShowChinese_12(70, 0, 33, 1);
	OLED_ShowChinese_12(84, 0, 34, 1);
	OLED_ShowChinese_12(98, 0, 11, 1);
	OLED_ShowChinese_12(112, 0, 35, 1);
	OLED_ShowChinese_12(0, 16, 36, 1);
	OLED_ShowChinese_12(14, 16, 37, 1);
	OLED_ShowChinese_12(28, 16, 38, 1);
	OLED_ShowChinese_12(42, 16, 39, 1);
	OLED_ShowChinese_12(56, 16, 40, 1);
	OLED_ShowChinese_12(70, 16, 41, 1);
	OLED_ShowChinese_12(84, 16, 42, 1);
	OLED_ShowChinese_12(98, 16, 43, 1);
	OLED_ShowChinese_12(112, 16, 44, 1);
	OLED_ShowChinese_12(0, 32, 45, 1);
	OLED_ShowChinese_12(14, 32, 46, 1);
	OLED_ShowChinese_12(28, 32, 19, 1);
	OLED_ShowChinese_12(42, 32, 47, 1);
	OLED_ShowChinese_12(56, 32, 48, 1);
	OLED_ShowChinese_12(70, 32, 49, 1);
	OLED_ShowChinese_12(84, 32, 50, 1);
	OLED_ShowChinese_12(98, 32, 51, 1);
	OLED_ShowChinese_12(112, 32, 24, 1);
	OLED_ShowChinese_12(0, 48, 41, 1);
	OLED_ShowChinese_12(14, 48, 52, 1);
	OLED_ShowChinese_12(28, 48, 53, 1);
	OLED_ShowChinese_12(42, 48, 24, 1);
	OLED_ShowChinese_12(56, 48, 25, 1);
	OLED_ShowChinese_12(70, 48, 54, 1);
	OLED_ShowChinese_12(84, 48, 55, 1);
	OLED_ShowChinese_12(98, 48, 28, 1);
	OLED_ShowChinese_12(102, 48, 28, 1);
	OLED_ShowChinese_12(106, 48, 28, 1);
	OLED_Refresh_Gram();
}

void step_1(void)
{
	OLED_ShowChinese_12(0, 0, 66, 1);
	OLED_ShowChinese_12(14, 0, 67, 1);
	OLED_ShowChinese_12(28, 0, 68, 1);
	OLED_ShowChinese_12(42, 0, 36, 1);
	OLED_ShowChinese_12(56, 0, 37, 1);
	OLED_ShowChinese_12(70, 0, 69, 1);
	OLED_ShowChinese_12(84, 0, 2, 1);
	OLED_ShowChinese_12(98, 0, 3, 1);
	OLED_ShowChinese_12(112, 0, 4, 1);
	OLED_ShowChinese_12(0, 16, 70, 1);
	OLED_ShowChinese_12(14, 16, 71, 1);
	OLED_ShowChinese_12(28, 16, 72, 1);
	OLED_ShowChinese_12(42, 16, 73, 1);
	OLED_ShowChinese_12(56, 16, 74, 1);
	OLED_ShowChinese_12(70, 16, 75, 1);
	OLED_ShowChinese_12(84, 16, 76, 1);
	OLED_ShowChinese_12(98, 16, 77, 1);
	OLED_ShowChinese_12(112, 16, 78, 1);
	OLED_ShowChinese_12(0, 32, 79, 1);
	OLED_ShowChinese_12(14, 32, 80, 1);
	OLED_ShowChinese_12(28, 32, 11, 1);
	OLED_ShowChinese_12(42, 32, 81, 1);
	OLED_ShowChinese_12(56, 32, 51, 1);
	OLED_ShowChinese_12(70, 32, 60, 1);
	OLED_ShowChinese_12(84, 32, 61, 1);
	OLED_ShowChinese_12(98, 32, 82, 1);
	OLED_ShowChinese_12(112, 32, 83, 1);
	OLED_ShowChinese_12(0, 48, 84, 1);
	OLED_ShowChinese_12(14, 48, 85, 1);
	OLED_ShowChinese_12(28, 48, 77, 1);
	OLED_ShowChinese_12(42, 48, 78, 1);
	OLED_ShowChinese_12(56, 48, 86, 1);
	OLED_ShowChinese_12(70, 48, 87, 1);
	OLED_ShowChinese_12(84, 48, 76, 1);
	OLED_ShowChinese_12(98, 48, 88, 1);
	OLED_ShowChinese_12(112, 48, 89, 1);
	OLED_Refresh_Gram();
}

void step_2(void)
{
	OLED_ShowChinese_12(0, 0, 35, 1);
	OLED_ShowChinese_12(14, 0, 90, 1);
	OLED_ShowChinese_12(28, 0, 36, 1);
	OLED_ShowChinese_12(42, 0, 37, 1);
	OLED_ShowChinese_12(56, 0, 38, 1);
	OLED_ShowChinese_12(70, 0, 39, 1);
	OLED_ShowChinese_12(84, 0, 40, 1);
	OLED_ShowChinese_12(98, 0, 41, 1);
	OLED_ShowChinese_12(112, 0, 91, 1);

	OLED_ShowChinese_12(0, 16, 92, 1);	/* A */
	OLED_ShowChinese_12(9, 16, 93, 1);	/* D */
	OLED_ShowChinese_12(18, 16, 94, 1); /* C */
	OLED_ShowChinese_12(27, 16, 76, 1);
	OLED_ShowChinese_12(41, 16, 95, 1);
	OLED_ShowChinese_12(55, 16, 57, 1);

	OLED_ShowChinese_12(69, 16, 96, 1); // 1010
	OLED_ShowChinese_12(78, 16, 97, 1);
	OLED_ShowChinese_12(87, 16, 96, 1);
	OLED_ShowChinese_12(96, 16, 97, 1);

	OLED_ShowChinese_12(105, 16, 99, 1);

	OLED_ShowChinese_12(0, 32, 96, 1); // 1030
	OLED_ShowChinese_12(9, 32, 97, 1);
	OLED_ShowChinese_12(18, 32, 98, 1);
	OLED_ShowChinese_12(27, 32, 97, 1);

	OLED_ShowChinese_12(36, 32, 100, 1);
	OLED_ShowChinese_12(50, 32, 87, 1);
	OLED_ShowChinese_12(64, 32, 11, 1);
	OLED_ShowChinese_12(78, 32, 81, 1);
	OLED_ShowChinese_12(92, 32, 51, 1);
	OLED_ShowChinese_12(106, 32, 79, 1);
	OLED_ShowChinese_12(0, 48, 101, 1);
	OLED_ShowChinese_12(14, 48, 73, 1);
	OLED_ShowChinese_12(28, 48, 74, 1);
	OLED_ShowChinese_12(42, 48, 75, 1);
	OLED_ShowChinese_12(56, 48, 76, 1);
	OLED_ShowChinese_12(70, 48, 77, 1);
	OLED_ShowChinese_12(84, 48, 78, 1);
	OLED_ShowChinese_12(98, 48, 19, 1);
	OLED_ShowChinese_12(112, 48, 60, 1);
	OLED_Refresh_Gram();
}

void step_3(void)
{

	OLED_ShowChinese_12(0, 0, 61, 1);
	OLED_ShowChinese_12(14, 0, 49, 1);
	OLED_ShowChinese_12(28, 0, 102, 1);
	OLED_ShowChinese_12(42, 0, 51, 1);
	OLED_ShowChinese_12(56, 0, 20, 1);
	OLED_ShowChinese_12(70, 0, 21, 1);
	OLED_ShowChinese_12(84, 0, 22, 1);
	OLED_ShowChinese_12(98, 0, 23, 1);
	OLED_ShowChinese_12(112, 0, 24, 1);
	OLED_ShowChinese_12(0, 16, 25, 1);
	OLED_ShowChinese_12(14, 16, 103, 1);
	OLED_ShowChinese_12(28, 16, 104, 1);
	OLED_ShowChinese_12(42, 16, 7, 1);
	OLED_ShowChinese_12(56, 16, 8, 1);
	OLED_ShowChinese_12(70, 16, 28, 1);
	OLED_ShowChinese_12(74, 16, 28, 1);
	OLED_ShowChinese_12(78, 16, 28, 1);
	OLED_ShowChar(24, 40, 'A', 16, 1);
	OLED_ShowChar(32, 40, 'D', 16, 1);
	OLED_ShowChar(40, 40, 'C', 16, 1);
	OLED_ShowNumber(78, 40, Angle_Balance, 4, 16);
	OLED_Refresh_Gram();
}

void check_display(void)
{
	OLED_ShowChinese_12(21, 0, 56, 1);
	OLED_ShowChinese_12(35, 0, 57, 1);
	OLED_ShowChinese_12(49, 0, 58, 1);
	OLED_ShowChinese_12(63, 0, 59, 1);
	OLED_ShowChinese_12(77, 0, 60, 1);
	OLED_ShowChinese_12(91, 0, 61, 1);
	OLED_ShowChinese_12(105, 0, 62, 1);
	OLED_ShowChinese_12(0, 16, 63, 1);
	OLED_ShowChinese_12(14, 16, 64, 1);
	OLED_ShowChinese_12(28, 16, 65, 1);
	OLED_ShowChinese_12(46, 16, 28, 1);
	OLED_ShowChinese_12(53, 16, 28, 1);
	OLED_ShowChinese_12(60, 16, 28, 1);
	OLED_ShowChinese_12(67, 16, 28, 1);
	OLED_ShowChinese_12(74, 16, 28, 1);
	OLED_ShowChinese_12(81, 16, 28, 1);
	OLED_ShowChinese_12(14, 32, 12, 1);
	OLED_ShowChinese_12(28, 32, 43, 1);
	OLED_ShowChinese_12(42, 32, 44, 1);
	OLED_ShowChinese_12(56, 32, 36, 1);
	OLED_ShowChinese_12(70, 32, 37, 1);
	OLED_ShowChinese_12(84, 32, 45, 1);
	OLED_ShowChinese_12(98, 32, 46, 1);
	OLED_ShowChar(24, 48, 'A', 16, 1);
	OLED_ShowChar(32, 48, 'D', 16, 1);
	OLED_ShowChar(40, 48, 'C', 16, 1);
	OLED_ShowNumber(78, 48, Angle_Balance, 4, 16);
	OLED_Refresh_Gram();
}

void success_display(void)
{
	OLED_ShowChinese(32, 44, 12, 1); /*ϵ*/
	OLED_ShowChinese(48, 44, 13, 1); /*ͳ*/
	OLED_Refresh_Gram();
}

void fail_display(void)
{
	OLED_ShowChinese(24, 16, 14, 1);
	OLED_ShowChinese(40, 16, 15, 1);
	OLED_ShowChinese(56, 16, 16, 1);
	OLED_ShowChinese(72, 16, 17, 1);
	OLED_ShowChinese(88, 16, 18, 1);
	OLED_ShowChinese(24, 32, 19, 1);
	OLED_ShowChinese(40, 32, 20, 1);
	OLED_ShowChinese(56, 32, 21, 1);
	OLED_ShowChinese(72, 32, 0, 1);
	OLED_ShowChinese(88, 32, 1, 1);
	OLED_Refresh_Gram();
}
