#include "O2calibscreen.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "imgResources.h"
#include "windowmanager.h"
#include <stdlib.h>
#include <string.h>
#include "setvallimit.h"
#include "HDC1080.h"
#include "analogsensors.h"
#include "outputcontrol.h"
#include "mapping.h"
#include "sensorconfig.h"
#include "controller.h"
#include "memoryapi.h"
#include "date_time_screen.h"
#include "timespent.h"
#include "settingsscreen.h"

#define O2_CALIB_WARNING_L1_MSG	"NOTE:    BEFORE    STARTING    REMOVE    HAND    GLOVES    FROM    UNIT"
#define O2_CALIB_WARNING_L2_MSG	"      SO    ATMOSPHERIC    AIR    CAN    PASS    INSIDE    THE    UNIT"

#define O2_CALIBRATION_TIME_SEC		(60*25)

#define NUM_LOADING_IMG			8

typedef enum{
	O2_CALIB_IDLE,
	O2_CALIB_START,
	O2_CALIB_STOP,
	O2_CALIB_RESET_TO_FAC
}o2CalibState_t;

o2CalibState_t o2CalibState = O2_CALIB_IDLE;
uint32_t o2CalibStartTick = 0;
uint16_t o2CalibSecCounter = 0;

const unsigned char *loadingImg[NUM_LOADING_IMG] = {gImage_loading_icon1,gImage_loading_icon2,gImage_loading_icon3,gImage_loading_icon4,
									gImage_loading_icon5,gImage_loading_icon6,gImage_loading_icon7,gImage_loading_icon8};
void DrawProgressBar(void)
{
	SetColor(O2_CALIB_PRG_OUTLINE_BG_COLOR,O2_CALIB_PRG_OUTLINE_FG_COLOR);
	DrawRectangle(O2_CALIB_PRG_BAR_OUT_LINE_X,O2_CALIB_PRG_BAR_OUT_LINE_Y,O2_CALIB_PRG_BAR_OUT_LINE_W,O2_CALIB_PRG_BAR_OUT_LINE_H,1);
	SetColor(O2_CALIB_PRG_BAR_BG_COLOR,O2_CALIB_PRG_BAR_BG_COLOR);
	FillRectangle(O2_CALIB_PRG_BAR_X,O2_CALIB_PRG_BAR_Y,O2_CALIB_PRG_BAR_W,O2_CALIB_PRG_BAR_H);
}

void UpdateProgressBar(uint8_t percent)
{
	uint16_t width;
	uint8_t progressBuff[10];
	width = (percent * O2_CALIB_PRG_BAR_W)/100;
	SetColor(O2_CALIB_PRG_BAR_FG_COLOR,O2_CALIB_PRG_BAR_FG_COLOR);
	FillRectangle(O2_CALIB_PRG_BAR_X,O2_CALIB_PRG_BAR_Y,width,O2_CALIB_PRG_BAR_H);
	
  SetColor(O2_CALIB_PRG_PERCENT_BG_COLOR,O2_CALIB_PRG_PERCENT_BG_COLOR);
  FillRectangle(O2_CALIB_PRG_PERCENT_X,O2_CALIB_PRG_PERCENT_Y,O2_CALIB_PRG_PERCENT_W,O2_CALIB_PRG_PERCENT_H);
	SetColor(O2_CALIB_PRG_PERCENT_BG_COLOR,O2_CALIB_PRG_PERCENT_FG_COLOR);
	snprintf((char *)progressBuff,sizeof(progressBuff),"%d %%",percent);
	DrawStringInCenter(O2_CALIB_PRG_PERCENT_X,O2_CALIB_PRG_PERCENT_Y,O2_CALIB_PRG_PERCENT_W,O2_CALIB_PRG_PERCENT_H,progressBuff);	
	
}
#define LOADING_IMG_REFRESH_MS		200
void DrawLoading(void)
{
	static uint8_t currentImag = 0;
	static uint32_t startTick = 0;
	
	if(TimeSpent(startTick,LOADING_IMG_REFRESH_MS))
	{
		startTick = GetStartTime();
		DrawImage(O2_CALIB_LOADING_X,O2_CALIB_LOADING_Y,(uint8_t *)loadingImg[currentImag]);
		currentImag++;
		if(currentImag == NUM_LOADING_IMG)
		{
			currentImag = 0;
		}
	}
	
}
void DrawO2CalibScreen(void)
{
	calibrationO2Memory_t *mem;
  uint8_t timeDisplayBuff[100];
  LCD_Clear(O2_CALIB_SCREEN_BG_COLOR);
	
	SetFont(&arial_34ptFontInfo);
	SetColor(O2_CALIB_SCREEN_BG_COLOR,O2_CALIB_SCREEN_FG_COLOR);
	DrawStringInCenter(O2_CALIB_LBL_X,O2_CALIB_LBL_Y,O2_CALIB_LBL_W,O2_CALIB_LBL_H,"OXYGEN    AUTO    CALIBRATION");
	
	SetFont(&arial_16ptFontInfo);
	SetColor(O2_CALIB_WARNING_BG_COLOR,O2_CALIB_WARNING_FG_COLOR);
	DrawStringInCenter(O2_CALIB_WARNING_L1_X,O2_CALIB_WARNING_L1_Y,O2_CALIB_WARNING_L1_W,O2_CALIB_WARNING_L1_H,O2_CALIB_WARNING_L1_MSG);
	DrawStringInCenter(O2_CALIB_WARNING_L2_X,O2_CALIB_WARNING_L2_Y,O2_CALIB_WARNING_L2_W,O2_CALIB_WARNING_L2_H,O2_CALIB_WARNING_L2_MSG);
	
  
  mem = GetO2CalibrationMemory();
  snprintf((char *)timeDisplayBuff,sizeof(timeDisplayBuff),"Last Calibrated : %02d/%02d/%02d    %02d:%02d",mem->timestamp.date,mem->timestamp.month,mem->timestamp.year,mem->timestamp.hours,mem->timestamp.mins);
  
	SetFont(&arial_16ptFontInfo);
	SetColor(O2_CALIB_LAST_CALIB_BG_COLOR,O2_CALIB_LAST_CALIB_FG_COLOR);
	DrawStringInCenter(O2_CALIB_LAST_CALIB_X,O2_CALIB_LAST_CALIB_Y,O2_CALIB_LAST_CALIB_W,O2_CALIB_LAST_CALIB_H,timeDisplayBuff);
	
	DrawImage(O2_CALIB_START_X,O2_CALIB_START_Y,(uint8_t *)gImage_HC_start);
	DrawImage(O2_CALIB_RESET_TO_FAC_X,O2_CALIB_RESET_TO_FAC_Y,(uint8_t *)gImage_reset_factory_o2_auto_calib);
	DrawImage(O2_CALIB_BACK_BTN_X,O2_CALIB_BACK_BTN_Y,(uint8_t *)gImage_back);
	
}

