#ifndef __CO2_SENSOR_H
#define __CO2_SENSOR_H
#include "co2_sensor_port.h"

typedef enum{
	CO2_SENSOR_FAILURE,
	CO2_SENSOR_NO_RESP,
	CO2_SENSOR_SUCCESS
}co2SensorReturnState_t;

typedef enum
{
	CO2_SENSOR_NO_INIT,
	CO2_VAL_REQUEST,
	CO2_WAIT_FOR_RESPONSE,
	CO2_NOT_RESPONDING
}co2HandlerState_t;

co2SensorReturnState_t InitCo2Sensor(void);
co2SensorReturnState_t GetCo2SensorVal(float *co2Result);
void co2SensorHandler(void);

#endif