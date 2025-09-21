#include "setcalibrationscreengui.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "imgResources.h"
#include "homescreen.h"
#include "windowmanager.h"
#include "keyboardscreen.h"
#include <stdlib.h>
#include <string.h>
#include "setvallimit.h"
#include "HDC1080.h"
#include "analogsensors.h"
#include "outputcontrol.h"
#include "mapping.h"
#include "sensorconfig.h"
#include "controller.h"
#include "setcalibrationscreen.h"
#include "calibrationscreen.h"
#define CURRENT_VAL_UPDATE_INTERVAL			1000

const uint8_t* calibrationScreenName;
const uint8_t* calibrationUnit;
const uint8_t* calibrationMinMax;
float calibrationMin;
float calibrationMax;
uint8_t* (*calibrationUpdateCb)(void);
void (*calibrationSetCb)(float setVal);

float setCalibVal;
uint8_t flagValSet = 0;
uint32_t updateValStartTick;
static uint8_t flagKeyboardShown = 0;

void SetCalibrationDetails(const uint8_t* screenName, const uint8_t* unit, const uint8_t* minMaxStr,float min,float max,uint8_t* (*updateCurrentCb)(void) ,void (*setValueCb)(float setVal))
{
	calibrationScreenName = screenName;
	calibrationUnit = unit;
	calibrationMinMax = minMaxStr;
	calibrationMin = min;
	calibrationMax = max;
	calibrationUpdateCb = updateCurrentCb;
	calibrationSetCb = setValueCb;
}

void DrawCurrentValue(uint8_t* val)
{
	SetColor(SET_CALIB_CURRENT_VALUE_BG_COLOR,SET_CALIB_CURRENT_VALUE_FG_COLOR);
	FillRectangle(SET_CALIB_CURRENT_VALUE_BOX_X,SET_CALIB_CURRENT_VALUE_BOX_Y,SET_CALIB_CURRENT_VALUE_BOX_W,SET_CALIB_CURRENT_VALUE_BOX_H);
	SetFont(&arial_34ptFontInfo);
	SetColor(SET_CALIB_CURRENT_VALUE_BG_COLOR,SET_CALIB_CURRENT_VALUE_FG_COLOR);
	DrawStringInCenter(SET_CALIB_CURRENT_VALUE_BOX_X,SET_CALIB_CURRENT_VALUE_BOX_Y,SET_CALIB_CURRENT_VALUE_BOX_W,SET_CALIB_CURRENT_VALUE_BOX_H,val);
}

void DrawSetValue(uint8_t* val)
{
	SetColor(SET_CALIB_SET_VALUE_BG_COLOR,SET_CALIB_SET_VALUE_FG_COLOR);
	FillRectangle(SET_CALIB_SET_VALUE_BOX_X,SET_CALIB_SET_VALUE_BOX_Y,SET_CALIB_SET_VALUE_BOX_W,SET_CALIB_SET_VALUE_BOX_H);
	SetFont(&arial_34ptFontInfo);
	SetColor(SET_CALIB_CURRENT_VALUE_BG_COLOR,SET_CALIB_CURRENT_VALUE_FG_COLOR);
	DrawStringInCenter(SET_CALIB_SET_VALUE_BOX_X,SET_CALIB_SET_VALUE_BOX_Y,SET_CALIB_SET_VALUE_BOX_W,SET_CALIB_SET_VALUE_BOX_H,val);
}

void setValCalibPressCb(void)
{
	
}
void calibKeyReturnCb(uint8_t *result)
{
	float setVal;
	setVal = atof((char *)result);
	if(setVal != 0)
	{
		if(calibrationMin <= setVal  && calibrationMax >= setVal)
		{
			setCalibVal = setVal;
			flagValSet = 1;
			DrawSetValue(result);
		}
	}
}
void setValCalibReleaseCb(void)
{
	SetKeyboardDetails((unsigned char *)calibrationScreenName,(uint8_t *)calibrationMinMax,KEY_NO_SYMBOL,KEY_FLOAT,calibKeyReturnCb);
	keyboardWindow.parent = &setCalibrationWindow;
	flagKeyboardShown = 1;
	ShowWindow(&keyboardWindow);
}

void saveCalibPressCb(void)
{
	//DrawImage(SET_CALIB_SAVE_IMG_X,SET_CALIB_SAVE_IMG_Y,(uint8_t *)gImage_save_pressed_calib_set);
}

void saveCalibReleaseCb(void)
{
	if(flagValSet)
	{
		calibrationSetCb(setCalibVal);
	}
	ShowWindow(&calibrationWindow);
}

void cancelCalibPressCb(void)
{
	DrawImage(SET_CALIB_CANCEL_IMG_X,SET_CALIB_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_pressed_calib_set);
}

void cancelCalibReleaseCb(void)
{
  calibrationSetCb(-1.0);
  ShowWindow(&calibrationWindow);
}

