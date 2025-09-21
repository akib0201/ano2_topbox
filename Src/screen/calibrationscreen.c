#include "calibrationscreengui.h"
#include "calibrationscreen.h"
#include "setcalibrationscreen.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "imgResources.h"
#include "homescreen.h"
#include "windowmanager.h"
#include "keyboardscreen.h"
#include <stdlib.h>
#include "HDC1080.h"
#include <string.h>
#include "setvallimit.h"
#include "analogsensors.h"
#include "outputcontrol.h"
#include "mapping.h"
#include "sensorconfig.h"
#include "controller.h"
#include "calibrationval.h"
#include "settingsscreen.h"


const uint8_t* tempCalibrationStr = "CALIBRATE      TEMPERATURE";
const uint8_t* tempUnitStr = "Deg. Cel.";

const uint8_t* humidCalibrationStr = "CALIBRATE      HUMIDITY";
const uint8_t* humidUnitStr = "% RH";

const uint8_t* oxygenCalibrationStr = "CALIBRATE      OXYGEN";
const uint8_t* oxygenUnitStr = "%";

const uint8_t* chmbrPrsrCalibrationStr = "CALIBRATE      PRESSURE";
const uint8_t* chmbrPrsrUnitStr = "kPA";

const uint8_t* o2CylinderCalibrationStr = "CALIBRATE      O2      LINE      PRESSURE";
const uint8_t* o2CylinderUnitStr = "kPA";

const uint8_t* n2CylinderCalibrationStr = "CALIBRATE      N2      LINE      PRESSURE";
const uint8_t* n2CylinderUnitStr = "kPA";

uint8_t tempBuffer[20];
uint8_t updateBuff[20];

void ClearValueUpdateBuffer(void)
{
	memset(tempBuffer,0,sizeof(tempBuffer));
	memset(updateBuff,0,sizeof(updateBuff));
}

uint8_t* updateTemperatureCb(void)
{
	float temperature;
  if(GetTemperature(&temperature) == HDC_1080_SUCCESS)
  {
      
  }
  else
  {
      
  }
  
	
	//check and draw oxygen
	snprintf((char *)tempBuffer,sizeof(tempBuffer),TEMPERATURE_STRING_FORMAT,temperature);
	if(strcmp((const char *)tempBuffer,(const char *)updateBuff) != 0)
	{
		// there is change in temperature value so draw function to be called
		strcpy((char *)updateBuff,(const char *)tempBuffer);
		return updateBuff;
	}
	else
	{
		return NULL;
	}
}

void setTemperatureCb(float setVal)
{
	// calculate the calibration factor with current temperature and set value
	// calculate the calibration factor with current temperature and set value
	float temperature;
        if(setVal < 0)
        {
          return;
        }
  if(GetTemperature(&temperature) == HDC_1080_SUCCESS)
  {
    SetTemperatureCalibrationFactor((setVal/temperature));
  }
}
// Temperature button call back
void calTempPressCb(void)
{
	// show temperature press button
	DrawImage(TEMPERATURE_CALIB_IMG_X,TEMPERATURE_CALIB_IMG_Y,(uint8_t *)gImage_temperature_pressed_calib);
}

void calTempReleaseCb(void)
{
	DrawImage(TEMPERATURE_CALIB_IMG_X,TEMPERATURE_CALIB_IMG_Y,(uint8_t *)gImage_temperature_calib);
	ClearValueUpdateBuffer();
	SetCalibrationDetails(tempCalibrationStr,tempUnitStr,(uint8_t*) tempSetLimitStr,TEMP_SET_MIN,TEMP_SET_MAX,updateTemperatureCb,setTemperatureCb);
	ShowWindow(&setCalibrationWindow);
}

