#include "hypoxiccyclescreen.h"
#include "hypoxiscreengui.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "imgResources.h"
#include "homescreen.h"
#include "windowmanager.h"
#include "keyboardscreen.h"
#include "hypoxicscreen.h"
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
#include "hypoxicCycle.h"
uint8_t flagAnoxic = 0;
typedef enum{
	HYPOXIC_CYCLE_1 = 1,
	HYPOXIC_CYCLE_2,
	HYPOXIC_CYCLE_3,
	HYPOXIC_CYCLE_4,
	HYPOXIC_CYCLE_CONT,
}hypoxicCycleNum_t;

typedef enum{
	HYPOXIC_CYCLE_SCREEN,
	HC_KEYBOARD_SCREEN,
	HC_SETVAL_SCREEN
}hypoxicCycleScreenState_t;
hypoxicCycleScreenState_t hypoxicCycleScreenState = HYPOXIC_CYCLE_SCREEN;
uint8_t hcSetHumid = 0;
uint8_t hcSetPrsr = 0;

#define HC_SET_VAL_X    240
#define HC_SET_VAL_Y    72
#define HC_SET_VAL_W    140
#define HC_SET_VAL_H    50

#define HC_START_X      411
#define HC_START_Y      72
#define HC_START_W      140
#define HC_START_H      50

hypoxicCycleMemory_t* cycleSetPoints;
uint8_t hypoxicCycleStart = 0;
uint8_t tempBuff3[20]; /**> will be used for converting int or float to ascii to store result*/
hypoxicCycleNum_t currentCycleNum = HYPOXIC_CYCLE_1;
static uint32_t hypoxicCycleStartTime = 0;
static uint32_t hypoxicCycleONTime = 0;
uint8_t setPointPasswordFlag = 0;

//void DrawHumidityHC(uint8_t *str)
//{
//  SetFont(&arial_34ptFontInfo);
//	SetColor(HYPOXIC_SCREEN_BG_COLOR,HUMIDITY_TEXT_FG_COLOR);
//	FillRectangle(HUM_VAL_TXT_X,HUM_VAL_TXT_Y,HUMIDITY_TEXT_W,HUMIDITY_TEXT_H);
//	DrawStringInCenter(HUM_VAL_TXT_X,HUM_VAL_TXT_Y,HUMIDITY_TEXT_W,HUMIDITY_TEXT_H,str);
//}
/*
void DrawWaterLevelHC(waterLevel_t level)
{
  SetColor(WATER_LVL_BG_COLOR,WATER_LVL_FG_COLOR);
  FillRectangle(WATER_LVL_LBL_X,WATER_LVL_LBL_Y,WATER_LVL_LBL_W,WATER_LVL_LBL_H);
  FillRectangle(WATER_LVL_VAL_X,WATER_LVL_VAL_Y,WATER_LVL_VAL_W,WATER_LVL_VAL_H);
  SetFont(&arial_16ptFontInfo);
  DrawStringInCenter(WATER_LVL_LBL_X,WATER_LVL_LBL_Y,WATER_LVL_LBL_W,WATER_LVL_LBL_H,"TANK LEVEL");
  switch(level)
  {
      case WATER_LEVEL_EMPTY:
        DrawImage(WATER_LVL_ICON_X,WATER_LVL_ICON_X,(uint8_t *)gImage_water_level_empty_blue);
        DrawStringInCenter(WATER_LVL_VAL_X,WATER_LVL_VAL_Y,WATER_LVL_VAL_W,WATER_LVL_VAL_H,"EMPTY");
      break;
      
      case WATER_LEVEL_HALF:
        DrawImage(WATER_LVL_ICON_X,WATER_LVL_ICON_X,(uint8_t *)gImage_water_level_half_blue);
        DrawStringInCenter(WATER_LVL_VAL_X,WATER_LVL_VAL_Y,WATER_LVL_VAL_W,WATER_LVL_VAL_H,"HALF");
      break;
      
      case WATER_LEVEL_FULL:
        DrawImage(WATER_LVL_ICON_X,WATER_LVL_ICON_X,(uint8_t *)gImage_water_level_full_blue);
        DrawStringInCenter(WATER_LVL_VAL_X,WATER_LVL_VAL_Y,WATER_LVL_VAL_W,WATER_LVL_VAL_H,"FULL");
      break;
  }
}
*/

void DrawCurrentCo2HC(uint8_t *str)
{
  SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,CO2_VAL_TXT_FG_COLOR);
	FillRectangle(CO2_VAL_TXT_X,CO2_VAL_TXT_Y,CO2_VAL_TXT_W,CO2_VAL_TXT_H);
	DrawStringInCenter(CO2_VAL_TXT_X,CO2_VAL_TXT_Y,CO2_VAL_TXT_W,CO2_VAL_TXT_H,str);
}

void DrawHumidityValHC(uint8_t *str)
{
	//clear the background region
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,HUMIDITY_VAL_TXT_FG_COLOR);
	FillRectangle(HUMIDITY_VAL_TXT_X,HUMIDITY_VAL_TXT_Y,HUMIDITY_VAL_TXT_W,HUMIDITY_VAL_TXT_H);
	DrawStringInCenter(HUMIDITY_VAL_TXT_X,17,HUMIDITY_VAL_TXT_W,45,str);
}

