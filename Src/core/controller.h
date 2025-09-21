#ifndef __CONTROLLER_H
#define __CONTROLLER_H
#include "outputcontrol.h"
#include "displayformat.h"
#include "logger.h"
#include "analogsensors.h"
typedef void (*drawCB_t)(uint8_t *str);
typedef void (*cylinderLvlCb_t)(uint16_t cylinderLevel,uint16_t color);
typedef void (*btnDrawCb_t)(outputState_t outputState);

void SetTemperatureDrawCb(drawCB_t fnPtr);
void SetHumidityDrawCb(drawCB_t fnPtr);
void SetOxygenDrawCb(drawCB_t fnPtr);
void SetPressureDrawCb(drawCB_t fnPtr);
void SetCo2DrawCb(drawCB_t fnPtr);
void SetStatusMsgDrawCb(drawCB_t fnPtr);
void SetO2CylinderLevelDrawCb(cylinderLvlCb_t fnPtr);
void SetN2CylinderLevelDrawCb(cylinderLvlCb_t fnPtr);
void SetCO2CylinderLevelDrawCb(cylinderLvlCb_t fnPtr);
void SetBulb1DrawCb(btnDrawCb_t fnPtr);
void SetBulb2DrawCb(btnDrawCb_t fnPtr);
void SetSocketDrawCb(btnDrawCb_t fnPtr);
void SetInterlockPurgeDrawCb(btnDrawCb_t fnPtr);
void SetMainPurgeDrawCb(btnDrawCb_t fnPtr);
void SetWaterLevelDrawCb(void (*fnPtr)(waterLevel_t level));

// set set points
void SetOxygenSetPoint(float oxygenSet);
void SetTemperatureSetPoint(float temperatureSet);
void SetPressureSetPoint(float prsrSet);
void SetHumiditySetPoint(uint8_t humSet);
void SetCo2SetPoint(float co2Set);

// get set points
float GetOxygenSetPoint(void);
float GetTemperatureSetPoint(void);
float GetPressureSetPoint(void);
uint8_t GetHumiditySetPoint(void);

float GetCo2SetPoint(void);

void ControlMainPurge(void);
void ControlInterlockPurge(void);
void ControlBulb1Btn(void);
void ControlBulb2Btn(void);
void ControlSocketBtn(void);

void UpdateAllDrawables(void);
void StartController(void);
void Controller(void);
void StopController(void);
void UpdateLogData(loggingMemory_t *currentLog);

#define CYLINDER_LVL_H					108


#define TEMP_CONTROL_THRESHOLD     		0.3
#define OXYGEN_CONTROL_THRESHOLD    	0.1
#define PRESSURE_CONTROL_THRESHOLD  	0.03
#define HUMIDITY_CONTROL_THRESHOLD    2

#define CO2_CONTROL_THRESHOLD           0.2
#define HUMIDITY_SET_POINT            45

#endif

/*

uint8_t *GetCurrentOxygen(void);
uint8_t *GetCurrentPressure(void);
uint8_t *GetCurrentTemperature(void);
uint8_t *GetCurrentHumidity(void);
*/