/*
 * alarm.h
 *
 * Two-level LED alarm output.
 */

#ifndef ALARM_H_
#define ALARM_H_

#include "main.h"

typedef enum
{
  ALARM_LEVEL_NONE = 0,
  ALARM_LEVEL_LIGHT = 1,
  ALARM_LEVEL_HEAVY = 2
} AlarmLevel_t;

void Alarm_Init(void);
void Alarm_Trigger(AlarmLevel_t level);
void Alarm_Task(void);
AlarmLevel_t Alarm_GetLevel(void);

#endif /* ALARM_H_ */