void DrawCurrentOxygenHC(uint8_t *str)
{
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,O2_VAL_TXT_FG_COLOR);
	FillRectangle(O2_VAL_TXT_X,O2_VAL_TXT_Y,O2_VAL_TXT_W,O2_VAL_TXT_H);
	DrawStringInCenter(O2_VAL_TXT_X,O2_VAL_TXT_Y,O2_VAL_TXT_W,O2_VAL_TXT_H,str);
}

void DrawCurrentPressureHC(uint8_t *str)
{
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,PRSR_VAL_TXT_FG_COLOR);
	FillRectangle(PRSR_VAL_TXT_X,PRSR_VAL_TXT_Y,PRSR_VAL_TXT_W,PRSR_VAL_TXT_H);
	DrawStringInCenter(PRSR_VAL_TXT_X,PRSR_VAL_TXT_Y,PRSR_VAL_TXT_W,PRSR_VAL_TXT_H,str);
}

void DrawCurrentTemperatureHC(uint8_t *str)
{
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,TEMP_VAL_TXT_FG_COLOR);
	FillRectangle(TEMP_VAL_TXT_X,TEMP_VAL_TXT_Y,TEMP_VAL_TXT_W,TEMP_VAL_TXT_H);
	DrawStringInCenter(TEMP_VAL_TXT_X,TEMP_VAL_TXT_Y,TEMP_VAL_TXT_W,TEMP_VAL_TXT_H,str);
}


void DrawOxygenSetHC(uint8_t currentSetpoint)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	snprintf((char *)tempBuff3,sizeof(tempBuff3),OXYGEN_SETPOINT_STRING_FORMAT,GetOxygenSetPoint());
	FillRectangle(O2_SET_VAL_TXT_X,O2_SET_VAL_TXT_Y,O2_SET_VAL_TXT_W,O2_SET_VAL_TXT_H);
	DrawStringInCenter(O2_SET_VAL_TXT_X,O2_SET_VAL_TXT_Y,O2_SET_VAL_TXT_W,O2_SET_VAL_TXT_H,tempBuff3);
	SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	FillRectangle(O2_SET_TXT_X,O2_SET_TXT_Y,O2_SET_TXT_W,O2_SET_TXT_H);
	SetFont(&arial_16ptFontInfo);
	SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	snprintf((char *)tempBuff3,sizeof(tempBuff3),"O2 SET %d",currentSetpoint);
	DrawString(O2_SET_TXT_X,O2_SET_TXT_Y,tempBuff3);
}

void DrawCO2SetHC(uint8_t currentSetpoint)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(PRSR_SET_TXT_BG_COLOR,PRSR_SET_TXT_FG_COLOR);
	snprintf((char *)tempBuff3,sizeof(tempBuff3),CO2_SETPOINT_STRING_FORMAT,GetCo2SetPoint());
	FillRectangle(CO2_SET_VAL_TXT_X,CO2_SET_VAL_TXT_Y,CO2_SET_VAL_TXT_W,CO2_SET_VAL_TXT_H);
	DrawStringInCenter(CO2_SET_VAL_TXT_X,CO2_SET_VAL_TXT_Y,CO2_SET_VAL_TXT_W,CO2_SET_VAL_TXT_H,tempBuff3);
	SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	FillRectangle(CO2_SET_TXT_X,CO2_SET_TXT_Y,CO2_SET_TXT_W,CO2_SET_TXT_H);
	SetFont(&arial_16ptFontInfo);
	SetColor(CO2_SET_TXT_BG_COLOR,CO2_SET_TXT_FG_COLOR);
	snprintf((char *)tempBuff3,sizeof(tempBuff3),"CO2 SET %d",currentSetpoint);
	DrawString(CO2_SET_TXT_X,CO2_SET_TXT_Y,"CO2 SET");
}

static void DrawTemperatureSetHC(bool highlight)
{
	SetFont(&arial_24ptFontInfo);
  if(highlight == TRUE)
  {
    SetColor(SET_VAL_BG_COLOR,SET_VAL_FG_COLOR);
  }
  else
  {
    SetColor(TEMP_SET_TXT_BG_COLOR,TEMP_SET_TXT_FG_COLOR);
  }
	
	snprintf((char *)tempBuff3,sizeof(tempBuff3),TEMPERATURE_SET_POINT_STRING_FORMAT,GetTemperatureSetPoint());
	FillRectangle(TEMP_SET_VAL_TXT_X,TEMP_SET_VAL_TXT_Y,TEMP_SET_VAL_TXT_W,TEMP_SET_VAL_TXT_H);
	DrawStringInCenter(TEMP_SET_VAL_TXT_X,TEMP_SET_VAL_TXT_Y,TEMP_SET_VAL_TXT_W,TEMP_SET_VAL_TXT_H,tempBuff3);
}


