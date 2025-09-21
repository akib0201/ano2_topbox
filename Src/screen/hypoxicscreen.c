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

hypoxicMemory_t* setPoints;
extern systemSettingMemory_t systemSettingMem;

typedef enum 
{
  KEYBOARD_NOT_SHOWN,
  KEYBOARD_SET_O2,
  KEYBOARD_SET_PRESS,
  KEYBOARD_SET_TEMP,
  KEYBOARD_SET_HUM,
  KEYBOARD_SET_CO2
}hypoxicKeyboardState_t;

hypoxicKeyboardState_t hypoxicKeyboardState = KEYBOARD_NOT_SHOWN;
uint8_t tempBuff2[20]; /**> will be used for converting int or float to ascii to store result*/
/*
void DrawWaterLevel(waterLevel_t level)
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


void DrawCurrentCo2(uint8_t *str)
{
  SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,CO2_VAL_TXT_FG_COLOR);
	FillRectangle(CO2_VAL_TXT_X,CO2_VAL_TXT_Y,CO2_VAL_TXT_W,CO2_VAL_TXT_H);
	DrawStringInCenter(CO2_VAL_TXT_X,CO2_VAL_TXT_Y,CO2_VAL_TXT_W,CO2_VAL_TXT_H,str);
}

void DrawStatusMsg(uint8_t *str)
{
    SetFont(&arial_24ptFontInfo);
    SetColor(HYPOXIC_SCREEN_BG_COLOR,HUMIDITY_VAL_TXT_FG_COLOR);
    FillRectangle(STATUS_MSG_TXT_X,STATUS_MSG_TXT_Y,STATUS_MSG_TXT_W,STATUS_MSG_TXT_H);
    DrawStringInCenter(STATUS_MSG_TXT_X,STATUS_MSG_TXT_Y,STATUS_MSG_TXT_W,STATUS_MSG_TXT_H,str);
}

void DrawCurrentOxygen(uint8_t *str)
{
	SetFont(&arial_34ptFontInfo); /*to do: revert */ 
       // SetFont(&arial_16ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,O2_VAL_TXT_FG_COLOR);
	FillRectangle(O2_VAL_TXT_X,O2_VAL_TXT_Y,O2_VAL_TXT_W,O2_VAL_TXT_H);
	DrawStringInCenter(O2_VAL_TXT_X,O2_VAL_TXT_Y,O2_VAL_TXT_W,O2_VAL_TXT_H,str);
}

void DrawCurrentPressure(uint8_t *str)
{
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,PRSR_VAL_TXT_FG_COLOR);
	FillRectangle(PRSR_VAL_TXT_X,PRSR_VAL_TXT_Y,PRSR_VAL_TXT_W,PRSR_VAL_TXT_H);
	DrawStringInCenter(PRSR_VAL_TXT_X,PRSR_VAL_TXT_Y,PRSR_VAL_TXT_W,PRSR_VAL_TXT_H,str);
}

void DrawCurrentTemperature(uint8_t *str)
{
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,TEMP_VAL_TXT_FG_COLOR);
	FillRectangle(TEMP_VAL_TXT_X,TEMP_VAL_TXT_Y,TEMP_VAL_TXT_W,TEMP_VAL_TXT_H);
	DrawStringInCenter(TEMP_VAL_TXT_X,TEMP_VAL_TXT_Y,TEMP_VAL_TXT_W,TEMP_VAL_TXT_H,str);
}

void DrawHumidityVal(uint8_t *str)
{
	//clear the background region
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,HUMIDITY_VAL_TXT_FG_COLOR);
	FillRectangle(HUMIDITY_VAL_TXT_X,HUMIDITY_VAL_TXT_Y,HUMIDITY_VAL_TXT_W,HUMIDITY_VAL_TXT_H);
	DrawStringInCenter(HUMIDITY_VAL_TXT_X,17,HUMIDITY_VAL_TXT_W,45,str);
}

static void DrawOxygenSet(bool highlight)
{
	SetFont(&arial_24ptFontInfo);
  if(highlight == TRUE)
  {
    SetColor(SET_VAL_BG_COLOR,SET_VAL_FG_COLOR);
  }
  else
  {
    SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
  }
	snprintf((char *)tempBuff2,sizeof(tempBuff2),OXYGEN_SETPOINT_STRING_FORMAT,GetOxygenSetPoint());
	FillRectangle(O2_SET_VAL_TXT_X,O2_SET_VAL_TXT_Y,O2_SET_VAL_TXT_W,O2_SET_VAL_TXT_H);
	DrawStringInCenter(O2_SET_VAL_TXT_X,O2_SET_VAL_TXT_Y,O2_SET_VAL_TXT_W,O2_SET_VAL_TXT_H,tempBuff2);
}

