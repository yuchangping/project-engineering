/*
 * smg.h
 *
 *  Created on: Aug 20, 2025
 *      Author: qianch
 */

#ifndef SMG_H_
#define SMG_H_


#define HC595_DATA_H    HAL_GPIO_WritePin(LED_DS_GPIO_Port, LED_DS_Pin, GPIO_PIN_SET)
#define HC595_DATA_L    HAL_GPIO_WritePin(LED_DS_GPIO_Port, LED_DS_Pin, GPIO_PIN_RESET)
#define HC595_LCLK_H    HAL_GPIO_WritePin(LED_LCK_GPIO_Port, LED_LCK_Pin, GPIO_PIN_SET)
#define HC595_LCLK_L    HAL_GPIO_WritePin(LED_LCK_GPIO_Port, LED_LCK_Pin, GPIO_PIN_RESET)
#define HC595_SCLK_H    HAL_GPIO_WritePin(LED_SCK_GPIO_Port, LED_SCK_Pin, GPIO_PIN_SET)
#define HC595_SCLK_L    HAL_GPIO_WritePin(LED_SCK_GPIO_Port, LED_SCK_Pin, GPIO_PIN_RESET)

void Display_test1(void);
void Display_test2(void);
void HAL_Delay_Us_Soft(uint32_t us);
void Display_seg1_data(uint16_t data);
void Display_seg2_data(uint16_t data);
#endif /* SMG_H_ */
