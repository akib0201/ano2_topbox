#include "homescreengui.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "imgResources.h"
#include "hypoxicscreen.h"
#include "windowmanager.h"
#include "homescreen.h"
#include "settingsscreen.h"
#include "date_time_screen.h"
#include "hypoxiccyclescreen.h"
#include "logscreen.h"
#include "keyboardscreen.h"

void btn1Pressed(void)
{    
    SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
    DrawRectangle(BUTTON_1_X, BUTTON_1_Y,BUTTON_1_W,BUTTON_1_H,5);
}

void btn1Released(void)
{
    DisableDateTimeInScreen();
    ShowWindow(&hypoxicWindow);
}

void btn2Pressed(void)
{    
    SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
    DrawRectangle(BUTTON_2_X, BUTTON_2_Y,BUTTON_2_W,BUTTON_2_H,5);
}

void btn2Released(void)
{
    SetColor(0xffff,0xffff);
    DrawRectangle(BUTTON_2_X, BUTTON_2_Y,BUTTON_2_W,BUTTON_2_H,5);
    SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
    DrawRectangle(BUTTON_2_X, BUTTON_2_Y,BUTTON_2_W,BUTTON_2_H,1);
    DisableDateTimeInScreen();
    ShowWindow(&hypoxicCycleWindow);
}
void btn3Pressed(void)
{    
    SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
    DrawRectangle(BUTTON_3_X, BUTTON_3_Y,BUTTON_3_W,BUTTON_3_H,5);
}

void btn3Released(void)
{
    SetColor(0xffff,0xffff);
    DrawRectangle(BUTTON_3_X, BUTTON_3_Y,BUTTON_3_W,BUTTON_3_H,5);
    SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
    DrawRectangle(BUTTON_3_X, BUTTON_3_Y,BUTTON_3_W,BUTTON_3_H,1);
    DisableDateTimeInScreen();
    ShowWindow(&logScreenWindow);
}

void btn4Pressed(void)
{
    SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
    DrawRectangle(BUTTON_4_X, BUTTON_4_Y,BUTTON_4_W,BUTTON_4_H,5);
}

void btn4Released(void)
{
	/*
    DisableDateTimeInScreen();
    ShowWindow(&settingsWindow);
	*/ /*21Oct 2023 changes to add password to setting screen*/
    SetKeyboardDetails("set values window","no range",KEY_NO_SYMBOL,KEY_FLOAT,NULL);
    //EnableKeyboardPassword();
    EnablePasswordSuccessWindow(&settingsWindow);
    keyboardWindow.parent = &homescreenWindow;
    ShowWindow(&keyboardWindow);
}


void ShowHomeScreen(void)
{
	LCD_Clear(HOME_SCREEN_BG_COLOR);
    
    // draw version number objects
	SetFont(&arial_16ptFontInfo);
	SetColor(VER_NUM_BG_COLOR,VER_LBL_FG_COLOR);
	DrawString(VER_LBL_X,VER_LBL_Y,"Ver Num");
	DrawString(VER_NUM_X,VER_NUM_Y,"1.0");
	
	//DrawImage(LOGO_X,LOGO_Y,(uint8_t *)gImage_bioxiaLogo);
    DrawImage(LOGO_X,LOGO_Y,(uint8_t *)gImage_imsetLogo);
    //DrawImage(LOGO_X,LOGO_Y,(uint8_t *)gImage_himedia_logo);
	
//	DrawString(DATE_X,DATE_Y,"30 DEC 2015");
//	DrawString(TIME_X,TIME_Y,"16:25:36");
	
	SetColor(BTN_LBL_BG_COLOR,BTN_LBL_FG_COLOR);
	DrawRectangle(BUTTON_1_X, BUTTON_1_Y,BUTTON_1_W,BUTTON_1_H,1);
	DrawImage(BTN_1_ICON_X,BTN_1_ICON_Y,(uint8_t *)gImage_autoMode);
	SetFont(&arial_24ptFontInfo);
	DrawStringInCenter(BTN_1_TXT_X,BTN_1_TXT_Y,BTN_1_TXT_W,BTN_1_TXT_H,"HYPOXIC");
    
	
	DrawRectangle(BUTTON_2_X, BUTTON_2_Y,BUTTON_2_W,BUTTON_2_H,1);
	DrawImage(BTN_2_ICON_X,BTN_2_ICON_Y,(uint8_t *)gImage_cycle);
	DrawStringInCenter(BTN_2_TXT_X,BTN_2_TXT_Y,BTN_2_TXT_W,BTN_2_TXT_H,"HYPOXIC");
  DrawStringInCenter(BTN_2_TXT_2_X,BTN_2_TXT_2_Y,BTN_2_TXT_2_W,BTN_2_TXT_2_H,"CYCLE");
	
	DrawRectangle(BUTTON_3_X, BUTTON_3_Y,BUTTON_3_W,BUTTON_3_H,1);
	DrawImage(BTN_3_ICON_X,BTN_3_ICON_Y,(uint8_t *)gImage_log);
  DrawStringInCenter(BTN_3_TXT_X,BTN_3_TXT_Y,BTN_3_TXT_W,BTN_3_TXT_H,"LOG");
	
	
	DrawRectangle(BUTTON_4_X, BUTTON_4_Y,BUTTON_4_W,BUTTON_4_H ,1);
	DrawImage(BTN_4_ICON_X,BTN_4_ICON_Y,(uint8_t *)gImage_settings);
  DrawStringInCenter(BTN_4_TXT_X,BTN_4_TXT_Y,BTN_4_TXT_W,BTN_4_TXT_H,"SETTINGS");
	EnableDateTimeInScreen();
}

void SetHomeScreen(void)
{
	AddButton(BUTTON_1_X, BUTTON_1_Y,BUTTON_1_W,BUTTON_1_H,&btn1Pressed,&btn1Released,NULL);
  AddButton(BUTTON_2_X, BUTTON_2_Y,BUTTON_2_W,BUTTON_2_H,&btn2Pressed,&btn2Released,NULL);
  AddButton(BUTTON_3_X, BUTTON_3_Y,BUTTON_3_W,BUTTON_3_H,&btn3Pressed,&btn3Released,NULL);
	AddButton(BUTTON_4_X, BUTTON_4_Y,BUTTON_4_W,BUTTON_4_H ,&btn4Pressed,&btn4Released,NULL);
}

void TaskHomeScreen(void)
{
	
}

void HideHomeScreen(void)
{
	
}

window_t homescreenWindow = 
{
	'\0',
	ShowHomeScreen,
	SetHomeScreen,
	TaskHomeScreen,
	HideHomeScreen
};
