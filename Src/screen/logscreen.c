#include "logscreengui.h"
#include "logscreen.h"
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
#include "usb_mass_storage.h"
#include "crc.h"


uint8_t flagSaveInProgress = 0;
uint8_t clearLogInProgress = 0;
uint32_t totalNumberOfLogs;

// scroll bar variables
uint32_t currentPage = 0;
uint32_t totalNumberOfPage = 0;
uint32_t navigationRectHeight = 0;
uint32_t navigationYPos = 0;
float currentPageYMultiplier = 0;

#define NUM_LOGS_PER_PAGE	7
#define NUM_BYTE_EACH_LOG	50

uint8_t pageBuffer[NUM_LOGS_PER_PAGE][TABLE_NUM_COLS][NUM_BYTE_EACH_LOG];

void ShowLogScreenScreen(void);
void DrawNavigationRect(void)
{
	navigationYPos = (uint32_t)( SCROLL_RECT_Y + (currentPage*currentPageYMultiplier) + 1);
	
	// clear scroll rectangle
	SetColor(LOG_SCREEN_BG_COLOR,LOG_SCREEN_BG_COLOR);
	FillRectangle(SCROLL_RECT_X+1,SCROLL_RECT_Y+1,SCROLL_RECT_W-2,SCROLL_RECT_H-2);
	
	// draw navigation rectangle
	SetColor(NAV_RECT_BG_COLOR,NAV_RECT_BG_COLOR);
	FillRectangle(NAVIGATION_RECT_X,navigationYPos,NAVIGATION_RECT_W,navigationRectHeight);
}

void DrawCurrentPage(void)
{
	uint8_t i,j;
	uint32_t logIndex;
  uint16_t checksum;
	loggingMemory_t* logData;
	
	//first load the data into buffer
	for(i = 0; i < NUM_LOGS_PER_PAGE; i++)
	{
		logIndex = i + currentPage*NUM_LOGS_PER_PAGE;
		if(logIndex < totalNumberOfLogs)
		{
			logData = GetLog(logIndex);
      checksum = GetCRC((uint8_t *)logData,26);
      if(checksum == logData->checksum)
      {
        snprintf((char *)pageBuffer[i][0],NUM_BYTE_EACH_LOG,"%02u/%02u/%02u %02u:%02u:%02u",logData->timestamp.date,
        logData->timestamp.month,logData->timestamp.year,logData->timestamp.hours,logData->timestamp.mins,logData->timestamp.secs);
        snprintf((char *)pageBuffer[i][1],NUM_BYTE_EACH_LOG,"%5.2f",logData->oxygen);
        snprintf((char *)pageBuffer[i][2],NUM_BYTE_EACH_LOG,"%5.2f",logData->chamberPressure);
        snprintf((char *)pageBuffer[i][3],NUM_BYTE_EACH_LOG,"%5.2f",logData->temperature);
        snprintf((char *)pageBuffer[i][4],NUM_BYTE_EACH_LOG,"%5.2f",logData->humidity);
      }
			else
      {
        for(j = 0; j < 5; j++)
        {
          memset(pageBuffer[i][j],'\0',50);
        }
      }
		}
		else
		{
			//clear the page if it not available
			for(j = 0; j < 5; j++)
			{
				memset(pageBuffer[i][j],'\0',50);
			}
		}
	}
    
	for(j = 0; j < NUM_LOGS_PER_PAGE;j++)
	{
		SetColor(LOG_SCREEN_BG_COLOR,LOG_SCREEN_BG_COLOR);
		FillRectangle(TABLE_X,(TABLE_Y + j*TABLE_ICON_H + TABLE_ICON_H),TABLE_COL_1_W,TABLE_ICON_H);
		SetColor(TABLE_BG_COLOR,TABLE_LINE_COLOR);
		DrawRectangle(TABLE_X,(TABLE_Y + j*TABLE_ICON_H + TABLE_ICON_H),TABLE_COL_1_W,TABLE_ICON_H,1);
		SetFont(&arial_16ptFontInfo);
		SetColor(LOG_SCREEN_BG_COLOR,0x0000);
		DrawStringInCenter(TABLE_X,(TABLE_Y + j*TABLE_ICON_H+ TABLE_ICON_H),TABLE_COL_1_W,TABLE_ICON_H,pageBuffer[j][0]);
	}
	
	for(i = 0; i < (TABLE_NUM_COLS-1);i++)
	{
		for(j = 0; j < NUM_LOGS_PER_PAGE;j++)
		{
			SetColor(LOG_SCREEN_BG_COLOR,LOG_SCREEN_BG_COLOR);
			FillRectangle((TABLE_X + i*TABLE_ICON_W + TABLE_COL_1_W),(TABLE_Y + j*TABLE_ICON_H+ TABLE_ICON_H),TABLE_ICON_W,TABLE_ICON_H);
			SetColor(TABLE_BG_COLOR,TABLE_LINE_COLOR);
			DrawRectangle((TABLE_X + i*TABLE_ICON_W + TABLE_COL_1_W),(TABLE_Y + j*TABLE_ICON_H+ TABLE_ICON_H),TABLE_ICON_W,TABLE_ICON_H,1);
			SetFont(&arial_16ptFontInfo);
			SetColor(LOG_SCREEN_BG_COLOR,0x0000);
			DrawStringInCenter((TABLE_X + i*TABLE_ICON_W + TABLE_COL_1_W),(TABLE_Y + j*TABLE_ICON_H+ TABLE_ICON_H),TABLE_ICON_W,TABLE_ICON_H,pageBuffer[j][i+1]);
		}
	}
	
}

