#ifndef __MEMORY_API_H
#define __MEMORY_API_H
#include "stm32f4xx_hal.h"
#include "date_time.h"
#define HYPOXIC_MEM_SEC_NUM	0

#include "analogsensors.h"
#include "sensorconfig.h"

/* create structure to be stored for hypoxic screen */
typedef __packed struct   
{
	float oxygenSetPoint;
	float pressureSetPoint;
	float temperatureSetPoint;
	float humiditySetPoint;
  float co2SetPoint;
	uint16_t checksum;
}hypoxicMemory_t;


#define HYPOXIC_CYLE_MEM_SEC_NUM	1
typedef __packed struct
{
	//uint8_t validSetPoint1;
	float oxygenSetPoint1;
	float pressureSetPoint1;
	float temperatureSetPoint1;
	float humiditySetPoint1;
    float co2SetPoint1;
	uint8_t hourSetPoint1;
	uint8_t minSetPoint1;
	uint8_t secSetPoint1;
	
	//uint8_t validSetPoint2;
	float oxygenSetPoint2;
	float pressureSetPoint2;
	float temperatureSetPoint2;
	float humiditySetPoint2;
    float co2SetPoint2;
	uint8_t hourSetPoint2;
	uint8_t minSetPoint2;
	uint8_t secSetPoint2;
	
	//uint8_t validSetPoint3;
	float oxygenSetPoint3;
	float pressureSetPoint3;
	float temperatureSetPoint3;
	float humiditySetPoint3;
    float co2SetPoint3;
	uint8_t hourSetPoint3;
	uint8_t minSetPoint3;
	uint8_t secSetPoint3;
	
	//uint8_t validSetPoint4;
	float oxygenSetPoint4;
	float pressureSetPoint4;
	float temperatureSetPoint4;
	float humiditySetPoint4;
    float co2SetPoint4;
	uint8_t hourSetPoint4;
	uint8_t minSetPoint4;
	uint8_t secSetPoint4;
	
	//uint8_t validSetPoint5;
	float oxygenSetPoint5;
	float pressureSetPoint5;
	float temperatureSetPoint5;
	float humiditySetPoint5;
    float co2SetPoint5;
	uint8_t hourSetPoint5;
	uint8_t minSetPoint5;
	uint8_t secSetPoint5;
	uint16_t checksum;
}hypoxicCycleMemory_t;

#define CALIBRATION_MEM_SEC_NUM	2
typedef __packed struct
{
	float oxygen;
	float pressure;
	float temperature;
	float humidity;
	float o2LinePressure;
	float n2LinePressure;
	uint16_t checksum;
}calibrationMemory_t;

#define SYS_SETTING_SEC_NUM	3
typedef __packed struct
{
	float o2LinePressureFullVal;
	float o2LinePressureEmptyVal;
	float o2LinePressureWarningVal;
	float n2LinePressureFullVal;
	float n2LinePressureEmptyVal;
	float n2LinePressureWarningVal;
	float interlockPurgeTimeInSeconds;
	float oxygenControlThreshold;
	float pressureControlThreshold;
	float temperatureControlThreshold;
	float humidityControlThreshold;
	float logIntervalInMinutes;
        uint8_t machineRunningStatus;
	uint16_t checksum;
}systemSettingMemory_t;

#define CALIB_O2_SEC_NUM	4
typedef __packed struct
{
  uint16_t oxygenFullVal;
  dateTime_t timestamp;
  uint16_t checksum;
}calibrationO2Memory_t;

hypoxicMemory_t *GetHypoxicMemory(void);
void SaveHypoxicInMemory(hypoxicMemory_t *hypoxic);
hypoxicCycleMemory_t *GetHypoxicCycleMemory(void);
void SaveHypoxicCycleInMemory(hypoxicCycleMemory_t *hypoxicCycle);
calibrationMemory_t *GetCalibrationMemory(void);
void SaveCalibrationInMemory(calibrationMemory_t *calib);
systemSettingMemory_t *GetSystemSettingMemory(void);
void SaveSystemSettingsInMemory(systemSettingMemory_t *system);

calibrationO2Memory_t *GetO2CalibrationMemory(void);
void SaveO2CalibrationInMemory(calibrationO2Memory_t *calib);
void SaveDefaultO2Calibration(void);

void InitialiseAppMemory(void);

#endif
