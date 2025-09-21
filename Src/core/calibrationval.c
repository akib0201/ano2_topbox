#include "calibrationval.h"
#include "memoryapi.h"

float tempCalibrationFactor = TEMP_DEFAULT_CALIB_FACTOR;
float humidCalibrationFactor = HUMID_DEFAULT_CALIB_FACTOR;
float oxygenCalibrationFactor = OXYGEN_DEFAULT_CALIB_FACTOR;
float chmbrPrsrCalibrationFactor = CHMBR_PRSR_DEFAULT_CALIB_FACTOR;
float o2CylinCalibrationFactor = O2_CYLIN_DEFAULT_CALIB_FACTOR;
float n2CylinCalibrationFactor = N2_CYLIN_DEFAULT_CALIB_FACTOR;

calibrationMemory_t *calibMem;
void LoadCalibrationFactorFromMemory(void)
{
	//TODO read from memory and load if there is no data in memory then load the default values
  calibMem = GetCalibrationMemory();
}

// getter method
float GetTemperatureCalibrationFactor(void)
{
	return calibMem->temperature;
}

float GetHumidityCalibrationFactor(void)
{
	return calibMem->humidity;
}

float GetOxygenCalibrationFactor(void)
{
	return calibMem->oxygen;
}

float GetChamberPressureCalibrationFactor(void)
{
	return calibMem->pressure;
}

float GetO2CylinderCalFactor(void)
{
	return calibMem->o2LinePressure;
}

float GetN2CylinderCalibrationFactor(void)
{
	return calibMem->n2LinePressure;
}

// setter method
void SetTemperatureCalibrationFactor(float setVal)
{
	calibMem->temperature = setVal;
        SaveCalibrationInMemory(calibMem);
}

void SetHumidityCalibrationFactor(float setVal)
{
	calibMem->humidity = setVal;
        SaveCalibrationInMemory(calibMem);
}

void SetOxygenCalibrationFactor(float setVal)
{
	calibMem->oxygen = setVal;
        SaveCalibrationInMemory(calibMem);
}

void SetChamberPressureCalibrationFactor(float setVal)
{
	calibMem->pressure = setVal;
        SaveCalibrationInMemory(calibMem);
}

void SetO2CylinderCalFactor(float setVal)
{
	calibMem->o2LinePressure = setVal;
        SaveCalibrationInMemory(calibMem);
}

void SetN2CylinderCalibrationFactor(float setVal)
{
	calibMem->n2LinePressure = setVal;
        SaveCalibrationInMemory(calibMem);
}