#ifndef __KEYBOARDSCREEN_H
#define __KEYBOARDSCREEN_H
#include "windowmanager.h"

typedef enum
{
	KEY_NO_SYMBOL,
	KEY_COLON,
	KEY_FORWARD_SLASH
}keySymbol_t;

typedef enum
{
	KEY_INTEGER,
	KEY_FLOAT
}keyValues_t;
extern window_t keyboardWindow;
void SetKeyboardDetails(uint8_t *lbl, uint8_t *range,keySymbol_t keySymbol,keyValues_t keyValue,void (*retCb)(uint8_t *result));
void EnableKeyboardPassword(void);
void EnablePasswordSuccessWindow(window_t *passSuccessWindow);
#endif