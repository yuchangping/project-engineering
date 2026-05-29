/*
 * app.h
 *
 * Application scheduler for FSR pressure alarm.
 */

#ifndef APP_H_
#define APP_H_

#include "main.h"

void App_Init(void);
void App_Run(void);
uint16_t App_GetLastPressureRaw(void);

extern volatile uint16_t g_app_debug_pressure_raw;
extern volatile uint16_t g_app_debug_pressure_baseline;
extern volatile uint16_t g_app_debug_pressure_delta;
extern volatile uint16_t g_app_debug_pressure_peak;
extern volatile uint16_t g_app_debug_pressure_peak_delta;
extern volatile uint16_t g_app_debug_light_threshold;
extern volatile uint16_t g_app_debug_heavy_threshold;
extern volatile uint16_t g_app_debug_release_threshold;
extern volatile uint8_t g_app_debug_pressure_state;
extern volatile uint8_t g_app_debug_alarm_level;
extern volatile uint32_t g_app_debug_sample_count;

#endif /* APP_H_ */