static void DrawPressureSetHC(bool highlight)
{
	SetFont(&arial_24ptFontInfo);
  if(highlight == TRUE)
  {
    SetColor(SET_VAL_BG_COLOR,SET_VAL_FG_COLOR);
  }
  else
  {
    SetColor(PRSR_SET_TXT_BG_COLOR,PRSR_SET_TXT_FG_COLOR);
  }
	snprintf((char *)tempBuff3,sizeof(tempBuff3),PRESSURE_SETPOINT_STRING_FOMAT,GetPressureSetPoint());
	FillRectangle(PRSR_SET_VAL_TXT_X,PRSR_SET_VAL_TXT_Y,PRSR_SET_VAL_TXT_W,PRSR_SET_VAL_TXT_H);
	DrawStringInCenter(PRSR_SET_VAL_TXT_X,PRSR_SET_VAL_TXT_Y,PRSR_SET_VAL_TXT_W,PRSR_SET_VAL_TXT_H,tempBuff3);
}

//static void DrawHumiditySetHC(bool highlight)
//{
//	SetFont(&arial_24ptFontInfo);
//  if(highlight == TRUE)
//  {
//    SetColor(SET_VAL_BG_COLOR,SET_VAL_FG_COLOR);
//  }
//  else
//  {
//    SetColor(HUM_SET_TXT_BG_COLOR,HUM_SET_TXT_FG_COLOR);
//  }
//	snprintf((char *)tempBuff3,sizeof(tempBuff3),HUMIDITY_SETPOINT_STRING_FORMAT,GetHumiditySetPoint());
//	FillRectangle(HUM_SET_VAL_TXT_X,HUM_SET_VAL_TXT_Y,HUM_SET_VAL_TXT_W,HUM_SET_VAL_TXT_H);
//	DrawStringInCenter(HUM_SET_VAL_TXT_X,HUM_SET_VAL_TXT_Y,HUM_SET_VAL_TXT_W,HUM_SET_VAL_TXT_H,tempBuff3);
//}

static void DrawHumiditySetHC(bool highlight)
{
    SetFont(&arial_16ptFontInfo);
  if(highlight == TRUE)
  {
    SetColor(SET_VAL_BG_COLOR,SET_VAL_FG_COLOR);
  }
  else
  {
    SetColor(HUMIDITY_SET_TXT_BG_COLOR,HUMIDITY_SET_TXT_FG_COLOR);
  }
	snprintf((char *)tempBuff3,sizeof(tempBuff3),HUMIDITY_SETPOINT_STRING_FORMAT,GetHumiditySetPoint());
	FillRectangle(HUMIDITY_SET_VAL_TXT_X,HUMIDITY_SET_VAL_TXT_Y,HUMIDITY_SET_VAL_TXT_W,HUMIDITY_SET_VAL_TXT_H);
	DrawStringInCenter(HUMIDITY_SET_VAL_TXT_X,HUMIDITY_SET_VAL_TXT_Y,HUMIDITY_SET_VAL_TXT_W,HUMIDITY_SET_VAL_TXT_H,tempBuff3);
}

void backBtnPressCbHC(void)
{
	
}

void backBtnReleaseCbHC(void)
{
    DisableDateTimeInScreen();
    StopController();
    ShowWindow(&homescreenWindow);
}


void mainPurgePressCbHC(void)
{
  
}

void mainPurgeReleaseCbHC(void)
{
  ControlMainPurge();
}
void DrawBulb1BtnHC(outputState_t state)
{
  if(state == ON_STATE)
  {
      DrawImage(BULB1_ON_OFF_IMG_X,BULB1_ON_OFF_IMG_Y,(uint8_t *)gImage_onBtn);
  }
  else
  {
      DrawImage(BULB1_ON_OFF_IMG_X,BULB1_ON_OFF_IMG_Y,(uint8_t *)gImage_offBtn);
  }
}

void DrawBulb2BtnHC(outputState_t state)
{
  if(state == ON_STATE)
  {
      DrawImage(BULB2_ON_OFF_IMG_X,BULB2_ON_OFF_IMG_Y,(uint8_t *)gImage_onBtn);
  }
  else
  {
      DrawImage(BULB2_ON_OFF_IMG_X,BULB2_ON_OFF_IMG_Y,(uint8_t *)gImage_offBtn);
  } 
}

void DrawInterlockBtnHC(outputState_t state)
{
  if(state == ON_STATE)
  {
    DrawImage(INTERLOCK_ON_OFF_IMG_X,INTERLOCK_ON_OFF_IMG_Y,(uint8_t *)gImage_onBtn);
  }
  else
  {
    DrawImage(INTERLOCK_ON_OFF_IMG_X,INTERLOCK_ON_OFF_IMG_Y,(uint8_t *)gImage_offBtn);  
  }
}

void DrawMainPurgeBtnHC(outputState_t state)
{
  if(state == ON_STATE)
  {
    DrawImage(MAIN_PURGE_ON_OFF_X,MAIN_PURGE_ON_OFF_Y,(uint8_t *)gImage_onBtn);
  }
  else
  {
    DrawImage(MAIN_PURGE_ON_OFF_X,MAIN_PURGE_ON_OFF_Y,(uint8_t *)gImage_offBtn);
  }    
}