uint8_t* updateOxygenCb(void)
{
	//check and draw oxygen
	snprintf((char *)tempBuffer,sizeof(tempBuffer),OXYGEN_STRING_FORMAT,GetOxygen());
	if(strcmp((const char *)tempBuffer,(const char *)updateBuff) != 0)
	{
		// there is change in temperature value so draw function to be called
		strcpy((char *)updateBuff,(const char *)tempBuffer);
		return updateBuff;
	}
	else 
	{
		return NULL;
	}
}

void setOxygenCb(float setVal)
{
	SetOxygenCalibrationFactor((setVal/GetOxygenWithoutCalibration()));
}

// Oxygen button call back
void calOxygenPressCb(void)
{
	DrawImage(OXYGEN_CALIB_IMG_X,OXYGEN_CALIB_IMG_Y,(uint8_t *)gImage_oxygen_pressed_calib);
}

void calOxygenReleaseCb(void)
{
//	DrawImage(OXYGEN_CALIB_IMG_X,OXYGEN_CALIB_IMG_Y,(uint8_t *)gImage_oxygen_calib);
//	ClearValueUpdateBuffer();
//	SetCalibrationDetails(oxygenCalibrationStr,oxygenUnitStr,(uint8_t*) o2SetLimitStr,O2_SET_MIN,O2_SET_MAX,updateOxygenCb,setOxygenCb);
//	ShowWindow(&setCalibrationWindow);
}

uint8_t* updateHumidityCb(void)
{
	float humidity;
  uint8_t humidityInt;
  
  if(GetHumidity(&humidity) == HDC_1080_SUCCESS)
  {
  }
  
	humidityInt = (uint8_t)humidity;
	//check and draw oxygen
	snprintf((char *)tempBuffer,sizeof(tempBuffer),HUMIDITY_STRING_FORMAT,humidityInt);
	if(strcmp((const char *)tempBuffer,(const char *)updateBuff) != 0)
	{
		// there is change in temperature value so draw function to be called
		strcpy((char *)updateBuff,(const char *)tempBuffer);
		return updateBuff;
	}
	else
	{
		return NULL;
	}
}

void setHumidityCb(float setVal)
{
	// calculate the calibration factor with current temperature and set value
	float humidity;
        if(setVal > 0)
        {
          if(GetHumidity(&humidity) == HDC_1080_SUCCESS)
          {
            SetHumidityCalibrationFactor((setVal/humidity));
          }
        }
	
}

// humidity button call back
void calHumidityPressCb(void)
{
	DrawImage(HUMIDITY_CALIB_IMG_X,HUMIDITY_CALIB_IMG_Y,(uint8_t *)gImage_humidity_pressed_calib);
}

void calHumidityReleaseCb(void)
{
	DrawImage(HUMIDITY_CALIB_IMG_X,HUMIDITY_CALIB_IMG_Y,(uint8_t *)gImage_humidity_calib);
	ClearValueUpdateBuffer();
	SetCalibrationDetails(humidCalibrationStr,humidUnitStr,(uint8_t*) humidSetLimitStr,HUMID_SET_MIN,HUMID_SET_MAX,updateHumidityCb,setHumidityCb);
	ShowWindow(&setCalibrationWindow);
}


uint8_t* updateChamberPressureCb(void)
{
	//check and draw oxygen
	snprintf((char *)tempBuffer,sizeof(tempBuffer),PRESSURE_STRING_FORMAT,GetChamberPressure());
	if(strcmp((const char *)tempBuffer,(const char *)updateBuff) != 0)
	{
		// there is change in temperature value so draw function to be called
		strcpy((char *)updateBuff,(const char *)tempBuffer);
		return updateBuff;
	}
	else 
	{
		return NULL;
	}
}

void setChamberPressureCb(float setVal)
{
  if(setVal < 0)
  {
    SetChamberPressureCalibrationFactor(1.0);
  }
  else
  {
    SetChamberPressureCalibrationFactor((setVal/GetChamberPressureWithoutCalibration()));
  }
  
}

// chamber pressure button call back
void calChamberPressurePressCb(void)
{
	DrawImage(CHAMBER_PRESSURE_CALIB_IMG_X,CHAMBER_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_chamber_pressure_pressed);
}

