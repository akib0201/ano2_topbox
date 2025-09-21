#include "datetimesettings.h"
#include "datetimesettingsgui.h"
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
#include <string.h>
#include "setvallimit.h"
#include "analogsensors.h"
#include "outputcontrol.h"
#include "mapping.h"
#include "sensorconfig.h"
#include "controller.h"
#include "calibrationval.h"
#include "settingsscreen.h"
#include "datetimesettings.h"
#include "datetimesettingsgui.h"
#include "date_time.h"

dateTime_t setDateTime;
uint8_t tempDisplayBuff[10];
typedef enum
{
	DT_KEYBOARD_NOT_SHOWN,
	DT_KEY_SET_DATE,
	DT_KEY_SET_MONTH,
	DT_KEY_SET_YEAR,
	DT_KEY_SET_HOUR,
	DT_KEY_SET_MIN,
	DT_KEY_SET_SEC
}dateTimeSetKeyboardState_t;

dateTimeSetKeyboardState_t dateTimeSetKeyState = DT_KEYBOARD_NOT_SHOWN;

void DrawSetDate(uint8_t val,uint8_t highlightFlag)
{
	snprintf((char *)tempDisplayBuff,sizeof(tempDisplayBuff),"%02d",val);
	SetFont(&arial_34ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(DT_HIGHLIGHT_VAL_BG_COLOR,DT_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(DT_SET_VAL_BG_COLOR,DT_SET_VAL_FG_COLOR);
	}
	FillRectangle(DATE_DAY_BOX_X+DT_BOX_OUTLINE_W,DATE_DAY_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W));
	DrawStringInCenter(DATE_DAY_BOX_X+DT_BOX_OUTLINE_W,DATE_DAY_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W),tempDisplayBuff);
}

void DrawSetMonth(uint8_t val,uint8_t highlightFlag)
{
	snprintf((char *)tempDisplayBuff,sizeof(tempDisplayBuff),"%02d",val);
	SetFont(&arial_34ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(DT_HIGHLIGHT_VAL_BG_COLOR,DT_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(DT_SET_VAL_BG_COLOR,DT_SET_VAL_FG_COLOR);
	}
	FillRectangle(DATE_MONTH_BOX_X+DT_BOX_OUTLINE_W,DATE_MONTH_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W));
	DrawStringInCenter(DATE_MONTH_BOX_X+DT_BOX_OUTLINE_W,DATE_MONTH_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W),tempDisplayBuff);
}

void DrawSetYear(uint8_t val,uint8_t highlightFlag)
{
	snprintf((char *)tempDisplayBuff,sizeof(tempDisplayBuff),"%02d",val);
	SetFont(&arial_34ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(DT_HIGHLIGHT_VAL_BG_COLOR,DT_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(DT_SET_VAL_BG_COLOR,DT_SET_VAL_FG_COLOR);
	}
	FillRectangle(DATE_YEAR_BOX_X+DT_BOX_OUTLINE_W,DATE_YEAR_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W));
	DrawStringInCenter(DATE_YEAR_BOX_X+DT_BOX_OUTLINE_W,DATE_YEAR_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W),tempDisplayBuff);
}

void DrawSetHour(uint8_t val,uint8_t highlightFlag)
{
	snprintf((char *)tempDisplayBuff,sizeof(tempDisplayBuff),"%02d",val);
	SetFont(&arial_34ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(DT_HIGHLIGHT_VAL_BG_COLOR,DT_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(DT_SET_VAL_BG_COLOR,DT_SET_VAL_FG_COLOR);
	}
	FillRectangle(TIME_HOUR_BOX_X+DT_BOX_OUTLINE_W,TIME_HOUR_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W));
	DrawStringInCenter(TIME_HOUR_BOX_X+DT_BOX_OUTLINE_W,TIME_HOUR_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W),tempDisplayBuff);
}