void DrawSocketBtnHC(outputState_t state)
{
  if(state == ON_STATE)
  {
      DrawImage(SOCKET_ON_OFF_IMG_X,SOCKET_ON_OFF_IMG_Y,(uint8_t *)gImage_onBtn);
  }
  else
  {
      DrawImage(SOCKET_ON_OFF_IMG_X,SOCKET_ON_OFF_IMG_Y,(uint8_t *)gImage_offBtn);
  }
}

void bulb1BtnReleaseHC(void)
{
    ControlBulb1Btn();
}

void bulb2BtnReleaseHC(void)
{
   ControlBulb2Btn();
}

void interlockBtnPressCbHC(void)
{

}

void interlockBtnReleaseCbHC(void)
{
    ControlInterlockPurge();
}

void socketBtnReleaseHC(void)
{
    ControlSocketBtn();
}

void DrawStartButton(void)
{
	if(hypoxicCycleStart == 0)
	{
		DrawImage(HC_START_X,HC_START_Y,(uint8_t *)gImage_HC_start);
	}
	else
	{
		DrawImage(HC_START_X,HC_START_Y,(uint8_t *)gImage_HC_stop);
	}
}

void startBtnPressCbHC(void)
{
	
}

void setPointBtnPressCbHC(void)
{
	
}

void ClearSetPointHC(void)
{
	
	SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	FillRectangle(O2_SET_TXT_X,O2_SET_TXT_Y,O2_SET_TXT_W,O2_SET_TXT_H);
	FillRectangle(O2_SET_VAL_TXT_X,O2_SET_VAL_TXT_Y,O2_SET_VAL_TXT_W,O2_SET_VAL_TXT_H);
	
	
	SetColor(PRSR_SET_TXT_BG_COLOR,PRSR_SET_TXT_FG_COLOR);
	FillRectangle(CO2_SET_TXT_X,CO2_SET_TXT_Y,CO2_SET_TXT_W,CO2_SET_TXT_H);
	FillRectangle(CO2_SET_VAL_TXT_X,CO2_SET_VAL_TXT_Y,CO2_SET_VAL_TXT_W,CO2_SET_VAL_TXT_H);
}
void keyboardReturnCbHC(uint8_t *result);
void setPointBtnReleaseCbHC(void)
{
	// if hypoxic cycle is already started then stop it 
	if(hypoxicCycleStart == 1)
	{
		hypoxicCycleStart = 0;
		StopController();
		ClearSetPointHC();
	}
	// show setpoint screen
  hypoxicCycleScreenState = HYPOXIC_CYCLE_SCREEN;
  DisableDateTimeInScreen();
  SetKeyboardDetails("set values window",(uint8_t *)prsrSetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCbHC);
    EnableKeyboardPassword();
    EnablePasswordSuccessWindow(&hypoxicCycleSetValueWindow);
    keyboardWindow.parent = &hypoxicCycleWindow;
    setPointPasswordFlag = 1;
    ShowWindow(&keyboardWindow);
  //ShowWindow(&hypoxicCycleSetValueWindow);
} 

void DrawO2LevelHC(uint16_t lvl,uint16_t color)
{
    SetColor(0xffff,TEMP_SET_TXT_FG_COLOR);
    if(lvl > O2_LVL_H)
    {
      lvl = O2_LVL_H;
    }
    if(lvl != O2_LVL_H)
    {
      FillRectangle(O2_LVL_X,O2_LVL_Y,O2_LVL_W,O2_LVL_H - lvl);
    }
    if(lvl != 0)
    {
      SetColor(color,TEMP_SET_TXT_FG_COLOR);
      FillRectangle(O2_LVL_X,O2_LVL_Y+ (O2_LVL_H - lvl),O2_LVL_W,lvl);
    }
}

void DrawN2LevelHC(uint16_t lvl,uint16_t color)
{
    SetColor(0xffff,TEMP_SET_TXT_FG_COLOR);
    if(lvl > N2_LVL_H)
    {
      lvl = N2_LVL_H;
    }
    if(lvl != N2_LVL_H)
    {
      FillRectangle(N2_LVL_X,N2_LVL_Y,N2_LVL_W,N2_LVL_H - lvl);
    }
    if(lvl != 0)
    {
      SetColor(color,TEMP_SET_TXT_FG_COLOR);
      FillRectangle(N2_LVL_X,N2_LVL_Y+ (N2_LVL_H - lvl),N2_LVL_W,lvl);
    }
}