void calChamberPressureReleaseCb(void)
{
	DrawImage(CHAMBER_PRESSURE_CALIB_IMG_X,CHAMBER_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_chamber_presure);
	ClearValueUpdateBuffer();
	SetCalibrationDetails(chmbrPrsrCalibrationStr,chmbrPrsrUnitStr,(uint8_t*) prsrSetLimitStr,PRSR_SET_MIN,PRSR_SET_MAX,updateChamberPressureCb,setChamberPressureCb);
	ShowWindow(&setCalibrationWindow);
}


uint8_t* updateO2CylinderCb(void)
{
	//check and draw oxygen
	snprintf((char *)tempBuffer,sizeof(tempBuffer),LINE_PRSR_STRING_FORMAT,GetO2Pressure());
	if(strcmp((const char *)tempBuffer,(const char *)updateBuff) != 0)
	{
		// there is change in temperature value so draw function to be called
		strcpy((char *)updateBuff,(const char *)tempBuffer);
		return updateBuff;
	}
	else 
	{
		return NULL;
	}
}

void setO2CylinderCb(float setVal)
{
  if(setVal > 0)
  {
      SetO2CylinderCalFactor((setVal/GetO2PressureWithoutCalibration()));
  }
}

// oxygen cylider pressure button call back
void calOxygenCylinderPressurePressCb(void)
{
	DrawImage(O2_LINE_PRESSURE_CALIB_IMG_X,O2_LINE_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_o2_line_pressure_presses_calib);
}

void calOxygenCylinderPressureReleaseCb(void)
{
	DrawImage(O2_LINE_PRESSURE_CALIB_IMG_X,O2_LINE_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_o2_line_pressure_calib);
	ClearValueUpdateBuffer();
	SetCalibrationDetails(o2CylinderCalibrationStr,o2CylinderUnitStr,(uint8_t*) o2CylinderSetLimitStr,O2_CYLINDER_PRSR_MIN,O2_CYLINDER_PRSR_MAX,updateO2CylinderCb,setO2CylinderCb);
	ShowWindow(&setCalibrationWindow);
}


uint8_t* updateN2CylinderCb(void)
{
	//check and draw oxygen
	snprintf((char *)tempBuffer,sizeof(tempBuffer),LINE_PRSR_STRING_FORMAT,GetN2Pressure());
	if(strcmp((const char *)tempBuffer,(const char *)updateBuff) != 0)
	{
		// there is change in temperature value so draw function to be called
		strcpy((char *)updateBuff,(const char *)tempBuffer);
		return updateBuff;
	}
	else 
	{
		return NULL;
	}
}

void setN2CylinderCb(float setVal)
{
  if(setVal > 0)
  {
      SetN2CylinderCalibrationFactor((setVal/GetN2PressureWithoutCalibration()));
  }
  
}
// nitrogen cylinder pressure button call back
void calNitrogenCylinderPressurePressCb(void)
{
	DrawImage(N2_LINE_PRESSURE_CALIB_IMG_X,N2_LINE_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_n2_line_pressure_pressed_calib);
}

void calNitrogenCylinderPressureReleaseCb(void)
{
	DrawImage(N2_LINE_PRESSURE_CALIB_IMG_X,N2_LINE_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_n2_line_pressure_calib);
	ClearValueUpdateBuffer();
	SetCalibrationDetails(n2CylinderCalibrationStr,n2CylinderUnitStr,(uint8_t*) n2CylinderSetLimitStr,N2_CYLINDER_PRSR_MIN,N2_CYLINDER_PRSR_MAX,updateN2CylinderCb,setN2CylinderCb);
	ShowWindow(&setCalibrationWindow);
}


void backBtnCalibPressCb(void)
{
    
}

void backBtnCalibReleaseCb(void)
{
    ShowWindow(&settingsWindow);
}

