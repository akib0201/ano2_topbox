#include "date_time_screen.h"
#include "date_time.h"
#include "SSD1963.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "string.h"

#define DATE_TIME_REFRESH_INTERVAL	500
uint8_t flagEnable = 0;
uint32_t dateTimeDisplayStartTick = 0;
uint8_t dateString[20];
uint8_t timeString[10];
dateTime_t *currentDateTime;

void EnableDateTimeInScreen(void)
{
	flagEnable = 1;
	DrawDateTimeInScreen();
}

void DisableDateTimeInScreen(void)
{
	flagEnable = 0;
	FillRectangle(DATE_X,DATE_Y,DATE_W,DATE_H);
	FillRectangle(TIME_X,TIME_Y,TIME_W,TIME_H);
	
	// this is done so that the comparison will fail and new data will be loaded
	memset(dateString,0,sizeof(dateString));
	memset(timeString,0,sizeof(timeString));
}

void DrawDateTimeInScreen(void)
{
	uint8_t tempBuff[20];
	currentDateTime = GetDateTime();
	SetFont(&arial_16ptFontInfo);
	SetColor(DATE_BG_COLOR,DATE_FG_COLOR);	
	snprintf((char *)tempBuff,sizeof(tempBuff),DATE_STRING_FORMAT,currentDateTime->date,currentDateTime->month,currentDateTime->year);
	if(strcmp((const char *)tempBuff,(const char *)dateString) != 0)
	{
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)dateString,(const char *)tempBuff);
	  FillRectangle(DATE_X,DATE_Y,DATE_W,DATE_H);
	  DrawStringInCenter(DATE_X,DATE_Y,DATE_W,DATE_H,dateString);
	}
	
	snprintf((char *)tempBuff,sizeof(tempBuff),TIME_STRING_FORMAT,currentDateTime->hours,currentDateTime->mins,currentDateTime->secs);
	if(strcmp((const char *)tempBuff,(const char *)timeString) != 0)
	{
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)timeString,(const char *)tempBuff);
	  FillRectangle(TIME_X,TIME_Y,TIME_W,TIME_H);
	  DrawStringInCenter(TIME_X,TIME_Y,TIME_W,TIME_H,timeString);
	}
}

void UpdateDateTimeInScreen(void)
{
	if(flagEnable == 1)
	{
		if((HAL_GetTick() - dateTimeDisplayStartTick) >= DATE_TIME_REFRESH_INTERVAL)
		{
			DrawDateTimeInScreen();
			dateTimeDisplayStartTick = HAL_GetTick();
		}
	}
}