void DrawSetMin(uint8_t val,uint8_t highlightFlag)
{
	snprintf((char *)tempDisplayBuff,sizeof(tempDisplayBuff),"%02d",val);
	SetFont(&arial_34ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(DT_HIGHLIGHT_VAL_BG_COLOR,DT_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(DT_SET_VAL_BG_COLOR,DT_SET_VAL_FG_COLOR);
	}
	FillRectangle(TIME_MINUTE_BOX_X+DT_BOX_OUTLINE_W,TIME_MINUTE_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W));
	DrawStringInCenter(TIME_MINUTE_BOX_X+DT_BOX_OUTLINE_W,TIME_MINUTE_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W),tempDisplayBuff);
}

void DrawSetSec(uint8_t val,uint8_t highlightFlag)
{
	snprintf((char *)tempDisplayBuff,sizeof(tempDisplayBuff),"%02d",val);
	SetFont(&arial_34ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(DT_HIGHLIGHT_VAL_BG_COLOR,DT_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(DT_SET_VAL_BG_COLOR,DT_SET_VAL_FG_COLOR);
	}
	FillRectangle(TIME_SECONDS_BOX_X+DT_BOX_OUTLINE_W,TIME_SECONDS_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W));
	DrawStringInCenter(TIME_SECONDS_BOX_X+DT_BOX_OUTLINE_W,TIME_SECONDS_BOX_Y+DT_BOX_OUTLINE_W,COMMON_BOX_W-(2*DT_BOX_OUTLINE_W),COMMON_BOX_H-(2*DT_BOX_OUTLINE_W),tempDisplayBuff);
}

void keyboardReturnDateTimeCb(uint8_t *result)
{
	uint8_t setval;
	setval = atoi((char *)result);
	switch(dateTimeSetKeyState)
	{
		case DT_KEY_SET_DATE:
			if(setval >= 1 && setval <= 31)
			{
				setDateTime.date = setval;
				DrawSetDate(setDateTime.date,0);
			}
		break;
		
      case DT_KEY_SET_MONTH:
			if(setval >= 1 && setval <= 12)
			{
				setDateTime.month = setval;
				DrawSetMonth(setDateTime.month,0);
			}
		break;
		
		case DT_KEY_SET_YEAR:
			if(setval <= 99)
			{
				setDateTime.year = setval;
				DrawSetYear(setDateTime.year,0);
			}
		break;
		
		case DT_KEY_SET_HOUR:
			if(setval <= 23)
			{
				setDateTime.hours = setval;
				DrawSetHour(setDateTime.hours,0);
			}
		break;
		
		case DT_KEY_SET_MIN:
			if(setval <= 59)
			{
				setDateTime.mins = setval;
				DrawSetMin(setDateTime.mins,0);
			}
		break;
	
		case DT_KEY_SET_SEC:
			if(setval <= 59)
			{
				setDateTime.secs = setval;
				DrawSetSec(setDateTime.secs,0);
			}
		break;
	}
	
}

void setDayPressCb(void)
{
	DrawSetDate(setDateTime.date,1);
}