void DrawAndUpdateSetpoint(hypoxicCycleNum_t cycleNum)
{
	
	switch(cycleNum)
	{
		case HYPOXIC_CYCLE_1:
            SetOxygenSetPoint(cycleSetPoints->oxygenSetPoint1);
            SetCo2SetPoint(cycleSetPoints->co2SetPoint1);
            SetPressureSetPoint(cycleSetPoints->pressureSetPoint1);
		break;
		
		case HYPOXIC_CYCLE_2:
			SetOxygenSetPoint(cycleSetPoints->oxygenSetPoint2);
            SetCo2SetPoint(cycleSetPoints->co2SetPoint2);
            SetPressureSetPoint(cycleSetPoints->pressureSetPoint1);
		break;
		
		case HYPOXIC_CYCLE_3:
			SetOxygenSetPoint(cycleSetPoints->oxygenSetPoint3);
            SetCo2SetPoint(cycleSetPoints->co2SetPoint3);
            SetPressureSetPoint(cycleSetPoints->pressureSetPoint1);
		break;
		
		case HYPOXIC_CYCLE_4:
			SetOxygenSetPoint(cycleSetPoints->oxygenSetPoint4);
            SetCo2SetPoint(cycleSetPoints->co2SetPoint4);
            SetPressureSetPoint(cycleSetPoints->pressureSetPoint1);
		break;
		
		case HYPOXIC_CYCLE_CONT:
			SetOxygenSetPoint(cycleSetPoints->oxygenSetPoint5);
            SetCo2SetPoint(cycleSetPoints->co2SetPoint5);
            SetPressureSetPoint(cycleSetPoints->pressureSetPoint1);
		break;
	}
	
	DrawOxygenSetHC(cycleNum);
    DrawCO2SetHC(cycleNum);
}

void CheckSetpoint(void)
{
	switch(currentCycleNum)
	{
		case HYPOXIC_CYCLE_1:
			if(TimeSpent(hypoxicCycleStartTime,hypoxicCycleONTime))
			{
				currentCycleNum = HYPOXIC_CYCLE_2;
				DrawAndUpdateSetpoint(currentCycleNum);
				hypoxicCycleStartTime = GetStartTime();
				hypoxicCycleONTime = ((cycleSetPoints->hourSetPoint2*60*60) + (cycleSetPoints->minSetPoint2*60))*1000;
			}
		break;
		
		case HYPOXIC_CYCLE_2:
			if(TimeSpent(hypoxicCycleStartTime,hypoxicCycleONTime))
			{
				currentCycleNum = HYPOXIC_CYCLE_3;
				DrawAndUpdateSetpoint(currentCycleNum);
				hypoxicCycleStartTime = GetStartTime();
				hypoxicCycleONTime = ((cycleSetPoints->hourSetPoint3*60*60) + (cycleSetPoints->minSetPoint3*60))*1000;
			}
		break;
		
		case HYPOXIC_CYCLE_3:
			if(TimeSpent(hypoxicCycleStartTime,hypoxicCycleONTime))
			{
				currentCycleNum = HYPOXIC_CYCLE_4;
				DrawAndUpdateSetpoint(currentCycleNum);
				hypoxicCycleStartTime = GetStartTime();
				hypoxicCycleONTime = ((cycleSetPoints->hourSetPoint4*60*60) + (cycleSetPoints->minSetPoint4*60))*1000;
			}
		break;
		
		case HYPOXIC_CYCLE_4:
			if(TimeSpent(hypoxicCycleStartTime,hypoxicCycleONTime))
			{
				currentCycleNum = HYPOXIC_CYCLE_CONT;
				DrawAndUpdateSetpoint(currentCycleNum);
				hypoxicCycleStartTime = 0;
				hypoxicCycleONTime = 0;
			}
		break;
		
		case HYPOXIC_CYCLE_CONT:
			// will remain in this state till stop or back button pressed
		break;
	}
}

void DrawCO2LevelHC(uint16_t lvl,uint16_t color)
{
    SetColor(0xffff,TEMP_SET_TXT_FG_COLOR);
    if(lvl > CO2_LVL_H)
    {
      lvl = CO2_LVL_H;
    }
    if(lvl != CO2_LVL_H)
    {
      FillRectangle(CO2_LVL_X,CO2_LVL_Y,CO2_LVL_W,CO2_LVL_H - lvl);
    }
    if(lvl != 0)
    {
      SetColor(color,TEMP_SET_TXT_FG_COLOR);
      FillRectangle(CO2_LVL_X,CO2_LVL_Y+ (CO2_LVL_H - lvl),CO2_LVL_W,lvl);
    }
}

void keyboardReturnCbHC(uint8_t *result)
{
	float setVal;
  uint8_t humidSetVal;
  if(hcSetPrsr == 1)
  {
    setVal = atof((char *)result);
      if(setVal != 0)
      {
        if(PRSR_SET_MIN <= setVal  && PRSR_SET_MAX >= setVal)
        {
          SetPressureSetPoint(setVal);
          cycleSetPoints->pressureSetPoint1=setVal;
          SaveHypoxicCycleInMemory(cycleSetPoints);
        }
      }
  }
  else if(hcSetHumid == 0)
  {
    setVal = atof((char *)result);
    if(setVal != 0)
    {
      if(TEMP_SET_MIN <= setVal  && TEMP_SET_MAX >= setVal)
      {
        SetTemperatureSetPoint(setVal);
        cycleSetPoints->temperatureSetPoint1=setVal;
        SaveHypoxicCycleInMemory(cycleSetPoints);
      }
    }
  }
  else
  {
    setVal = atoi((char *)result);
    if(setVal != 0)
    {
      if(HUMID_SET_MIN <= setVal  && HUMID_SET_MAX >= setVal)
      {
        humidSetVal = (uint8_t)setVal;
        SetHumiditySetPoint(humidSetVal);
        cycleSetPoints->humiditySetPoint1=setVal;
        SaveHypoxicCycleInMemory(cycleSetPoints);
      }
    }
  }
	
}

