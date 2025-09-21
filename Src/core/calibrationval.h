#ifndef __CALIBRATIONVAL_H
#define __CALIBRATIONVAL_H

#define TEMP_DEFAULT_CALIB_FACTOR			1
#define HUMID_DEFAULT_CALIB_FACTOR			1
#define OXYGEN_DEFAULT_CALIB_FACTOR			1
#define CHMBR_PRSR_DEFAULT_CALIB_FACTOR		1
#define N2_CYLIN_DEFAULT_CALIB_FACTOR		1
#define O2_CYLIN_DEFAULT_CALIB_FACTOR		1

void LoadCalibrationFactorFromMemory(void);

float GetTemperatureCalibrationFactor(void);
float GetHumidityCalibrationFactor(void);
float GetOxygenCalibrationFactor(void);
float GetChamberPressureCalibrationFactor(void);
float GetO2CylinderCalFactor(void);
float GetN2CylinderCalibrationFactor(void);

void SetTemperatureCalibrationFactor(float setVal);
void SetHumidityCalibrationFactor(float setVal);
void SetOxygenCalibrationFactor(float setVal);
void SetChamberPressureCalibrationFactor(float setVal);
void SetO2CylinderCalFactor(float setVal);
void SetN2CylinderCalibrationFactor(float setVal);

#endif