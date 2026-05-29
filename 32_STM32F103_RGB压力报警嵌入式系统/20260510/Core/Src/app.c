/*
 * app.c
 *
 * Pressure event detection and alarm state machine.
 */

#include "app.h"
#include "alarm.h"
#include "pressure_sensor.h"

#define APP_SAMPLE_PERIOD_MS          20U
#define APP_DECISION_WINDOW_MS        160U
#define APP_BASELINE_SAMPLES          32U
#define APP_LIGHT_THRESHOLD_DEFAULT   120U
#define APP_HEAVY_THRESHOLD_DEFAULT   500U

typedef enum
{
  APP_PRESSURE_RELEASED = 0,
  APP_PRESSURE_CANDIDATE,
  APP_PRESSURE_ACTIVE
} AppPressureState_t;

static uint32_t next_sample_ms = 0U;
static uint32_t decision_until_ms = 0U;
static uint16_t last_pressure_raw = 0U;
static uint16_t pressure_baseline_raw = 0U;
static uint16_t pressure_delta_raw = 0U;
static uint16_t pressure_peak_raw = 0U;
static uint16_t pressure_peak_delta = 0U;
static AppPressureState_t pressure_state = APP_PRESSURE_RELEASED;

volatile uint16_t g_app_debug_pressure_raw = 0U;
volatile uint16_t g_app_debug_pressure_baseline = 0U;
volatile uint16_t g_app_debug_pressure_delta = 0U;
volatile uint16_t g_app_debug_pressure_peak = 0U;
volatile uint16_t g_app_debug_pressure_peak_delta = 0U;
volatile uint16_t g_app_debug_light_threshold = APP_LIGHT_THRESHOLD_DEFAULT;
volatile uint16_t g_app_debug_heavy_threshold = APP_HEAVY_THRESHOLD_DEFAULT;
volatile uint16_t g_app_debug_release_threshold = APP_LIGHT_THRESHOLD_DEFAULT - PRESSURE_SENSOR_RELEASE_MARGIN;
volatile uint8_t g_app_debug_pressure_state = APP_PRESSURE_RELEASED;
volatile uint8_t g_app_debug_alarm_level = ALARM_LEVEL_NONE;
volatile uint32_t g_app_debug_sample_count = 0U;

static void App_UpdateDebug(void)
{
  g_app_debug_pressure_raw = last_pressure_raw;
  g_app_debug_pressure_baseline = pressure_baseline_raw;
  g_app_debug_pressure_delta = pressure_delta_raw;
  g_app_debug_pressure_peak = pressure_peak_raw;
  g_app_debug_pressure_peak_delta = pressure_peak_delta;
  g_app_debug_pressure_state = (uint8_t)pressure_state;
  g_app_debug_alarm_level = (uint8_t)Alarm_GetLevel();
  g_app_debug_sample_count++;
}

static uint16_t App_GetPressureDelta(uint16_t raw, uint16_t baseline)
{
  if (raw >= baseline)
  {
    return (uint16_t)(raw - baseline);
  }

  return (uint16_t)(baseline - raw);
}

static uint16_t App_CalibratePressureBaseline(void)
{
  uint32_t sum = 0U;

  for (uint32_t i = 0U; i < APP_BASELINE_SAMPLES; i++)
  {
    sum += PressureSensor_ReadFiltered();
    HAL_Delay(5);
  }

  return (uint16_t)(sum / APP_BASELINE_SAMPLES);
}

static uint16_t App_GetReleaseThreshold(void)
{
  if (g_app_debug_light_threshold > PRESSURE_SENSOR_RELEASE_MARGIN)
  {
    return (uint16_t)(g_app_debug_light_threshold - PRESSURE_SENSOR_RELEASE_MARGIN);
  }

  return 0U;
}