static void DrawPressureSet(bool highlight)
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
	snprintf((char *)tempBuff2,sizeof(tempBuff2),PRESSURE_SETPOINT_STRING_FOMAT,GetPressureSetPoint());
	FillRectangle(PRSR_SET_VAL_TXT_X,PRSR_SET_VAL_TXT_Y,PRSR_SET_VAL_TXT_W,PRSR_SET_VAL_TXT_H);
	DrawStringInCenter(PRSR_SET_VAL_TXT_X,PRSR_SET_VAL_TXT_Y,PRSR_SET_VAL_TXT_W,PRSR_SET_VAL_TXT_H,tempBuff2);
}

static void DrawTemperatureSet(bool highlight)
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
	
	snprintf((char *)tempBuff2,sizeof(tempBuff2),TEMPERATURE_SET_POINT_STRING_FORMAT,GetTemperatureSetPoint());
	FillRectangle(TEMP_SET_VAL_TXT_X,TEMP_SET_VAL_TXT_Y,TEMP_SET_VAL_TXT_W,TEMP_SET_VAL_TXT_H);
	DrawStringInCenter(TEMP_SET_VAL_TXT_X,TEMP_SET_VAL_TXT_Y,TEMP_SET_VAL_TXT_W,TEMP_SET_VAL_TXT_H,tempBuff2);
}

static void DrawHumiditySet(bool highlight)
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
	snprintf((char *)tempBuff2,sizeof(tempBuff2),HUMIDITY_SETPOINT_STRING_FORMAT,GetHumiditySetPoint());
	FillRectangle(HUMIDITY_SET_VAL_TXT_X,HUMIDITY_SET_VAL_TXT_Y,HUMIDITY_SET_VAL_TXT_W,HUMIDITY_SET_VAL_TXT_H);
	DrawStringInCenter(HUMIDITY_SET_VAL_TXT_X,HUMIDITY_SET_VAL_TXT_Y,HUMIDITY_SET_VAL_TXT_W,HUMIDITY_SET_VAL_TXT_H,tempBuff2);
}


static void DrawCo2Set(bool highlight)
{
  SetFont(&arial_24ptFontInfo);
  if(highlight == TRUE)
  {
    SetColor(SET_VAL_BG_COLOR,SET_VAL_FG_COLOR);
  }
  else
  {
    SetColor(CO2_SET_TXT_BG_COLOR,CO2_SET_TXT_FG_COLOR);
  }
	snprintf((char *)tempBuff2,sizeof(tempBuff2),CO2_SETPOINT_STRING_FORMAT,GetCo2SetPoint());
	FillRectangle(CO2_SET_VAL_TXT_X,CO2_SET_VAL_TXT_Y,CO2_SET_VAL_TXT_W,CO2_SET_VAL_TXT_H);
	DrawStringInCenter(CO2_SET_VAL_TXT_X,CO2_SET_VAL_TXT_Y,CO2_SET_VAL_TXT_W,CO2_SET_VAL_TXT_H,tempBuff2);
}

void backBtnPressCb(void)
{
	
}

void backBtnReleaseCb(void)
{
    DisableDateTimeInScreen();
    StopController();
    ShowWindow(&homescreenWindow);
            systemSettingMem.machineRunningStatus=0;
        SaveSystemSettingsInMemory(&systemSettingMem);
}

void backBtnRepeatCb(void)
{
    
}

void DrawBulb1Btn(outputState_t state)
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

void DrawBulb2Btn(outputState_t state)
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

void DrawInterlockBtn(outputState_t state)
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

void DrawMainPurgeBtn(outputState_t state)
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


void DrawSocketBtn(outputState_t state)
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

void bulb1BtnRelease(void)
{
    ControlBulb1Btn();
}

void bulb2BtnRelease(void)
{
   ControlBulb2Btn();
}