static void DrawHypoxicCycleScreen(void)
{
	// stop hypoxic cycle
	hypoxicCycleStart = 0;
  cycleSetPoints = GetHypoxicCycleMemory();
  SetTemperatureSetPoint(cycleSetPoints->temperatureSetPoint1);
    SetHumiditySetPoint((uint8_t)cycleSetPoints->humiditySetPoint1);
    SetPressureSetPoint(cycleSetPoints->pressureSetPoint1);
	
	LCD_Clear(HYPOXIC_SCREEN_BG_COLOR);
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,HYPOXIC_LBL_FG_COLOR);
	DrawString(240,20,"HYPOXIC    CYCLE");
	
	
	DrawImage(N2_CYLINDER_X,N2_CYLINDER_Y,(uint8_t *)gImage_n2Cylinder);
	DrawImage(O2_CYLINDER_X,O2_CYLINDER_Y,(uint8_t *)gImage_o2cylinder);
	
	DrawImage(O2_BACK_IMG_X,O2_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(O2_ICON_IMG_X,O2_ICON_IMG_Y,(uint8_t *)gImage_oxygen);
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,O2_VAL_TXT_FG_COLOR);
	DrawString(O2_PERCENT_SYM_X,O2_PERCENT_SYM_Y,"%");
	
	// DrawOxygenSet(FALSE);
  
	// SetFont(&arial_16ptFontInfo);
	// SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	// DrawString(O2_SET_TXT_X,O2_SET_TXT_Y,"O2 SET");
	
	DrawImage(PRSR_BACK_IMG_X,PRSR_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(PRSR_ICON_IMG_X,PRSR_ICON_IMG_Y,(uint8_t *)gImage_pressure);
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,PRSR_VAL_TXT_FG_COLOR);
	DrawString(PRSR_PSI_SYM_X,PRSR_PSI_SYM_Y,"Psi");
	
	DrawPressureSetHC(FALSE);
    
    	
	SetFont(&arial_16ptFontInfo);
	SetColor(PRSR_SET_TXT_BG_COLOR,PRSR_SET_TXT_FG_COLOR);
	DrawString(PRSR_SET_TXT_X,PRSR_SET_TXT_Y,"PRESSR SET");


	DrawImage(TEMP_BACK_IMG_X,TEMP_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(TEMP_ICON_IMG_X,TEMP_ICON_IMG_Y,(uint8_t *)gImage_temperature);

	
	SetFont(&arial_16ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,TEMP_VAL_TXT_FG_COLOR);
	DrawString(TEMP_SYM_1_X,TEMP_SYM_1_Y,"O");
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,TEMP_VAL_TXT_FG_COLOR);
	DrawString(TEMP_SYM_2_X,TEMP_SYM_2_Y,"C");
	
  SetTemperatureSetPoint(cycleSetPoints->temperatureSetPoint1);
	DrawTemperatureSetHC(FALSE);
  
	
	SetFont(&arial_16ptFontInfo);
	SetColor(TEMP_SET_TXT_BG_COLOR,TEMP_SET_TXT_FG_COLOR);
	DrawString(TEMP_SET_TXT_X,TEMP_SET_TXT_Y,"TEMP SET");
  
  // added humidity set
