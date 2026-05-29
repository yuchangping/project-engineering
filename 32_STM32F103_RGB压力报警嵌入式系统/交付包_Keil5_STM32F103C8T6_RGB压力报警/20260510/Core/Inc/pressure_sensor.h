/*
 * pressure_sensor.h
 *
 * FSR pressure sensor sampling on ADC1 channel 0 (PA0).
 */

#ifndef PRESSURE_SENSOR_H_
#define PRESSURE_SENSOR_H_

#include "main.h"

#define PRESSURE_SENSOR_Pin             WK_UP_Pin
#define PRESSURE_SENSOR_GPIO_Port       WK_UP_GPIO_Port
#define PRESSURE_SENSOR_ADC_MAX          4095U
#define PRESSURE_SENSOR_RELEASE_MARGIN   80U

void PressureSensor_Init(void);
uint16_t PressureSensor_ReadRaw(void);
uint16_t PressureSensor_ReadFiltered(void);

#endif /* PRESSURE_SENSOR_H_ */
