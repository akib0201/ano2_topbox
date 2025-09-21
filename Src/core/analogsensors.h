#ifndef __ANALOG_SENSORS_H
#define __ANALOG_SENSORS_H

#include "stm32f4xx_hal.h"

void InitialiseAnalogSensors(void);

// should be called after every fixed interval
void ReadAnalogSensors(void);
float GetOxygen(void);
float GetChamberPressure(void);
float GetO2Pressure(void);
float GetN2Pressure(void);

float GetOxygenWithoutCalibration(void);
float GetChamberPressureWithoutCalibration(void);
float GetO2PressureWithoutCalibration(void);
float GetN2PressureWithoutCalibration(void);

uint16_t GetOxygenAdcVal(void);
void LoadOxygenMaxVal(float val);

typedef enum
{
  WATER_LEVEL_EMPTY,
  WATER_LEVEL_HALF,
  WATER_LEVEL_FULL
}waterLevel_t;
#define WATER_LEVEL_EMPTY_ADC_VAL               916
#define WATER_LEVEL_MEDIUM_ADC_VAL              1365
#define WATER_LEVEL_FULL_ADC_VAL                2048
#define WATER_LEVEL_FULL_WITHOUT_MEDIUM_ADC_VAL 1180
#define WATER_LEVEL_THRESHOLD           60
waterLevel_t GetWaterLevel(void);

#endif