void keyboardReturnCb(uint8_t *result)
{
	float setVal;
  uint8_t humidSetVal; 
	switch(hypoxicKeyboardState)
	{
	  case KEYBOARD_SET_O2:
        setVal = atof((char *)result);
        if(setVal != 0)
        {
          if(O2_SET_MIN <= setVal  && O2_SET_MAX >= setVal)
          {
            SetOxygenSetPoint(setVal);
            setPoints->oxygenSetPoint=setVal;
            SaveHypoxicInMemory(setPoints);
          }
        }
      //DrawOxygenSet(FALSE);
	  break;
	  
	  case KEYBOARD_SET_PRESS:
      setVal = atof((char *)result);
      if(setVal != 0)
      {
        if(PRSR_SET_MIN <= setVal  && PRSR_SET_MAX >= setVal)
        {
          SetPressureSetPoint(setVal);
          setPoints->pressureSetPoint=setVal;
          SaveHypoxicInMemory(setPoints);
        }
      }
      //DrawPressureSet(FALSE);
	  break;
	  
	  case KEYBOARD_SET_TEMP:
      setVal = atof((char *)result);
      if(setVal != 0)
      {
        if(TEMP_SET_MIN <= setVal  && TEMP_SET_MAX >= setVal)
        {
          SetTemperatureSetPoint(setVal);
          setPoints->temperatureSetPoint=setVal;
          SaveHypoxicInMemory(setPoints);
        }
      }
      //DrawTemperatureSet(FALSE);
	  break;
    
    case KEYBOARD_SET_HUM:
      setVal = atoi((char *)result);
      if(setVal != 0)
      {
        if(HUMID_SET_MIN <= setVal  && HUMID_SET_MAX >= setVal)
        {
          humidSetVal = (uint8_t)setVal;
          SetHumiditySetPoint(humidSetVal);
          setPoints->humiditySetPoint=humidSetVal;
          SaveHypoxicInMemory(setPoints);
        }
      }
    break;
    
      case KEYBOARD_SET_CO2:
       setVal = atof((char *)result);
      if(setVal != 0)
      {
        if(CO2_SET_MIN <= setVal  && CO2_SET_MAX >= setVal)
        {
          SetCo2SetPoint(setVal);
          setPoints->co2SetPoint=setVal;
          SaveHypoxicInMemory(setPoints);
        }
      }
      break;
	}
}

void o2SetBtnPressCb(void)
{
  DrawOxygenSet(TRUE);
}

void o2SetBtnRelease(void)
{
	StopController();
  hypoxicKeyboardState = KEYBOARD_SET_O2;
	SetKeyboardDetails("Set oxygen",(uint8_t *)o2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCb);
    //EnableKeyboardPassword();
	keyboardWindow.parent = &hypoxicWindow;
	ShowWindow(&keyboardWindow);
}

void pressureSetBtnPressCb(void)
{
  DrawPressureSet(TRUE);
}

void pressureSetBtnReleaseCb(void)
{
  StopController();
  hypoxicKeyboardState = KEYBOARD_SET_PRESS;
	SetKeyboardDetails("Set Pressure",(uint8_t *)prsrSetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCb);
    //EnableKeyboardPassword();
  keyboardWindow.parent = &hypoxicWindow;
	ShowWindow(&keyboardWindow);
}

void tempSetBtnPressCb(void)
{
  DrawTemperatureSet(TRUE);
}


void tempSetBtnReleaseCb(void)
{
  StopController();
  hypoxicKeyboardState = KEYBOARD_SET_TEMP;
	SetKeyboardDetails("Set Temperature",(uint8_t *)tempSetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCb);
    //EnableKeyboardPassword();
  keyboardWindow.parent = &hypoxicWindow;
	ShowWindow(&keyboardWindow);
}


void humidSetBtnPressCb(void)
{
  DrawHumiditySet(TRUE);
}

void humidSetBtnReleaseCb(void)
{
  StopController();
  hypoxicKeyboardState = KEYBOARD_SET_HUM;
	SetKeyboardDetails("Set Humidity",(uint8_t *)humidSetLimitStr,KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnCb);
    //EnableKeyboardPassword();
  keyboardWindow.parent = &hypoxicWindow;
	ShowWindow(&keyboardWindow);
}

void co2SetBtnPressCb(void)
{
  DrawCo2Set(TRUE);
}

void co2SetBtnReleaseCb(void)
{
  StopController();
  hypoxicKeyboardState = KEYBOARD_SET_CO2;
	SetKeyboardDetails("Set CO2",(uint8_t *)co2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnCb);
    //EnableKeyboardPassword();
  keyboardWindow.parent = &hypoxicWindow;
	ShowWindow(&keyboardWindow);
}

void mainPurgePressCb(void)
{
  
}

void mainPurgeReleaseCb(void)
{
  ControlMainPurge();
}
void interlockBtnPressCb(void)
{
    
}

