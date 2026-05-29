/*
 * alarm.c
 *
 * Uses a 4-pin RGB module on STM32F103C8T6:
 * R=PB0, G=PB1, B=PB10, D=common pin.
 */

#include "alarm.h"

#define ALARM_HOLD_MS              2000U

/*
 * Most 4-pin RGB modules with R/G/B/D labels use D as the common cathode.
 * Keep this as 1 when D is connected to GND and high level turns a color on.
 * Change to 0 when D is connected to 3.3V and low level turns a color on.
 */
#define RGB_COMMON_CATHODE         1U

#if RGB_COMMON_CATHODE
#define RGB_ON_LEVEL               GPIO_PIN_SET
#define RGB_OFF_LEVEL              GPIO_PIN_RESET
#else
#define RGB_ON_LEVEL               GPIO_PIN_RESET
#define RGB_OFF_LEVEL              GPIO_PIN_SET
#endif

#define RGB_R_Pin                  GPIO_PIN_0
#define RGB_R_Port                 GPIOB
#define RGB_G_Pin                  GPIO_PIN_1
#define RGB_G_Port                 GPIOB
#define RGB_B_Pin                  GPIO_PIN_10
#define RGB_B_Port                 GPIOB

static AlarmLevel_t alarm_level = ALARM_LEVEL_NONE;
static uint32_t alarm_until_ms = 0U;

static void Alarm_GpioInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOB_CLK_ENABLE();

  HAL_GPIO_WritePin(RGB_R_Port, RGB_R_Pin, RGB_OFF_LEVEL);
  HAL_GPIO_WritePin(RGB_G_Port, RGB_G_Pin, RGB_OFF_LEVEL);
  HAL_GPIO_WritePin(RGB_B_Port, RGB_B_Pin, RGB_OFF_LEVEL);

  GPIO_InitStruct.Pin = RGB_R_Pin | RGB_G_Pin | RGB_B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void Alarm_SetColor(GPIO_PinState red, GPIO_PinState green, GPIO_PinState blue)
{
  HAL_GPIO_WritePin(RGB_R_Port, RGB_R_Pin, red);
  HAL_GPIO_WritePin(RGB_G_Port, RGB_G_Pin, green);
  HAL_GPIO_WritePin(RGB_B_Port, RGB_B_Pin, blue);
}

static void Alarm_ApplyOutputs(AlarmLevel_t level)
{
  switch (level)
  {
    case ALARM_LEVEL_LIGHT:
      Alarm_SetColor(RGB_OFF_LEVEL, RGB_ON_LEVEL, RGB_OFF_LEVEL);
      break;

    case ALARM_LEVEL_HEAVY:
      Alarm_SetColor(RGB_ON_LEVEL, RGB_OFF_LEVEL, RGB_OFF_LEVEL);
      break;

    case ALARM_LEVEL_NONE:
    default:
      Alarm_SetColor(RGB_OFF_LEVEL, RGB_OFF_LEVEL, RGB_OFF_LEVEL);
      break;
  }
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