void ClearTableRegion(void)
{
  SetColor(LOG_SCREEN_BG_COLOR,LOG_SCREEN_BG_COLOR);
	FillRectangle(TABLE_X,TABLE_Y,(TABLE_W+DOWN_ARROW_W + 25),TABLE_H);
}

void DrawScrollBar(uint32_t totalPages)
{
	totalNumberOfPage = totalPages;
	// calculate the height of the navigation rectangle 
	navigationRectHeight = ((SCROLL_RECT_H - 2) / totalPages);
	if(navigationRectHeight < MIN_NAV_HEIGHT)
	{
		navigationRectHeight = MIN_NAV_HEIGHT;
	}
	currentPage = 0;
	currentPageYMultiplier = (float)((float)(SCROLL_RECT_H - navigationRectHeight)/(float)totalNumberOfPage);
	DrawCurrentPage();
	DrawNavigationRect();
}

void scrollUp(void)
{
	if(currentPage > 0)
	{
		currentPage--;
		DrawCurrentPage();
		DrawNavigationRect();
	}
}

void scrollDown(void)
{
	if(currentPage < totalNumberOfPage)
	{
		currentPage++;
		DrawCurrentPage();
		DrawNavigationRect();
	}
}

void ClearLogButtons(void)
{
  SetColor(LOG_SCREEN_BG_COLOR,LOG_SCREEN_BG_COLOR);
	FillRectangle(0,LOG_SAVE_IMG_Y,800,LOG_SAVE_IMG_H+5);
}

void logClearYesPressCb(void)
{

}
void logClearYesRelCb(void)
{
  if(clearLogInProgress == 1 && flagSaveInProgress == 0)
  {
    SetColor(LOG_SCREEN_BG_COLOR,0x0000);
    FillRectangle(LOG_CLEAR_CONFIRM_MSG_X,LOG_CLEAR_CONFIRM_MSG_Y,LOG_CLEAR_CONFIRM_MSG_W,LOG_CLEAR_CONFIRM_MSG_H);
    DrawStringInCenter(LOG_CLEAR_CONFIRM_MSG_X,LOG_CLEAR_CONFIRM_MSG_Y,LOG_CLEAR_CONFIRM_MSG_W,LOG_CLEAR_CONFIRM_MSG_H,"Clearing Please Wait...");
    FillRectangle(LOG_CLEAR_CONFIRM_MSG_X_2,LOG_CLEAR_CONFIRM_MSG_Y_2,LOG_CLEAR_CONFIRM_MSG_W,LOG_CLEAR_CONFIRM_MSG_H);
   ClearAllLogs();
    
    ShowLogScreenScreen();
  }
}
void logClearNoPressCb(void)
{

}
void logClearNoRelCb(void)
{
  if(clearLogInProgress == 1 && flagSaveInProgress == 0)
  {
      ShowLogScreenScreen();
  }
}