void interlockBtnReleaseCb(void)
{
    ControlInterlockPurge();
}

void socketBtnRelease(void)
{
    ControlSocketBtn();
}

void DrawO2Level(uint16_t lvl,uint16_t color)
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

void DrawN2Level(uint16_t lvl,uint16_t color)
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


void DrawCO2Level(uint16_t lvl,uint16_t color)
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

static void DrawHypoxicScreen(void)
{
	LCD_Clear(HYPOXIC_SCREEN_BG_COLOR);
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,HYPOXIC_LBL_FG_COLOR);
	DrawString(HYPOXIC_X,HYPOXIC_Y,"HYPOXIC");
	
//	SetFont(&arial_16ptFontInfo);
//	SetColor(HYPOXIC_SCREEN_BG_COLOR,DATETIME_FG_COLOR);
//	DrawString(DATE_X,DATE_Y,"30 DEC 2015");
//	DrawString(TIME_X,TIME_Y,"16:25:36");
	
//	DrawImage(HUMIDITY_ICON_X,HUMIDITY_ICON_Y,(uint8_t *)gImage_humidity);
        
	//strcpy((char *)statusMsg, "System started");
	//DrawStatusMsg();
	
	DrawImage(N2_CYLINDER_X,N2_CYLINDER_Y,(uint8_t *)gImage_n2Cylinder);
	DrawImage(O2_CYLINDER_X,O2_CYLINDER_Y,(uint8_t *)gImage_o2cylinder);
    DrawImage(CO2_CYLINDER_X,CO2_CYLINDER_Y,(uint8_t *)gImage_CO2_cylinder_image);
	
    DrawImage(HUMIDITY_BACK_IMG_X,HUMIDITY_BACK_IMG_Y,(uint8_t *)gImage_Hum_btnBack);
	DrawImage(HUMIDITY_ICON_X,HUMIDITY_ICON_Y,(uint8_t *)gImage_Humidity);
        
    SetFont(&arial_16ptFontInfo);
	SetColor(HUMIDITY_SET_TXT_BG_COLOR,HUMIDITY_SET_TXT_FG_COLOR);
	DrawStringInCenter(HUMIDITY_SET_TXT_X,HUMIDITY_SET_TXT_Y,HUMIDITY_SET_TXT_W,HUMIDITY_SET_TXT_H,"HUM SV");
    DrawHumiditySet(FALSE);
        
	DrawImage(O2_BACK_IMG_X,O2_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(O2_ICON_IMG_X,O2_ICON_IMG_Y,(uint8_t *)gImage_oxygen);
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,O2_VAL_TXT_FG_COLOR);
	DrawString(O2_PERCENT_SYM_X,O2_PERCENT_SYM_Y,"%");
	
	DrawOxygenSet(FALSE);
  
    SetFont(&arial_16ptFontInfo);
	SetColor(O2_SET_TXT_BG_COLOR,O2_SET_TXT_FG_COLOR);
	DrawString(O2_SET_TXT_X,O2_SET_TXT_Y,"O2 SET");
	
	DrawImage(PRSR_BACK_IMG_X,PRSR_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(PRSR_ICON_IMG_X,PRSR_ICON_IMG_Y,(uint8_t *)gImage_pressure);
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,PRSR_VAL_TXT_FG_COLOR);
	DrawString(PRSR_PSI_SYM_X,PRSR_PSI_SYM_Y,"Psi");
	
	DrawPressureSet(FALSE);
	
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
	
	DrawTemperatureSet(FALSE);
	
	SetFont(&arial_16ptFontInfo);
	SetColor(TEMP_SET_TXT_BG_COLOR,TEMP_SET_TXT_FG_COLOR);
	DrawString(TEMP_SET_TXT_X,TEMP_SET_TXT_Y,"TEMP SET");
  
  
  // added humidity set
//  DrawImage(HUM_BACK_IMG_X,HUM_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
//	DrawImage(HUM_ICON_IMG_X,HUM_ICON_IMG_Y,(uint8_t *)gImage_humidity);
	
