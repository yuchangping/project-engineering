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

#endif /* APP_H_ */