void DrawSetCalibrationScreen(void)
{
	// draw label
	// add button for save, cancel and set values
	LCD_Clear(SET_CALIBRATION_SCREEN_BG_COLOR);
	
	//Draw rectangle
	SetColor(SET_CALIB_MAIN_RECTANGLE_BG_COLOR,SET_CALIB_MAIN_RECTANGLE_FG_COLOR);
	FillRectangle(SET_CALIBRATION_MAIN_RECTANGLE_X,SET_CALIBRATION_MAIN_RECTANGLE_Y,SET_CALIBRATION_MAIN_RECTANGLE_W,SET_CALIBRATION_MAIN_RECTANGLE_H);
	
	//Main Label
	SetFont(&arial_34ptFontInfo);
	SetColor(SET_CALIB_LBL_BG_COLOR,SET_CALIB_LBL_FG_COLOR);
	DrawStringInCenter(SET_CALIB_LBL_X,SET_CALIB_LBL_Y,SET_CALIB_LBL_W,SET_CALIB_LBL_H,(unsigned char *)calibrationScreenName);
	
	//Draw current value rectangle
	SetColor(SET_CALIB_CURRENT_VALUE_BG_COLOR,SET_CALIB_CURRENT_VALUE_FG_COLOR);
	FillRectangle(SET_CALIB_CURRENT_VALUE_BOX_X,SET_CALIB_CURRENT_VALUE_BOX_Y,SET_CALIB_CURRENT_VALUE_BOX_W,SET_CALIB_CURRENT_VALUE_BOX_H);
	
	//Draw set value rectangle
	SetColor(SET_CALIB_SET_VALUE_BG_COLOR,SET_CALIB_SET_VALUE_FG_COLOR);
	FillRectangle(SET_CALIB_SET_VALUE_BOX_X,SET_CALIB_SET_VALUE_BOX_Y,SET_CALIB_SET_VALUE_BOX_W,SET_CALIB_SET_VALUE_BOX_H);
	
	//Unit of current value & name
	SetFont(&arial_16ptFontInfo);
	SetColor(SET_CALIB_CURRENT_VALUE_LBL_BG_COLOR,SET_CALIB_CURRENT_VALUE_LBL_FG_COLOR);
	DrawString(SET_CALIB_CURRENT_VALUE_BOX_UNIT_X,SET_CALIB_CURRENT_VALUE_BOX_UNIT_Y,(unsigned char *)calibrationUnit);
	DrawString(SET_CALIB_CURRENT_VALUE_LBL_X,SET_CALIB_CURRENT_VALUE_LBL_Y,"CURRENT VALUE");
	
	//Unit of set value & name
	DrawString(SET_CALIB_SET_VALUE_BOX_UNIT_X,SET_CALIB_SET_VALUE_BOX_UNIT_Y,(unsigned char *)calibrationUnit);
	DrawString(SET_CALIB_SET_VALUE_LBL_X,SET_CALIB_SET_VALUE_LBL_Y,"SET VALUE");
	DrawSetValue("---");
	
	//Save & Cancel imagesize
	DrawImage(SET_CALIB_SAVE_IMG_X,SET_CALIB_SAVE_IMG_Y,(uint8_t *)gImage_save_calib_set);
	DrawImage(SET_CALIB_CANCEL_IMG_X,SET_CALIB_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_calib_set);

	flagValSet = 0;
}

void DrawSetCalibrationKeyboardRegion(void)
{
	//Save & Cancel imagesize
	DrawImage(SET_CALIB_SAVE_IMG_X,SET_CALIB_SAVE_IMG_Y,(uint8_t *)gImage_save_calib_set);
	DrawImage(SET_CALIB_CANCEL_IMG_X,SET_CALIB_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_calib_set);
}

void ShowSetCalibrationScreen(void)
{
	if(flagKeyboardShown == 0)
	{
		DrawSetCalibrationScreen();
	}
	else
	{
		DrawSetCalibrationKeyboardRegion();
		flagKeyboardShown = 0;
	}
	updateValStartTick = 0;
}

void SetSetCalibrationScreen(void)
{
	// add button for save, cancel and set values
	AddButton(SET_CALIB_SAVE_IMG_X, SET_CALIB_SAVE_IMG_Y,SET_CALIB_SAVE_IMG_W,SET_CALIB_SAVE_IMG_H,&saveCalibPressCb,&saveCalibReleaseCb,NULL);
	AddButton(SET_CALIB_CANCEL_IMG_X, SET_CALIB_CANCEL_IMG_Y,SET_CALIB_CANCEL_IMG_W,SET_CALIB_CANCEL_IMG_H,&cancelCalibPressCb,&cancelCalibReleaseCb,NULL);
	AddButton(SET_CALIB_SET_VALUE_BOX_X,SET_CALIB_SET_VALUE_BOX_Y,SET_CALIB_SET_VALUE_BOX_W,SET_CALIB_SET_VALUE_BOX_H,&setValCalibPressCb,&setValCalibReleaseCb,NULL);
}

void TaskSetCalibrationScreen(void)
{
	uint8_t* currentVal;
	// update screen every one val every one second
	if(HAL_GetTick() - updateValStartTick >= CURRENT_VAL_UPDATE_INTERVAL)
	{
		updateValStartTick = HAL_GetTick();
		currentVal = calibrationUpdateCb();
		if(currentVal != NULL)
		{
			// Draw current values
			DrawCurrentValue(currentVal);
		}
	}
}

void HideSetCalibrationScreen(void)
{
	
}

window_t setCalibrationWindow = 
{
	'\0',
	ShowSetCalibrationScreen,
	SetSetCalibrationScreen,
	TaskSetCalibrationScreen,
	HideSetCalibrationScreen
};