//	SetFont(&arial_24ptFontInfo);
//	SetColor(HYPOXIC_SCREEN_BG_COLOR,HUM_VAL_TXT_FG_COLOR);
//	DrawString(HUM_SYM_X,HUM_SYM_Y,"RH");
//	
//	DrawHumiditySet(FALSE);
//	
//	SetFont(&arial_16ptFontInfo);
//	SetColor(HUM_SET_TXT_BG_COLOR,HUM_SET_TXT_FG_COLOR);
//	DrawString(HUM_SET_TXT_X,HUM_SET_TXT_Y,"HUMIDITY SET");
  
  // add co2 sensor
        DrawImage(CO2_BACK_IMG_X,CO2_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(CO2_ICON_IMG_X,CO2_ICON_IMG_Y,(uint8_t *)gImage_co2_icon);
	
	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_SCREEN_BG_COLOR,CO2_VAL_TXT_FG_COLOR);
	DrawString(CO2_SYM_X,CO2_SYM_Y,"%");
	
	DrawCo2Set(FALSE);
	
	SetFont(&arial_16ptFontInfo);
	SetColor(CO2_SET_TXT_BG_COLOR,CO2_SET_TXT_FG_COLOR);
	DrawString(CO2_SET_TXT_X,CO2_SET_TXT_Y,"CO2 SET");
	
	DrawImage(MAIN_PURGE_BACK_IMG_X,MAIN_PURGE_BACK_IMG_Y,(uint8_t *)gImage_mainPurge);

	DrawImage(INTERLOCK_BACK_IMG_X,INTERLOCK_BACK_IMG_Y,(uint8_t *)gImage_interlock);
	
	DrawImage(BULB1_BACK_IMG_X,BULB1_BACK_IMG_Y,(uint8_t *)gImage_bulb1);
	
	DrawImage(BULB2_BACK_IMG_X,BULB2_BACK_IMG_Y,(uint8_t *)gImage_bulb2);
	
	DrawImage(SOCKET_BACK_IMG_X,SOCKET_BACK_IMG_Y,(uint8_t *)gImage_socket);
	
	DrawImage(BACK_ICON_X,BACK_ICON_Y,(uint8_t *)gImage_back);
  
  //DrawWaterLevel(GetWaterLevel());
  
  SetTemperatureDrawCb(DrawCurrentTemperature);
  SetHumidityDrawCb(DrawHumidityVal);
  SetCo2DrawCb(DrawCurrentCo2);
  SetOxygenDrawCb(DrawCurrentOxygen);
  SetPressureDrawCb(DrawCurrentPressure);
  SetStatusMsgDrawCb(DrawStatusMsg);
  //SetWaterLevelDrawCb(DrawWaterLevel);
  SetO2CylinderLevelDrawCb(DrawO2Level);
  SetN2CylinderLevelDrawCb(DrawN2Level);
  SetCO2CylinderLevelDrawCb(DrawCO2Level);
  SetBulb1DrawCb(DrawBulb1Btn);
  SetBulb2DrawCb(DrawBulb2Btn);
  SetSocketDrawCb(DrawSocketBtn);
  SetInterlockPurgeDrawCb(DrawInterlockBtn);
  SetMainPurgeDrawCb(DrawMainPurgeBtn);
 
  
//  DrawCurrentTemperature("25.5");
//  DrawHumidity("75");
//  DrawCurrentOxygen("2.8");
//  DrawCurrentPressure("1.5");
//  DrawStatusMsg("Hello world");
//  DrawO2Level(15,0xffff);
//  DrawN2Level(15,0xffff);
//  DrawBulb1Btn(ON_STATE);
//  DrawBulb2Btn(ON_STATE);
  UpdateAllDrawables();
  StartController();
}

void DrawKeyboardRegion()
{
	DrawImage(MAIN_PURGE_BACK_IMG_X,MAIN_PURGE_BACK_IMG_Y,(uint8_t *)gImage_mainPurge);

	DrawImage(INTERLOCK_BACK_IMG_X,INTERLOCK_BACK_IMG_Y,(uint8_t *)gImage_interlock);
	
	DrawImage(BULB1_BACK_IMG_X,BULB1_BACK_IMG_Y,(uint8_t *)gImage_bulb1);
	
	DrawImage(BULB2_BACK_IMG_X,BULB2_BACK_IMG_Y,(uint8_t *)gImage_bulb2);
	
	DrawImage(SOCKET_BACK_IMG_X,SOCKET_BACK_IMG_Y,(uint8_t *)gImage_socket);
	
	DrawImage(BACK_ICON_X,BACK_ICON_Y,(uint8_t *)gImage_back);
  
  UpdateAllDrawables();
  
  switch(hypoxicKeyboardState)
	{
	  case KEYBOARD_SET_O2:
      DrawOxygenSet(FALSE);
	  break;
	  
	  case KEYBOARD_SET_PRESS:
      DrawPressureSet(FALSE);
	  break;
	  
	  case KEYBOARD_SET_TEMP:
      DrawTemperatureSet(FALSE);
	  break;
    
    case KEYBOARD_SET_HUM:
      DrawHumiditySet(FALSE);
    break;
    
        case KEYBOARD_SET_CO2:
        DrawCo2Set(FALSE);
        break;
	}
  StartController();
}