//  DrawImage(HUM_BACK_IMG_X,HUM_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
//	DrawImage(HUM_ICON_IMG_X,HUM_ICON_IMG_Y,(uint8_t *)gImage_humidity);
//	
//	SetFont(&arial_24ptFontInfo);
//	SetColor(HYPOXIC_SCREEN_BG_COLOR,HUM_VAL_TXT_FG_COLOR);
//	DrawString(HUM_SYM_X,HUM_SYM_Y,"RH");
//	
//  SetHumiditySetPoint(cycleSetPoints->humiditySetPoint1);
//	DrawHumiditySetHC(FALSE);
//	
//	SetFont(&arial_16ptFontInfo);
//	SetColor(HUM_SET_TXT_BG_COLOR,HUM_SET_TXT_FG_COLOR);
//	DrawString(HUM_SET_TXT_X,HUM_SET_TXT_Y,"HUMIDITY SET");
  
  //DrawWaterLevelHC(GetWaterLevel());
    
    DrawImage(CO2_CYLINDER_X,CO2_CYLINDER_Y,(uint8_t *)gImage_CO2_cylinder_image);
	
    DrawImage(HUMIDITY_BACK_IMG_X,HUMIDITY_BACK_IMG_Y,(uint8_t *)gImage_Hum_btnBack);
	DrawImage(HUMIDITY_ICON_X,HUMIDITY_ICON_Y,(uint8_t *)gImage_Humidity);
        
    SetFont(&arial_16ptFontInfo);
	SetColor(HUMIDITY_SET_TXT_BG_COLOR,HUMIDITY_SET_TXT_FG_COLOR);
	DrawStringInCenter(HUMIDITY_SET_TXT_X,HUMIDITY_SET_TXT_Y,HUMIDITY_SET_TXT_W,HUMIDITY_SET_TXT_H,"HUM SV");
    DrawHumiditySetHC(FALSE);
    
     DrawImage(CO2_BACK_IMG_X,CO2_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(CO2_ICON_IMG_X,CO2_ICON_IMG_Y,(uint8_t *)gImage_co2_icon);
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,CO2_VAL_TXT_FG_COLOR);
	DrawString(CO2_SYM_X,CO2_SYM_Y,"%");
    
	
	DrawImage(MAIN_PURGE_BACK_IMG_X,MAIN_PURGE_BACK_IMG_Y,(uint8_t *)gImage_mainPurge);

	DrawImage(INTERLOCK_BACK_IMG_X,INTERLOCK_BACK_IMG_Y,(uint8_t *)gImage_interlock);
	
	DrawImage(BULB1_BACK_IMG_X,BULB1_BACK_IMG_Y,(uint8_t *)gImage_bulb1);
	
	DrawImage(BULB2_BACK_IMG_X,BULB2_BACK_IMG_Y,(uint8_t *)gImage_bulb2);
	
	DrawImage(SOCKET_BACK_IMG_X,SOCKET_BACK_IMG_Y,(uint8_t *)gImage_socket);
	
	DrawImage(BACK_ICON_X,BACK_ICON_Y,(uint8_t *)gImage_back);
	
	DrawImage(HC_SET_VAL_X,HC_SET_VAL_Y,(uint8_t *)gImage_HC_set_values);
	
	DrawStartButton();
  
	SetTemperatureDrawCb(DrawCurrentTemperatureHC);
	SetHumidityDrawCb(DrawHumidityValHC);
  //SetWaterLevelDrawCb(DrawWaterLevelHC);
    SetCO2CylinderLevelDrawCb(DrawCO2LevelHC);
	SetOxygenDrawCb(DrawCurrentOxygenHC);
	SetPressureDrawCb(DrawCurrentPressureHC);
    SetCo2DrawCb(DrawCurrentCo2HC);
	SetO2CylinderLevelDrawCb(DrawO2LevelHC);
	SetN2CylinderLevelDrawCb(DrawN2LevelHC);
	SetBulb1DrawCb(DrawBulb1BtnHC);
	SetBulb2DrawCb(DrawBulb2BtnHC);
	SetSocketDrawCb(DrawSocketBtnHC);
	SetInterlockPurgeDrawCb(DrawInterlockBtnHC);
	SetMainPurgeDrawCb(DrawMainPurgeBtnHC);
	SetStatusMsgDrawCb('\0');
    
    
	UpdateAllDrawables();
	
	currentCycleNum = HYPOXIC_CYCLE_1;
    setPointPasswordFlag = 0;
}

void DrawKeyboardRegionHC(void)
{
	DrawImage(MAIN_PURGE_BACK_IMG_X,MAIN_PURGE_BACK_IMG_Y,(uint8_t *)gImage_mainPurge);

	DrawImage(INTERLOCK_BACK_IMG_X,INTERLOCK_BACK_IMG_Y,(uint8_t *)gImage_interlock);
	
	DrawImage(BULB1_BACK_IMG_X,BULB1_BACK_IMG_Y,(uint8_t *)gImage_bulb1);
	
	DrawImage(BULB2_BACK_IMG_X,BULB2_BACK_IMG_Y,(uint8_t *)gImage_bulb2);
	
	DrawImage(SOCKET_BACK_IMG_X,SOCKET_BACK_IMG_Y,(uint8_t *)gImage_socket);
	
	DrawImage(BACK_ICON_X,BACK_ICON_Y,(uint8_t *)gImage_back);
  
	UpdateAllDrawables();
	  
    DrawTemperatureSetHC(FALSE);
    DrawHumiditySetHC(FALSE);
    DrawPressureSetHC(FALSE);
}


void startBtnReleaseCbHC(void)
{
	if(hypoxicCycleStart == 0)
	{
		hypoxicCycleStart = 1;
		currentCycleNum = HYPOXIC_CYCLE_1;
		DrawAndUpdateSetpoint(currentCycleNum);
		// draw start button 
		StartController();
		cycleSetPoints = GetHypoxicCycleMemory();
		hypoxicCycleStartTime = GetStartTime();
		hypoxicCycleONTime = ((cycleSetPoints->hourSetPoint1*60*60) + (cycleSetPoints->minSetPoint1*60))*1000;
	}
	else
	{
		hypoxicCycleStart = 0;
		// draw stop button;
		StopController();
		
		ClearSetPointHC();
	}
	DrawStartButton();
}

void ShowHypoxicCycleScreen(void)
{
	if(HYPOXIC_CYCLE_SCREEN == hypoxicCycleScreenState)
	{
        DrawHypoxicCycleScreen();  
	}
	else if(HC_KEYBOARD_SCREEN == hypoxicCycleScreenState)
	{
		DrawKeyboardRegionHC();
		hypoxicCycleScreenState = HYPOXIC_CYCLE_SCREEN;
	}
	EnableDateTimeInScreen();
}

void tempSetBtnPressCbHC(void)
{
  DrawTemperatureSetHC(TRUE);
}