void ShowClearLogConfirmWindow(void)
{
  ClearTableRegion();
  ClearLogButtons();
  SetFont(&arial_24ptFontInfo);
  SetColor(LOG_SCREEN_BG_COLOR,0x0000);
  FillRectangle(LOG_CLEAR_CONFIRM_MSG_X,LOG_CLEAR_CONFIRM_MSG_Y,LOG_CLEAR_CONFIRM_MSG_W,LOG_CLEAR_CONFIRM_MSG_H);
  DrawStringInCenter(LOG_CLEAR_CONFIRM_MSG_X,LOG_CLEAR_CONFIRM_MSG_Y,LOG_CLEAR_CONFIRM_MSG_W,LOG_CLEAR_CONFIRM_MSG_H,"Are you sure want to clear?");
  DrawStringInCenter(LOG_CLEAR_CONFIRM_MSG_X_2,LOG_CLEAR_CONFIRM_MSG_Y_2,LOG_CLEAR_CONFIRM_MSG_W,LOG_CLEAR_CONFIRM_MSG_H,"Clearing this will erase all Log history");
  DrawImage(LOG_CLEAR_YES_X,LOG_CLEAR_YES_Y,(uint8_t *)gImage_log_yes);
  DrawImage(LOG_CLEAR_NO_X,LOG_CLEAR_NO_Y,(uint8_t *)gImage_log_no);
  
  AddButton(LOG_CLEAR_YES_X, LOG_CLEAR_YES_Y,LOG_CLEAR_YES_W,LOG_CLEAR_YES_H,&logClearYesPressCb,&logClearYesRelCb,NULL);
  AddButton(LOG_CLEAR_NO_X,LOG_CLEAR_NO_Y,LOG_CLEAR_NO_W,LOG_CLEAR_NO_H,&logClearNoPressCb,&logClearNoRelCb,NULL);
}

void saveLogPressCb(void)
{
	
}

void saveLogRelCb(void)
{
	if(flagSaveInProgress == 0 && clearLogInProgress == 0)
  {
    flagSaveInProgress = 1;
    ClearTableRegion();
    ShowLoggingStatus("Please Insert USB drive");
  }
    
}

void clearLogPressCb(void)
{

}

void clearLogRelCb(void)
{
  if(clearLogInProgress == 0 && flagSaveInProgress == 0)
  {
    clearLogInProgress = 1;
    ShowClearLogConfirmWindow();
  }
}

void cancelLogPressCb(void)
{
	
}

void cancelLogRelCb(void)
{
	if(clearLogInProgress == 0)
  {
    flagSaveInProgress = 0;
    ShowWindow(&homescreenWindow);
  }
}

void scrollUpLogPressCb(void)
{}
void scrollUpLogRelCb(void)
{
	if(flagSaveInProgress==0)
  {
      scrollUp();
  }
}
void scrollDownLogPressCb(void)
{}
void scrollDownLogRelCb(void)
{
	if(flagSaveInProgress==0)
  {
    scrollDown();
  }
}


void ShowLoggingStatus(uint8_t *msg)
{
	SetFont(&arial_24ptFontInfo);
    SetColor(LOG_SCREEN_BG_COLOR,0x0000);
    FillRectangle(LOG_STATUS_MSG_X,LOG_STATUS_MSG_Y,LOG_STATUS_MSG_W,LOG_STATUS_MSG_H);
    DrawStringInCenter(LOG_STATUS_MSG_X,LOG_STATUS_MSG_Y,LOG_STATUS_MSG_W,LOG_STATUS_MSG_H,msg);
}

void ShowLoggingProgressBar(uint32_t currentLog,uint32_t totalNumLogs)
{
  uint32_t rectW;
  SetColor(TABLE_BG_COLOR,TABLE_LINE_COLOR);
  DrawRectangle(LOG_PRG_OUTER_RECT_X,LOG_PRG_OUTER_RECT_Y,LOG_PRG_OUTER_RECT_W,LOG_PRG_OUTER_RECT_H,1);
  rectW = (currentLog*LOG_PRG_BAR_W)/totalNumLogs;
  SetColor(LOG_PRG_BAR_COLOR,LOG_PRG_BAR_COLOR);
  FillRectangle(LOG_PRG_BAR_X,LOG_PRG_BAR_Y,rectW,LOG_PRG_BAR_H);
}
	