void ShowHypoxicScreen(void)
{
	if(KEYBOARD_NOT_SHOWN == hypoxicKeyboardState)
	{
    setPoints=GetHypoxicMemory();
    SetOxygenSetPoint(setPoints->oxygenSetPoint);
    SetTemperatureSetPoint(setPoints->temperatureSetPoint);
    SetPressureSetPoint(setPoints->pressureSetPoint);
    SetHumiditySetPoint((uint8_t)setPoints->humiditySetPoint);
    SetCo2SetPoint((uint8_t)setPoints->co2SetPoint);
    DrawHypoxicScreen();
    EnableDateTimeInScreen();
    SaveHypoxicInMemory(setPoints);     //Done to avoid memory loss after every restart 20Mar2021
    systemSettingMem.machineRunningStatus=0x10;
    SaveSystemSettingsInMemory(&systemSettingMem);
	}
	else
	{
		DrawKeyboardRegion();
		hypoxicKeyboardState = KEYBOARD_NOT_SHOWN;
	}
}

void SetHypoxicScreen(void)
{
	AddButton(BACK_ICON_X, BACK_ICON_Y,BACK_ICON_W,BACK_ICON_H,&backBtnPressCb,&backBtnReleaseCb,&backBtnRepeatCb);
  AddButton(BULB1_BACK_IMG_X, BULB1_BACK_IMG_Y,BULB1_BACK_IMG_W,BULB1_BACK_IMG_H,'\0',&bulb1BtnRelease,'\0');
  AddButton(BULB2_BACK_IMG_X,BULB2_BACK_IMG_Y,BULB2_BACK_IMG_W,BULB2_BACK_IMG_H,'\0',&bulb2BtnRelease,'\0');
  AddButton(SOCKET_BACK_IMG_X,SOCKET_BACK_IMG_Y,SOCKET_BACK_IMG_W,SOCKET_BACK_IMG_H,'\0',&socketBtnRelease,'\0');
	AddButton(O2_BACK_IMG_X,O2_BACK_IMG_Y,O2_BACK_IMG_W,O2_BACK_IMG_H,&o2SetBtnPressCb,&o2SetBtnRelease,'\0');
  AddButton(PRSR_BACK_IMG_X,PRSR_BACK_IMG_Y,PRSR_BACK_IMG_W,PRSR_BACK_IMG_H,&pressureSetBtnPressCb,&pressureSetBtnReleaseCb,'\0');
  AddButton(TEMP_BACK_IMG_X,TEMP_BACK_IMG_Y,TEMP_BACK_IMG_W,TEMP_BACK_IMG_H,tempSetBtnPressCb,tempSetBtnReleaseCb,'\0');
  AddButton(HUMIDITY_BACK_IMG_X,HUMIDITY_BACK_IMG_Y,HUMIDITY_BACK_IMG_W,HUMIDITY_BACK_IMG_H,humidSetBtnPressCb,humidSetBtnReleaseCb,'\0');
  AddButton(CO2_BACK_IMG_X,CO2_BACK_IMG_Y,CO2_BACK_IMG_W,CO2_BACK_IMG_H,co2SetBtnPressCb,co2SetBtnReleaseCb,'\0');
  AddButton(INTERLOCK_BACK_IMG_X,INTERLOCK_BACK_IMG_Y,INTERLOCK_BACK_IMG_W,INTERLOCK_BACK_IMG_H,interlockBtnPressCb,interlockBtnReleaseCb,'\0');
  AddButton(MAIN_PURGE_ON_OFF_X,MAIN_PURGE_ON_OFF_Y,MAIN_PURGE_ON_OFF_W,MAIN_PURGE_ON_OFF_H,mainPurgePressCb,mainPurgeReleaseCb,'\0');
	
}


void TaskHypoxicScreen(void)
{
  Controller();
}

void HideHypoxicScreen(void)
{
	
}

window_t hypoxicWindow = 
{
	'\0',
	ShowHypoxicScreen,
	SetHypoxicScreen,
	TaskHypoxicScreen,
	HideHypoxicScreen
};