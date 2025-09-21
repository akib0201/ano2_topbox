#include "date_time.h"
#include <string.h>

// global variables
RTC_HandleTypeDef hrtc;
dateTime_t curDateTime;

void InitialiseRTC(void)
{
	
/* RTC init function */

 // RTC_AlarmTypeDef sAlarm;

    /**Initialize RTC and set the Time and Date 
    */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  HAL_RTC_Init(&hrtc);

 
    /**Enable the Alarm A 
    */
//  sAlarm.AlarmTime.Hours = 0x0;
//  sAlarm.AlarmTime.Minutes = 0x0;
//  sAlarm.AlarmTime.Seconds = 0x0;
//  sAlarm.AlarmTime.SubSeconds = 0x0;
//  sAlarm.AlarmTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
//  sAlarm.AlarmTime.StoreOperation = RTC_STOREOPERATION_RESET;
//  sAlarm.AlarmMask = RTC_ALARMMASK_NONE;
//  sAlarm.AlarmSubSecondMask = RTC_ALARMSUBSECONDMASK_ALL;
//  sAlarm.AlarmDateWeekDaySel = RTC_ALARMDATEWEEKDAYSEL_DATE;
//  sAlarm.AlarmDateWeekDay = 0x1;
//  sAlarm.Alarm = RTC_ALARM_A;
//  HAL_RTC_SetAlarm(&hrtc, &sAlarm, FORMAT_BCD);
}



void SetDateTime(dateTime_t *dateTime)
{
  RTC_DateTypeDef sDate;
	RTC_TimeTypeDef sTime;
  
  sTime.Hours = dateTime->hours;
	sTime.Minutes = dateTime->mins;
	sTime.Seconds = dateTime->secs;
	sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
	sTime.StoreOperation = RTC_STOREOPERATION_RESET;
	HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);

	sDate.WeekDay = RTC_WEEKDAY_MONDAY;
	sDate.Month = dateTime->month;
	sDate.Date = dateTime->date;
	sDate.Year = dateTime->year;
	HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
}

dateTime_t* GetDateTime(void)
{
	RTC_DateTypeDef sdatestructureget;
	RTC_TimeTypeDef stimestructureget;
	/* Get the RTC current time */
	HAL_RTC_GetTime(&hrtc, (RTC_TimeTypeDef *)&stimestructureget, RTC_FORMAT_BIN);
	curDateTime.hours = stimestructureget.Hours;
	curDateTime.mins = stimestructureget.Minutes;
	curDateTime.secs = stimestructureget.Seconds;
	
	/* Get the RTC current Date */
	HAL_RTC_GetDate(&hrtc, (RTC_DateTypeDef *)&sdatestructureget, RTC_FORMAT_BIN);
	curDateTime.date = sdatestructureget.Date;
	curDateTime.month = sdatestructureget.Month;
	curDateTime.year = sdatestructureget.Year;
	
	return(&curDateTime);
}

void LoadDateTime(dateTime_t *dtTime)
{
	GetDateTime();
	memcpy(dtTime,&curDateTime,sizeof(dateTime_t));
}