#include "windowmanager.h"
#include "touchscreen.h"

#define MAX_BTN_INFO	50

btnInfo_t btnQueue[MAX_BTN_INFO];
uint8_t numButtonsInQueue = 0;
window_t *currentWindow = '\0';

uint8_t AddButton(uint16_t x,uint16_t y,uint16_t w,uint16_t h,btnCbFn_t btnPressedCbPtr,btnCbFn_t btnReleasedCbPtr,btnCbFn_t btnRepeatedCbPtr)
{
	if(numButtonsInQueue < MAX_BTN_INFO)
	{
		btnQueue[numButtonsInQueue].x1 = x;
        btnQueue[numButtonsInQueue].y1 = y;
        btnQueue[numButtonsInQueue].x2 = x+w;
        btnQueue[numButtonsInQueue].y2 = y+h;
        btnQueue[numButtonsInQueue].btnPressedCb = btnPressedCbPtr;
        btnQueue[numButtonsInQueue].btnReleasedCb = btnReleasedCbPtr;
        btnQueue[numButtonsInQueue].btnRepeatedCb = btnRepeatedCbPtr;
        btnQueue[numButtonsInQueue].btnID = numButtonsInQueue;
        
		numButtonsInQueue++;
		return 1;
	}
	else
	{
		return 0;
	}
}

void RemoveAllButton(void)
{
	numButtonsInQueue = 0;
}

void RemoveButton(uint16_t btnID)
{
	
}

// returns 1 if a valid region is found
// else will return 0 
uint8_t CheckButtonCb(uint16_t x,uint16_t y,uint8_t *resultBtnID)
{
	uint8_t i;
	for(i = 0; i < numButtonsInQueue; i++)
	{
		if(x >= btnQueue[i].x1 && x <= btnQueue[i].x2 && y >= btnQueue[i].y1 && y <= btnQueue[i].y2)
		{
			break;
		}
	}
	if(i != numButtonsInQueue)
	{
		*resultBtnID = i;
		return 1;
	}
	else
	{
		return 0;
	}
}

void WindowHandler(void)
{
	// the btn State is set to 1 when it is pressed and remains in this state 
	static uint8_t btnState = 0;
	static Coordinate touchPoint;
	Coordinate *Ptr;
	static uint8_t btnID;
	Ptr = Read_XPT2046();
	if(Ptr != (void*)0)
	{
		if(btnState == 0)
		{
			getDisplayPoint(&touchPoint,Ptr);
			if(CheckButtonCb(touchPoint.x,touchPoint.y,&btnID))
			{
				if(btnQueue[btnID].btnPressedCb != '\0')
				{
					btnQueue[btnID].btnPressedCb();
				}
                btnState = 1;
			}
		}
	}
	else
	{
		if(btnState == 1)
		{
			if(btnQueue[btnID].btnReleasedCb != '\0')
			{
				btnQueue[btnID].btnReleasedCb();
			}
		}
		btnState = 0;
	}
  
  currentWindow->task();
}

void ShowWindow(window_t *windowHdl)
{
	if(windowHdl != '\0')
	{
		RemoveAllButton();
		windowHdl->show();
		windowHdl->set();
		currentWindow = windowHdl;
	}
}

void HideWindow(window_t *windowHdl)
{
	RemoveAllButton();
}