void setDayReleaseCb(void)
{
	dateTimeSetKeyState = DT_KEY_SET_DATE;
	SetKeyboardDetails("Set Date","1-31",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnDateTimeCb);
	keyboardWindow.parent = &dateTimeSettingsWindow;
	ShowWindow(&keyboardWindow);
}
void setMonthPressCb(void)
{
	DrawSetMonth(setDateTime.month,1);
}
void setMonthReleaseCb(void)
{
      dateTimeSetKeyState = DT_KEY_SET_MONTH;
	  SetKeyboardDetails("Set Month","0-12",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnDateTimeCb);
      keyboardWindow.parent = &dateTimeSettingsWindow;
      ShowWindow(&keyboardWindow);
}
void setYearPressCb(void)
{
	DrawSetYear(setDateTime.year,1);
}
void setYearReleaseCb(void)
{
      dateTimeSetKeyState = DT_KEY_SET_YEAR;
      SetKeyboardDetails("Set Year","0-99",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnDateTimeCb);
      keyboardWindow.parent = &dateTimeSettingsWindow;
      ShowWindow(&keyboardWindow);
}
void setHourPressCb(void)
{
	DrawSetHour(setDateTime.hours,1);
}
void setHourReleaseCb(void)
{
      dateTimeSetKeyState = DT_KEY_SET_HOUR;
	  SetKeyboardDetails("Set Hour","00-23",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnDateTimeCb);
      keyboardWindow.parent = &dateTimeSettingsWindow;
      ShowWindow(&keyboardWindow);
}
void setMinutePressCb(void)
{
	DrawSetMin(setDateTime.mins,1);
}
void setMinuteReleaseCb(void)
{
      dateTimeSetKeyState = DT_KEY_SET_MIN;
	  SetKeyboardDetails("Set Minute","0-59",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnDateTimeCb);
      keyboardWindow.parent = &dateTimeSettingsWindow;
      ShowWindow(&keyboardWindow);
}
void setSecondPressCb(void)
{
	DrawSetSec(setDateTime.secs,1);
}
void setSecondReleaseCb(void)
{
      dateTimeSetKeyState = DT_KEY_SET_SEC;
	  SetKeyboardDetails("Set Second","0-59",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnDateTimeCb);
      keyboardWindow.parent = &dateTimeSettingsWindow;
      ShowWindow(&keyboardWindow);
}

void saveDtPressCb(void)
{
	
}

void saveDtReleaseCb(void)
{
	SetDateTime(&setDateTime);
	ShowWindow(&settingsWindow);
}

void cancelDtPressCb(void)
{
	DrawImage(SET_DT_CANCEL_IMG_X,SET_DT_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_pressed_calib_set);
}

void cancelDtReleaseCb(void)
{
	ShowWindow(&settingsWindow);
}

void DrawDateTimeSetScreen(void)
{
	dateTime_t *curDateTim;
	LCD_Clear(DATE_TIME_SCREEN_BG_COLOR);
	SetFont(&arial_34ptFontInfo);
	SetColor(DATE_TIME_SCREEN_BG_COLOR,DATE_TIME_LBL_FG_COLOR);
	DrawString(DATE_TIME_SETTING_TEXT_X,DATE_TIME_SETTING_TEXT_Y,"DATE & TIME SETTINGS");

	DrawRectangle(DATE_DAY_BOX_X, DATE_DAY_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,DT_BOX_OUTLINE_W);
	DrawRectangle(DATE_MONTH_BOX_X, DATE_MONTH_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,DT_BOX_OUTLINE_W);
	DrawRectangle(DATE_YEAR_BOX_X, DATE_YEAR_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,DT_BOX_OUTLINE_W);
	DrawRectangle(TIME_HOUR_BOX_X, TIME_HOUR_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,DT_BOX_OUTLINE_W);
	DrawRectangle(TIME_MINUTE_BOX_X, TIME_MINUTE_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,DT_BOX_OUTLINE_W);
	DrawRectangle(TIME_SECONDS_BOX_X, TIME_SECONDS_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,DT_BOX_OUTLINE_W);

	SetColor(DATE_TIME_SCREEN_BG_COLOR,BLACK);
	DrawString(DATE_LBL_X,DATE_LBL_Y,"DATE:");
	DrawString(TIME_LBL_X,TIME_LBL_Y,"TIME:");
	DrawStringInCenter((DATE_DAY_BOX_X+COMMON_BOX_W),DATE_DAY_BOX_Y,(DATE_MONTH_BOX_X-DATE_DAY_BOX_X-COMMON_BOX_W),COMMON_BOX_H,"/");
	DrawStringInCenter((DATE_MONTH_BOX_X+COMMON_BOX_W),DATE_DAY_BOX_Y,(DATE_YEAR_BOX_X-DATE_MONTH_BOX_X-COMMON_BOX_W),COMMON_BOX_H,"/");

	DrawStringInCenter((TIME_HOUR_BOX_X+COMMON_BOX_W),TIME_HOUR_BOX_Y,(TIME_MINUTE_BOX_X-TIME_HOUR_BOX_X-COMMON_BOX_W),COMMON_BOX_H,":");
	DrawStringInCenter((TIME_MINUTE_BOX_X+COMMON_BOX_W),TIME_HOUR_BOX_Y,(TIME_SECONDS_BOX_X-TIME_MINUTE_BOX_X-COMMON_BOX_W),COMMON_BOX_H,":");

		
	//Save & Cancel imagesize
	DrawImage(SET_DT_SAVE_IMG_X,SET_DT_SAVE_IMG_Y,(uint8_t *)gImage_save_calib_set);
	DrawImage(SET_DT_CANCEL_IMG_X,SET_DT_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_calib_set);
	
	curDateTim = GetDateTime();
	setDateTime.date = curDateTim->date,
	setDateTime.month = curDateTim->month,
	setDateTime.year = curDateTim->year,
	setDateTime.hours = curDateTim->hours,
	setDateTime.mins = curDateTim->mins,
	setDateTime.secs = curDateTim->secs,
	DrawSetDate(setDateTime.date,0);
	DrawSetMonth(setDateTime.month,0);
	DrawSetYear(setDateTime.year,0);
	DrawSetHour(setDateTime.hours,0);
	DrawSetMin(setDateTime.mins,0);
	DrawSetSec(setDateTime.secs,0);
}