void ShowCalibrationScreen(void)
{
	LCD_Clear(CALIBRATION_SCREEN_BG_COLOR);
	SetFont(&arial_34ptFontInfo);
	SetColor(CALIBRATION_SCREEN_BG_COLOR,CALIBRATION_LBL_FG_COLOR);
	DrawString(CALIBTARION_SETTING_TEXT_X,CALIBTARION_SETTING_TEXT_Y,"CALIBRATION SETTINGS");
	
	DrawImage(TEMPERATURE_CALIB_IMG_X,TEMPERATURE_CALIB_IMG_Y,(uint8_t *)gImage_temperature_calib);
	DrawImage(HUMIDITY_CALIB_IMG_X,HUMIDITY_CALIB_IMG_Y,(uint8_t *)gImage_humidity_calib);
//	DrawImage(OXYGEN_CALIB_IMG_X,OXYGEN_CALIB_IMG_Y,(uint8_t *)gImage_oxygen_calib);
	DrawImage(CHAMBER_PRESSURE_CALIB_IMG_X,CHAMBER_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_chamber_presure);
	DrawImage(O2_LINE_PRESSURE_CALIB_IMG_X,O2_LINE_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_o2_line_pressure_calib);
	DrawImage(N2_LINE_PRESSURE_CALIB_IMG_X,N2_LINE_PRESSURE_CALIB_IMG_Y,(uint8_t *)gImage_n2_line_pressure_calib);
	DrawImage(BACK_CALIB_IMG_X,BACK_CALIB_IMG_Y,(uint8_t *)gImage_back);
	
}

void SetCalibrationScreen(void)
{
	AddButton(BACK_CALIB_IMG_X, BACK_CALIB_IMG_Y,BACK_CALIB_IMG_W,BACK_CALIB_IMG_H,&backBtnCalibPressCb,&backBtnCalibReleaseCb,NULL);
	AddButton(TEMPERATURE_CALIB_IMG_X, TEMPERATURE_CALIB_IMG_Y,COMMON_CALIB_IMG_W,COMMON_CALIB_IMG_H,&calTempPressCb,&calTempReleaseCb,NULL);
	AddButton(HUMIDITY_CALIB_IMG_X, HUMIDITY_CALIB_IMG_Y,COMMON_CALIB_IMG_W,COMMON_CALIB_IMG_H,&calHumidityPressCb,&calHumidityReleaseCb,NULL);
	//AddButton(OXYGEN_CALIB_IMG_X, OXYGEN_CALIB_IMG_Y,COMMON_CALIB_IMG_W,COMMON_CALIB_IMG_H,&calOxygenPressCb,&calOxygenReleaseCb,NULL);
	AddButton(CHAMBER_PRESSURE_CALIB_IMG_X, CHAMBER_PRESSURE_CALIB_IMG_Y,COMMON_CALIB_IMG_W,COMMON_CALIB_IMG_H,&calChamberPressurePressCb,&calChamberPressureReleaseCb,NULL);
	AddButton(O2_LINE_PRESSURE_CALIB_IMG_X, O2_LINE_PRESSURE_CALIB_IMG_Y,COMMON_CALIB_IMG_W,COMMON_CALIB_IMG_H,&calOxygenCylinderPressurePressCb,&calOxygenCylinderPressureReleaseCb,NULL);
	AddButton(N2_LINE_PRESSURE_CALIB_IMG_X, N2_LINE_PRESSURE_CALIB_IMG_Y,COMMON_CALIB_IMG_W,COMMON_CALIB_IMG_H,&calNitrogenCylinderPressurePressCb,&calNitrogenCylinderPressureReleaseCb,NULL);
}

void TaskCalibrationScreen(void)
{

}

void HideCalibrationScreen(void)
{
	
}

window_t calibrationWindow = 
{
	'\0',
	ShowCalibrationScreen,
	SetCalibrationScreen,
	TaskCalibrationScreen,
	HideCalibrationScreen
};