void ShowO2CalibScreen(void)
{
	DrawO2CalibScreen();
	o2CalibState = O2_CALIB_IDLE;
}

void o2CalibBackBtnPressCb(void)
{
	
}

void o2CalibBackBtnReleaseCb(void)
{
	ShowWindow(&settingsWindow);
}

void o2CalibStartBtnPressCb(void)
{
	
}

void o2CalibStartBtnReleaseCb(void)
{
	if(o2CalibState != O2_CALIB_START)
	{
		o2CalibState = O2_CALIB_START;
		DrawImage(O2_CALIB_START_X,O2_CALIB_START_Y,(uint8_t *)gImage_HC_stop);
		DrawProgressBar();
		o2CalibStartTick = GetStartTime();
		o2CalibSecCounter = 0;
	}
	else
	{
		// show message box 
		o2CalibState = O2_CALIB_IDLE;
		DrawO2CalibScreen();
	}
}

void UpdateOxygenVal(uint8_t val)
{
  calibrationO2Memory_t *mem;
  mem = GetO2CalibrationMemory();
  if(val == 1)
  {
    mem->oxygenFullVal = GetOxygenAdcVal();
    LoadDateTime(&mem->timestamp);
    SaveO2CalibrationInMemory(mem);
  }
  else
  {
    SaveDefaultO2Calibration();
  }
}

void TaskO2CalibScreen(void)
{
	if(o2CalibState == O2_CALIB_START)
	{
		DrawLoading();
		if(TimeSpent(o2CalibStartTick,1000))
		{
			o2CalibStartTick = GetStartTime();
			o2CalibSecCounter++;
			//convert second to percent to display
			UpdateProgressBar((o2CalibSecCounter*100)/O2_CALIBRATION_TIME_SEC);
			if(o2CalibSecCounter == O2_CALIBRATION_TIME_SEC)
			{
				o2CalibSecCounter = 0;
				o2CalibState = O2_CALIB_IDLE;
				
				// update the oxygen higher reading
				UpdateOxygenVal(1);
				// draw default o2 calib screen
				DrawO2CalibScreen();
			}
		}
	}
	
}

void o2CalibResetBtnPressCb(void)
{
	UpdateOxygenVal(0);
}

void o2CalibResetBtnReleaseCb(void)
{
	
  DrawO2CalibScreen();
}

void SetO2CalibScreen(void)
{
	AddButton(O2_CALIB_BACK_BTN_X, O2_CALIB_BACK_BTN_Y,O2_CALIB_BACK_BTN_W,O2_CALIB_BACK_BTN_H,&o2CalibBackBtnPressCb,&o2CalibBackBtnReleaseCb,NULL);
	AddButton(O2_CALIB_START_X, O2_CALIB_START_Y,O2_CALIB_START_W,O2_CALIB_START_H,&o2CalibStartBtnPressCb,&o2CalibStartBtnReleaseCb,NULL);
	AddButton(O2_CALIB_RESET_TO_FAC_X, O2_CALIB_RESET_TO_FAC_Y,O2_CALIB_RESET_TO_FAC_W,O2_CALIB_RESET_TO_FAC_H,&o2CalibResetBtnPressCb,&o2CalibResetBtnReleaseCb,NULL);
}


void HideO2CalibScreen(void)
{
	
}


window_t O2CalibWindow = 
{
	'\0',
	ShowO2CalibScreen,
	SetO2CalibScreen,
	TaskO2CalibScreen,
	HideO2CalibScreen
};
