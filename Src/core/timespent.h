#ifndef __TIME_SPENT_H
#define __TIME_SPENT_H
#include "stm32f4xx_hal.h"

uint8_t TimeSpent(uint32_t startTick,uint32_t totalTick);
uint32_t GetStartTime(void);

#endif