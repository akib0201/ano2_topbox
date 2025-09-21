#include "settingsscreengui.h"
#include "windowmanager.h"

#include "settingsscreen.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "imgResources.h"
#include "homescreen.h"
#include "calibrationscreen.h"
#include "datetimesettings.h"
#include "O2calibscreen.h"
#include "keyboardscreen.h"
void backBtnSettingsPressCb(void)
{
	
}

void backBtnSettingsReleaseCb(void)
{
    ShowWindow(&homescreenWindow);
}

void backBtnSettingsRepeatCb(void)
{
    
}

void calibBtnPressCb(void)
{
  
}
void calibBtnReleaseCb(void)
{
//    SetKeyboardDetails("set values window","no range",KEY_NO_SYMBOL,KEY_FLOAT,NULL);
//    EnableKeyboardPassword();
//    EnablePasswordSuccessWindow(&calibrationWindow);
//    keyboardWindow.parent = &settingsWindow;
    ShowWindow(&calibrationWindow);
}
void dateTimeSettingsBtnPressCb(void)
{
  
}
void dateTimeSettingsBtnReleaseCb(void)
{
    ShowWindow(&dateTimeSettingsWindow);
}


void ShowSettingsScreen(void)
{
	LCD_Clear(SETTING_SCREEN_BG_COLOR);
	
	SetFont(&arial_34ptFontInfo);
	SetColor(SETTING_SCREEN_BG_COLOR,SETTING_LBL_FG_COLOR);
	DrawString(SETTING_X,SETTING_Y,"SETTINGS");
	
	DrawImage(DATE_TIME_BACK_IMG_X,DATE_TIME_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(DATE_TIME_IMG_X,DATE_TIME_IMG_Y,(uint8_t *)gImage_date_time_settings);
        
        SetFont(&arial_16ptFontInfo);
	SetColor(DATE_TIME_TXT_BG_COLOR,DATE_TIME_TXT_FG_COLOR);
	DrawStringInCenter(DATE_TIME_TEXT_X, DATE_TIME_TEXT_Y,DATE_TIME_TEXT_W, DATE_TIME_TEXT_H,"DATE & TIME");

        
	DrawImage(TEST_BACK_IMG_X,TEST_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(TEST_IMG_X,TEST_IMG_Y,(uint8_t *)gImage_o2_calib_settings);
	
  SetFont(&arial_16ptFontInfo);
	SetColor(DATE_TIME_TXT_BG_COLOR,DATE_TIME_TXT_FG_COLOR);
	DrawStringInCenter(TEST_TEXT_X, TEST_TEXT_Y,TEST_TEXT_W, TEST_TEXT_H,"O2  CALIB");
        
        
	DrawImage(CALIBRATION_BACK_IMG_X,CALIBRATION_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(CALIBRATION_IMG_X,CALIBRATION_IMG_Y,(uint8_t *)gImage_calibration_settings);
	
        SetFont(&arial_16ptFontInfo);
	SetColor(DATE_TIME_TXT_BG_COLOR,DATE_TIME_TXT_FG_COLOR);
	DrawStringInCenter(CALIBRATION_TEXT_X, CALIBRATION_TEXT_Y,CALIBRATION_TEXT_W, CALIBRATION_TEXT_H,"CALIBRATION");
        
        
	DrawImage(SYSTEM_BACK_IMG_X,SYSTEM_BACK_IMG_Y,(uint8_t *)gImage_btnBack);
	DrawImage(SYSTEM_IMG_X,SYSTEM_IMG_Y,(uint8_t *)gImage_system_settings);
	
        SetFont(&arial_16ptFontInfo);
	SetColor(DATE_TIME_TXT_BG_COLOR,DATE_TIME_TXT_FG_COLOR);
	DrawStringInCenter(SYSTEM_TEXT_X, SYSTEM_TEXT_Y,SYSTEM_TEXT_W, SYSTEM_TEXT_H,"SYSTEM");
        
	DrawImage(BACK_ICON_X,BACK_ICON_Y,(uint8_t *)gImage_back);
		
}

void o2CalibSetPressCb(void)
{
}

void o2CalibSetReleaseCb(void)
{
  
//  SetKeyboardDetails("set values window","no range",KEY_NO_SYMBOL,KEY_FLOAT,NULL);
//    EnableKeyboardPassword();
//    EnablePasswordSuccessWindow(&O2CalibWindow);
//    keyboardWindow.parent = &settingsWindow;
    ShowWindow(&O2CalibWindow);
}

void SetSettingsScreen(void)
{
	AddButton(BACK_ICON_X, BACK_ICON_Y,BACK_ICON_W,BACK_ICON_H,&backBtnSettingsPressCb,&backBtnSettingsReleaseCb,&backBtnSettingsRepeatCb);
  AddButton(CALIBRATION_BACK_IMG_X,CALIBRATION_BACK_IMG_Y,CALIBRATION_BACK_IMG_W,CALIBRATION_BACK_IMG_H,calibBtnPressCb,calibBtnReleaseCb,NULL);
  AddButton(DATE_TIME_BACK_IMG_X,DATE_TIME_BACK_IMG_Y,DATE_TIME_BACK_IMG_W,DATE_TIME_BACK_IMG_H,dateTimeSettingsBtnPressCb,dateTimeSettingsBtnReleaseCb,NULL);
  AddButton(TEST_BACK_IMG_X,TEST_BACK_IMG_Y,TEST_BACK_IMG_W,TEST_BACK_IMG_H,o2CalibSetPressCb,o2CalibSetReleaseCb,NULL);
}

void TaskSettingsScreen(void)
{
	
}

void HideSettingsScreen(void)
{
	
}


window_t settingsWindow = 
{
	'\0',
	ShowSettingsScreen,
	SetSettingsScreen,
	TaskSettingsScreen,
	HideSettingsScreen
};
