/*
 * pressure_sensor.c
 *
 * Minimal ADC1 channel 0 reader for STM32F103. The project did not include
 * CubeMX ADC files, so this module keeps the ADC setup small and local.
 */

#include "pressure_sensor.h"

#define PRESSURE_SENSOR_ADC_CHANNEL      0U
#define PRESSURE_SENSOR_FILTER_SAMPLES   16U

void PressureSensor_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_ADC1_CLK_ENABLE();

  GPIO_InitStruct.Pin = PRESSURE_SENSOR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PRESSURE_SENSOR_GPIO_Port, &GPIO_InitStruct);

  MODIFY_REG(RCC->CFGR, RCC_CFGR_ADCPRE, RCC_CFGR_ADCPRE_DIV6);

  ADC1->CR1 = 0U;
  ADC1->CR2 = 0U;
  ADC1->SMPR2 &= ~ADC_SMPR2_SMP0;
  ADC1->SMPR2 |= ADC_SMPR2_SMP0;
  ADC1->SQR1 = 0U;
  ADC1->SQR2 = 0U;
  ADC1->SQR3 = PRESSURE_SENSOR_ADC_CHANNEL;

  SET_BIT(ADC1->CR2, ADC_CR2_ADON);
  HAL_Delay(1);

  SET_BIT(ADC1->CR2, ADC_CR2_RSTCAL);
  while (READ_BIT(ADC1->CR2, ADC_CR2_RSTCAL) != 0U)
  {
  }

  SET_BIT(ADC1->CR2, ADC_CR2_CAL);
  while (READ_BIT(ADC1->CR2, ADC_CR2_CAL) != 0U)
  {
  }

  SET_BIT(ADC1->CR2, ADC_CR2_EXTTRIG);
  MODIFY_REG(ADC1->CR2, ADC_CR2_EXTSEL, ADC_CR2_EXTSEL);
}

uint16_t PressureSensor_ReadRaw(void)
{
  SET_BIT(ADC1->CR2, ADC_CR2_SWSTART);
  while (READ_BIT(ADC1->SR, ADC_SR_EOC) == 0U)
  {
  }

  return (uint16_t)ADC1->DR;
}

uint16_t PressureSensor_ReadFiltered(void)
{
  uint32_t sum = 0U;

  for (uint32_t i = 0U; i < PRESSURE_SENSOR_FILTER_SAMPLES; i++)
  {
    sum += PressureSensor_ReadRaw();
  }

  return (uint16_t)(sum / PRESSURE_SENSOR_FILTER_SAMPLES);
}