void tempSetBtnReleaseCbHC(void)
{
  hypoxicCycleScreenState = HC_KEYBOARD_SCREEN;
  hcSetHumid = 0;
  hcSetPrsr = 0;
	SetKeyboardDetails("Set Temperature",(uint8_t *)tempSetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCbHC);
    EnableKeyboardPassword();
	keyboardWindow.parent = &hypoxicCycleWindow;
	ShowWindow(&keyboardWindow);
}


void prsrSetBtnPressCbHC(void)
{
  DrawPressureSetHC(TRUE);
}


void prsrSetBtnReleaseCbHC(void)
{
  hypoxicCycleScreenState = HC_KEYBOARD_SCREEN;
  hcSetHumid = 0;
  hcSetPrsr = 1;
	SetKeyboardDetails("Set Pressure",(uint8_t *)prsrSetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCbHC);
    EnableKeyboardPassword();
	keyboardWindow.parent = &hypoxicCycleWindow;
	ShowWindow(&keyboardWindow);
}

void humidSetBtnPressCbHC(void)
{
  DrawHumiditySetHC(TRUE);
}

void humidSetBtnReleaseCbHC(void)
{
  hypoxicCycleScreenState = HC_KEYBOARD_SCREEN;
  hcSetHumid = 1;
  hcSetPrsr = 0;
	SetKeyboardDetails("Set Humidity",(uint8_t *)humidSetLimitStr,KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnCbHC);
    EnableKeyboardPassword();
  keyboardWindow.parent = &hypoxicCycleWindow;
	ShowWindow(&keyboardWindow);
}

void SetHypoxicCycleScreen(void)
{
	AddButton(BACK_ICON_X, BACK_ICON_Y,BACK_ICON_W,BACK_ICON_H,&backBtnPressCbHC,&backBtnReleaseCbHC,'\0');
	AddButton(BULB1_BACK_IMG_X, BULB1_BACK_IMG_Y,BULB1_BACK_IMG_W,BULB1_BACK_IMG_H,'\0',&bulb1BtnReleaseHC,'\0');
	AddButton(BULB2_BACK_IMG_X,BULB2_BACK_IMG_Y,BULB2_BACK_IMG_W,BULB2_BACK_IMG_H,'\0',&bulb2BtnReleaseHC,'\0');
	AddButton(SOCKET_BACK_IMG_X,SOCKET_BACK_IMG_Y,SOCKET_BACK_IMG_W,SOCKET_BACK_IMG_H,'\0',&socketBtnReleaseHC,'\0');
  AddButton(MAIN_PURGE_ON_OFF_X,MAIN_PURGE_ON_OFF_Y,MAIN_PURGE_ON_OFF_W,MAIN_PURGE_ON_OFF_H,mainPurgePressCbHC,mainPurgeReleaseCbHC,'\0');
	AddButton(INTERLOCK_BACK_IMG_X,INTERLOCK_BACK_IMG_Y,INTERLOCK_BACK_IMG_W,INTERLOCK_BACK_IMG_H,interlockBtnPressCbHC,interlockBtnReleaseCbHC,'\0');
	AddButton(TEMP_BACK_IMG_X,TEMP_BACK_IMG_Y,TEMP_BACK_IMG_W,TEMP_BACK_IMG_H,tempSetBtnPressCbHC,tempSetBtnReleaseCbHC,'\0');
	AddButton(HC_SET_VAL_X,HC_SET_VAL_Y,HC_SET_VAL_W,HC_SET_VAL_H,setPointBtnPressCbHC,setPointBtnReleaseCbHC,'\0');
	AddButton(HC_START_X,HC_START_Y,HC_START_W,HC_START_H,startBtnPressCbHC,startBtnReleaseCbHC,'\0');
    AddButton(HUMIDITY_BACK_IMG_X,HUMIDITY_BACK_IMG_Y,HUMIDITY_BACK_IMG_W,HUMIDITY_BACK_IMG_H,humidSetBtnPressCbHC,humidSetBtnReleaseCbHC,'\0');
  AddButton(PRSR_BACK_IMG_X,PRSR_BACK_IMG_Y,PRSR_BACK_IMG_W,PRSR_BACK_IMG_H,prsrSetBtnPressCbHC,prsrSetBtnReleaseCbHC,'\0');
}


uint32_t refreshHCStartTick = 0;
#define REFRESH_HC_MS       5000
void TaskHypoxicCycleScreen(void)
{
	
    if(setPointPasswordFlag)
    {
        return;
    }
    if(hypoxicCycleStart == 1)
	{
		Controller();
		CheckSetpoint();
	}
  else
  {
    if(HYPOXIC_CYCLE_SCREEN == hypoxicCycleScreenState)
    {
      if(TimeSpent(refreshHCStartTick,REFRESH_HC_MS))
      {
        refreshHCStartTick = GetStartTime();
        UpdateAllDrawables();
      }
    }
  }
}

void HideHypoxicCycleScreen(void)
{
	
}

window_t hypoxicCycleWindow = 
{
	'\0',
	ShowHypoxicCycleScreen,
	SetHypoxicCycleScreen,
	TaskHypoxicCycleScreen,
	HideHypoxicCycleScreen
};





