/*
 * app.c
 *
 * Pressure event detection and alarm state machine.
 */

#include "app.h"
#include "alarm.h"
#include "pressure_sensor.h"

#define APP_SAMPLE_PERIOD_MS          20U
#define APP_LIGHT_THRESHOLD           1200U
#define APP_HEAVY_THRESHOLD           2400U
#define APP_RELEASE_THRESHOLD         (APP_LIGHT_THRESHOLD - PRESSURE_SENSOR_RELEASE_MARGIN)

typedef enum
{
  APP_PRESSURE_RELEASED = 0,
  APP_PRESSURE_ACTIVE
} AppPressureState_t;

static uint32_t next_sample_ms = 0U;
static uint16_t last_pressure_raw = 0U;
static AppPressureState_t pressure_state = APP_PRESSURE_RELEASED;

void App_Init(void)
{
  PressureSensor_Init();
  Alarm_Init();
  next_sample_ms = HAL_GetTick();
  last_pressure_raw = 0U;
  pressure_state = APP_PRESSURE_RELEASED;
}

void App_Run(void)
{
  uint32_t now = HAL_GetTick();

  Alarm_Task();

  if ((int32_t)(now - next_sample_ms) < 0)
  {
    return;
  }

  next_sample_ms = now + APP_SAMPLE_PERIOD_MS;
  last_pressure_raw = PressureSensor_ReadFiltered();

  if (pressure_state == APP_PRESSURE_RELEASED)
  {
    if (last_pressure_raw >= APP_HEAVY_THRESHOLD)
    {
      Alarm_Trigger(ALARM_LEVEL_HEAVY);
      pressure_state = APP_PRESSURE_ACTIVE;
    }
    else if (last_pressure_raw >= APP_LIGHT_THRESHOLD)
    {
      Alarm_Trigger(ALARM_LEVEL_LIGHT);
      pressure_state = APP_PRESSURE_ACTIVE;
    }
  }
  else
  {
    if (last_pressure_raw < APP_RELEASE_THRESHOLD)
    {
      pressure_state = APP_PRESSURE_RELEASED;
    }
    else if (last_pressure_raw >= APP_HEAVY_THRESHOLD)
    {
      Alarm_Trigger(ALARM_LEVEL_HEAVY);
    }
  }
}

uint16_t App_GetLastPressureRaw(void)
{
  return last_pressure_raw;
}
