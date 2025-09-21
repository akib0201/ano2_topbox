#ifndef __WINDOWMANAGER_H
#define __WINDOWMANAGER_H

#include "stm32f4xx_hal.h"

typedef void (*btnCbFn_t)(void);

typedef struct
{
	uint16_t x1;
	uint16_t y1;
	uint16_t x2;
	uint16_t y2;
	btnCbFn_t btnPressedCb;
	btnCbFn_t btnReleasedCb;
	btnCbFn_t btnRepeatedCb;
	uint16_t btnID;
}btnInfo_t;

typedef enum 
{
	TOUCH_PRESSED,
	TOUCH_RELEASED,
	TOUCH_REPEATED
}btnStates_t;

typedef struct window
{
	struct window *parent;
	void (*show)(void);
	void (*set)(void);
	void (*task)(void);
	void (*hide)(void);
}window_t;

void ShowWindow(window_t *windowHdl);
void HideWindow(window_t *windowHdl);


//returns 1 if no error 
uint8_t AddButton(uint16_t x,uint16_t y,uint16_t w,uint16_t h,btnCbFn_t btnPressedCbPtr,btnCbFn_t btnReleasedCbPtr,btnCbFn_t btnRepeatedCbPtr);
void RemoveAllButton(void);
void RemoveButton(uint16_t buttonID);

// should be called in while looop will scan the input touch
void WindowHandler(void);


#endif