void DrawTable(void)
{
	uint8_t i,j;
	totalNumberOfLogs = GetTotalNumberOfLogs();
  if(totalNumberOfLogs > 0)
  {
    SetColor(TABLE_BG_COLOR,TABLE_LINE_COLOR);
    for(j = 0; j < TABLE_NUM_ROWS;j++)
    {
      DrawRectangle(TABLE_X,(TABLE_Y + j*TABLE_ICON_H),TABLE_COL_1_W,TABLE_ICON_H,1);
    }
      
    for(i = 0; i < (TABLE_NUM_COLS-1);i++)
    {
      for(j = 0; j < TABLE_NUM_ROWS;j++)
      {
        DrawRectangle((TABLE_X + i*TABLE_ICON_W + TABLE_COL_1_W),(TABLE_Y + j*TABLE_ICON_H),TABLE_ICON_W,TABLE_ICON_H,1);
      }
    }
    
    DrawImage(UP_ARROW_X,UP_ARROW_Y,(uint8_t *)gImage_log_scroll_up_image);
    DrawImage(DOWN_ARROW_X,DOWN_ARROW_Y,(uint8_t *)gImage_log_scroll_down_image);
    DrawRectangle(SCROLL_RECT_X,SCROLL_RECT_Y,SCROLL_RECT_W,SCROLL_RECT_H,1);
    
    SetFont(&arial_16ptFontInfo);
    SetColor(LOG_SCREEN_BG_COLOR,TABLE_HEADING_COLOR);
    DrawStringInCenter(TABLE_X,TABLE_Y,TABLE_COL_1_W,TABLE_ICON_H,"DATE & TIME");
    
    DrawStringInCenter(TABLE_X+TABLE_COL_1_W,TABLE_Y,TABLE_ICON_W,TABLE_ICON_H,"OXYGEN");
    DrawStringInCenter(TABLE_X+TABLE_COL_1_W+TABLE_ICON_W,TABLE_Y,TABLE_ICON_W,TABLE_ICON_H,"PRESSURE");
    DrawStringInCenter(TABLE_X+TABLE_COL_1_W+2*TABLE_ICON_W,TABLE_Y,TABLE_ICON_W,TABLE_ICON_H,"TEMP");
    DrawStringInCenter(TABLE_X+TABLE_COL_1_W+3*TABLE_ICON_W,TABLE_Y,TABLE_ICON_W,TABLE_ICON_H,"HUMIDITY");
    
    DrawScrollBar(totalNumberOfLogs/NUM_LOGS_PER_PAGE);
  }
  else
  {
    ShowLoggingStatus("No log available");
  }
}

void ShowLogScreenScreen(void)
{
	// draw label
	// add button for save, cancel and set values
	LCD_Clear(LOG_SCREEN_BG_COLOR);
	
	//Main Label
	SetFont(&arial_34ptFontInfo);
	SetColor(LOG_LBL_BG_COLOR,LOG_LBL_FG_COLOR);
	DrawStringInCenter(LOG_LBL_X,LOG_LBL_Y,LOG_LBL_W,LOG_LBL_H,"LOG");
	
	//Save & Cancel imagesize
	DrawImage(LOG_SAVE_IMG_X,LOG_SAVE_IMG_Y,(uint8_t *)gImage_save_calib_set);
	DrawImage(LOG_CANCEL_IMG_X,LOG_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_calib_set);
  DrawImage(LOG_CLEAR_X,LOG_CLEAR_Y,(uint8_t *)gImage_clear_log);
  
	
	DrawTable();
	
	flagSaveInProgress = 0;
  clearLogInProgress = 0;
}

void SetLogScreenScreen(void)
{
	AddButton(LOG_SAVE_IMG_X, LOG_SAVE_IMG_Y,LOG_SAVE_IMG_W,LOG_SAVE_IMG_H,&saveLogPressCb,&saveLogRelCb,NULL);
	AddButton(LOG_CANCEL_IMG_X, LOG_CANCEL_IMG_Y,LOG_CANCEL_IMG_W,LOG_CANCEL_IMG_H,&cancelLogPressCb,&cancelLogRelCb,NULL);
  AddButton(UP_ARROW_X, UP_ARROW_Y,UP_ARROW_W,UP_ARROW_H,&scrollUpLogPressCb,&scrollUpLogRelCb,NULL);
  AddButton(DOWN_ARROW_X, DOWN_ARROW_Y,DOWN_ARROW_W,DOWN_ARROW_H,&scrollDownLogPressCb,&scrollDownLogRelCb,NULL);
  AddButton(LOG_CLEAR_X,LOG_CLEAR_Y,LOG_CLEAR_W,LOG_CLEAR_H,&clearLogPressCb,&clearLogRelCb,NULL);
}


void TaskLogScreenScreen(void)
{
	if(flagSaveInProgress == 1)
	{
		USBHostBackGroundTask();
	}
}

void HideLogScreenScreen(void)
{
	
}

window_t logScreenWindow = 
{
	'\0',
	ShowLogScreenScreen,
	SetLogScreenScreen,
	TaskLogScreenScreen,
	HideLogScreenScreen
};