/*
 * alarm.c
 *
 * Uses PB0 for light alarm and PB0+PB1 for heavy alarm on STM32F103C8T6.
 */

#include "alarm.h"

#define ALARM_HOLD_MS       2000U
#define ALARM_LED_ON        GPIO_PIN_SET
#define ALARM_LED_OFF       GPIO_PIN_RESET
#define ALARM_LIGHT_Pin     GPIO_PIN_0
#define ALARM_LIGHT_Port    GPIOB
#define ALARM_HEAVY_Pin     GPIO_PIN_1
#define ALARM_HEAVY_Port    GPIOB

static AlarmLevel_t alarm_level = ALARM_LEVEL_NONE;
static uint32_t alarm_until_ms = 0U;

static void Alarm_GpioInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOB_CLK_ENABLE();

  HAL_GPIO_WritePin(ALARM_LIGHT_Port, ALARM_LIGHT_Pin, ALARM_LED_OFF);
  HAL_GPIO_WritePin(ALARM_HEAVY_Port, ALARM_HEAVY_Pin, ALARM_LED_OFF);

  GPIO_InitStruct.Pin = ALARM_LIGHT_Pin | ALARM_HEAVY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void Alarm_ApplyOutputs(AlarmLevel_t level)
{
  HAL_GPIO_WritePin(ALARM_LIGHT_Port, ALARM_LIGHT_Pin, (level >= ALARM_LEVEL_LIGHT) ? ALARM_LED_ON : ALARM_LED_OFF);
  HAL_GPIO_WritePin(ALARM_HEAVY_Port, ALARM_HEAVY_Pin, (level >= ALARM_LEVEL_HEAVY) ? ALARM_LED_ON : ALARM_LED_OFF);
}

void Alarm_Init(void)
{
  Alarm_GpioInit();
  alarm_level = ALARM_LEVEL_NONE;
  alarm_until_ms = 0U;
  Alarm_ApplyOutputs(ALARM_LEVEL_NONE);
}

void Alarm_Trigger(AlarmLevel_t level)
{
  if (level == ALARM_LEVEL_NONE)
  {
    alarm_level = ALARM_LEVEL_NONE;
    alarm_until_ms = 0U;
    Alarm_ApplyOutputs(ALARM_LEVEL_NONE);
    return;
  }

  if ((level >= alarm_level) || (HAL_GetTick() >= alarm_until_ms))
  {
    alarm_level = level;
    Alarm_ApplyOutputs(level);
  }

  alarm_until_ms = HAL_GetTick() + ALARM_HOLD_MS;
}

void Alarm_Task(void)
{
  if ((alarm_level != ALARM_LEVEL_NONE) && (HAL_GetTick() >= alarm_until_ms))
  {
    alarm_level = ALARM_LEVEL_NONE;
    Alarm_ApplyOutputs(ALARM_LEVEL_NONE);
  }
}

AlarmLevel_t Alarm_GetLevel(void)
{
  return alarm_level;
}