static void App_StartCandidate(uint32_t now)
{
  pressure_state = APP_PRESSURE_CANDIDATE;
  decision_until_ms = now + APP_DECISION_WINDOW_MS;
  pressure_peak_raw = last_pressure_raw;
  pressure_peak_delta = pressure_delta_raw;
}

static void App_TriggerFromPeak(void)
{
  if (pressure_peak_delta >= g_app_debug_heavy_threshold)
  {
    Alarm_Trigger(ALARM_LEVEL_HEAVY);
  }
  else
  {
    Alarm_Trigger(ALARM_LEVEL_LIGHT);
  }

  pressure_state = APP_PRESSURE_ACTIVE;
}

void App_Init(void)
{
  PressureSensor_Init();
  Alarm_Init();
  HAL_Delay(200);
  pressure_baseline_raw = App_CalibratePressureBaseline();
  next_sample_ms = HAL_GetTick();
  decision_until_ms = 0U;
  last_pressure_raw = pressure_baseline_raw;
  pressure_delta_raw = 0U;
  pressure_peak_raw = pressure_baseline_raw;
  pressure_peak_delta = 0U;
  pressure_state = APP_PRESSURE_RELEASED;
  g_app_debug_pressure_raw = pressure_baseline_raw;
  g_app_debug_pressure_baseline = pressure_baseline_raw;
  g_app_debug_pressure_delta = 0U;
  g_app_debug_pressure_peak = pressure_baseline_raw;
  g_app_debug_pressure_peak_delta = 0U;
  g_app_debug_release_threshold = App_GetReleaseThreshold();
  g_app_debug_pressure_state = APP_PRESSURE_RELEASED;
  g_app_debug_alarm_level = ALARM_LEVEL_NONE;
  g_app_debug_sample_count = 0U;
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
  pressure_delta_raw = App_GetPressureDelta(last_pressure_raw, pressure_baseline_raw);
  g_app_debug_release_threshold = App_GetReleaseThreshold();

  if (pressure_state == APP_PRESSURE_RELEASED)
  {
    pressure_peak_raw = last_pressure_raw;
    pressure_peak_delta = pressure_delta_raw;

    if (pressure_delta_raw >= g_app_debug_heavy_threshold)
    {
      Alarm_Trigger(ALARM_LEVEL_HEAVY);
      pressure_state = APP_PRESSURE_ACTIVE;
    }
    else if (pressure_delta_raw >= g_app_debug_light_threshold)
    {
      App_StartCandidate(now);
    }
  }
  else if (pressure_state == APP_PRESSURE_CANDIDATE)
  {
    if (pressure_delta_raw > pressure_peak_delta)
    {
      pressure_peak_raw = last_pressure_raw;
      pressure_peak_delta = pressure_delta_raw;
    }

    if (pressure_delta_raw < g_app_debug_release_threshold)
    {
      pressure_state = APP_PRESSURE_RELEASED;
      pressure_peak_raw = last_pressure_raw;
      pressure_peak_delta = pressure_delta_raw;
    }
    else if (pressure_peak_delta >= g_app_debug_heavy_threshold)
    {
      Alarm_Trigger(ALARM_LEVEL_HEAVY);
      pressure_state = APP_PRESSURE_ACTIVE;
    }
    else if ((int32_t)(now - decision_until_ms) >= 0)
    {
      App_TriggerFromPeak();
    }
  }
  else
  {
    if (pressure_delta_raw < g_app_debug_release_threshold)
    {
      pressure_state = APP_PRESSURE_RELEASED;
      pressure_peak_raw = last_pressure_raw;
      pressure_peak_delta = pressure_delta_raw;
    }
    else if (pressure_delta_raw >= g_app_debug_heavy_threshold)
    {
      pressure_peak_raw = last_pressure_raw;
      pressure_peak_delta = pressure_delta_raw;
      Alarm_Trigger(ALARM_LEVEL_HEAVY);
    }
  }

  App_UpdateDebug();
}

uint16_t App_GetLastPressureRaw(void)
{
  return last_pressure_raw;
}
