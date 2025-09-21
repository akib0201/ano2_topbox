#ifndef __CO2_SENSOR_PORT_H
#define __CO2_SENSOR_PORT_H

#include "stm32f4xx_hal.h"

void InitCo2SensorPort(void);
void Co2SensorSendUart(uint8_t *sendArray,uint8_t sendCount);

#endif