void DrawDateTimeKeyboardRegion()
{
			
	//Save & Cancel imagesize
	DrawImage(SET_DT_SAVE_IMG_X,SET_DT_SAVE_IMG_Y,(uint8_t *)gImage_save_calib_set);
	DrawImage(SET_DT_CANCEL_IMG_X,SET_DT_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_calib_set);
}

void ShowDateTimeSettingsScreen(void)
{
	if(dateTimeSetKeyState == DT_KEYBOARD_NOT_SHOWN)
	{
		DrawDateTimeSetScreen();
	}
	else
	{
		DrawDateTimeKeyboardRegion();
		dateTimeSetKeyState = DT_KEYBOARD_NOT_SHOWN;
	}
}

void SetDateTimeSettingsScreen(void)
{
	AddButton(DATE_DAY_BOX_X, DATE_DAY_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,&setDayPressCb,&setDayReleaseCb,NULL);
	AddButton(DATE_MONTH_BOX_X, DATE_MONTH_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,&setMonthPressCb,&setMonthReleaseCb,NULL);
	AddButton(DATE_YEAR_BOX_X, DATE_YEAR_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,&setYearPressCb,&setYearReleaseCb,NULL);
	AddButton(TIME_HOUR_BOX_X, TIME_HOUR_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,&setHourPressCb,&setHourReleaseCb,NULL);
	AddButton(TIME_MINUTE_BOX_X, TIME_MINUTE_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,&setMinutePressCb,&setMinuteReleaseCb,NULL);
	AddButton(TIME_SECONDS_BOX_X, TIME_SECONDS_BOX_Y,COMMON_BOX_W,COMMON_BOX_H,&setSecondPressCb,&setSecondReleaseCb,NULL);
  AddButton(SET_DT_SAVE_IMG_X, SET_DT_SAVE_IMG_Y,SET_DT_SAVE_IMG_W,SET_DT_SAVE_IMG_H,&saveDtPressCb,&saveDtReleaseCb,NULL);
	AddButton(SET_DT_CANCEL_IMG_X, SET_DT_CANCEL_IMG_Y,SET_DT_CANCEL_IMG_W,SET_DT_CANCEL_IMG_H,&cancelDtPressCb,&cancelDtReleaseCb,NULL);
}

void TaskDateTimeSettingsScreen(void)
{

}

void HideDateTimeSettingsScreen(void)
{
	
}

window_t dateTimeSettingsWindow = 
{
	'\0',
	ShowDateTimeSettingsScreen,
	SetDateTimeSettingsScreen,
	TaskDateTimeSettingsScreen,
	HideDateTimeSettingsScreen
};