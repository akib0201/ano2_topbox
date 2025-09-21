#ifndef __SETCALIBRATIONSCREEN_H
#define __SETCALIBRATIONSCREEN_H
#include "windowmanager.h"
extern window_t setCalibrationWindow;
void SetCalibrationDetails(const uint8_t* screenName, const uint8_t* unit, const uint8_t* minMaxStr,float min,float max,uint8_t* (*updateCurrentCb)(void) ,void (*setValueCb)(float setVal));

#endif