#ifndef __DATE_TIME_H
#define __DATE_TIME_H
#include "stm32f4xx_hal.h"

typedef __packed struct
{
	uint8_t date;
	uint8_t month;
	uint8_t year;
	uint8_t hours;
	uint8_t mins;
	uint8_t secs;
}dateTime_t;

void SetDateTime(dateTime_t *dateTime);
dateTime_t* GetDateTime(void);
void InitialiseRTC(void);
void LoadDateTime(dateTime_t *dtTime);
#endif
