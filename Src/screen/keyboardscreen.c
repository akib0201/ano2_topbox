/**
 *  @file keyboardscreen.c
 *  @brief Implementaion of keyboardscreen 
 *  
 *  The keyboard is also one of the window whenever keyboardwindow is to be shown SetDetails of 
 *  keyboardwindow and SetParent of Window manager should be called before calling the show window function
 *  
 *  
 *  @bugs No known bugs
 *  @date 17:37 31 January 2016
 *  @author Gopal
 */
#include "keyboardscreen.h"
#include "keyboardscreengui.h"
#include "windowmanager.h"
#include "string.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "SSD1963.h"
#include "fonts.h"
#include "hypoxiccyclescreen.h"

#define MAX_NUM_KEYS	8
static uint8_t labelBuff[50];
static uint8_t rangeBuff[50];
void (*keyboardRetCb)(uint8_t *result);
static uint8_t enteredKey[20];
static uint8_t enteredPassword[10];
static uint8_t enteredKeyCount = 0;
static uint8_t passKeyCount = 0;
//static uint8_t dotCount = 0;
static uint8_t currentSymbol[2] = ":";
static keySymbol_t currentKeySymbol = KEY_NO_SYMBOL;
static keyValues_t currentKeyValue = KEY_INTEGER;
static uint8_t enablePassword = 0;
static uint8_t enablePassSuccessWindow = 0;

static uint8_t setPassword[4] = "1583";

window_t *passwordSuccessWindow = NULL;

#define PASSWORD_LENGTH         4

void ShowKeyboard(void);
void keyEnterReleaseCb(void);
/**
 *  @brief This function will set the required parameters of keyboard before showing the keyboard
 *  
 *  @param [in] lbl heading of the keyboard
 *  @param [in] range value to be entered in the keyboard should be with in this range
 *  @param [in] keySymbol is the symbol to be shown in the keyboard can be 
 *  			KEY_NO_SYMBOL,
				KEY_SEMICOLON,
				KEY_FORWARD_SLASH
 *  @param [in] keyValue will specify whether it is an integer or float value
 *  @param [in] retCb callback function pointer that will be called when the enter key of the keyboard is pressed
 *  @return no return val
 *  
 *  @details Details
 */
void SetKeyboardDetails(uint8_t *lbl, uint8_t *range,keySymbol_t keySymbol,keyValues_t keyValue,void (*retCb)(uint8_t *result))
{
	strncpy((char *)labelBuff,(const char *)lbl,sizeof(labelBuff));
	strncpy((char *)rangeBuff,(const char *)range,sizeof(rangeBuff));
	currentKeySymbol = keySymbol;
	currentKeyValue = keyValue;
	keyboardRetCb = retCb;
    enablePassword = 0;
    enablePassSuccessWindow = 0;
}

void EnableKeyboardPassword(void)
{
    enablePassword = 1;
}

void EnablePasswordSuccessWindow(window_t *passSuccessWindow)
{
    enablePassSuccessWindow = 1;
    passwordSuccessWindow = passSuccessWindow;
}

uint8_t passKeyStar[10];

void addKey(uint8_t key)
{
	uint8_t i;
    if(enablePassword == 0)
    {
        if(enteredKeyCount < MAX_NUM_KEYS)
        {
            if(key < 10)
            {
                enteredKey[enteredKeyCount] = key + '0';
            }
            else
            {
                enteredKey[enteredKeyCount] = key;
            }
            enteredKeyCount++;
            enteredKey[enteredKeyCount] = '\0';
            SetFont(&arial_24ptFontInfo);
            SetColor(KEYBOARD_TEXTBOX_BG_COLOR,KEYBOARD_TEXTBOX_FG_COLOR);
            FillRectangle(KEYBOARD_TEXTBOX_X + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_Y + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_W - (2*KEYBOARD_TEXTBOX_OUTLINE_W),KEYBOARD_TEXTBOX_H - (2*KEYBOARD_TEXTBOX_OUTLINE_W));
            DrawString(KEYBOARD_TEXTBOX_TXT_X,KEYBOARD_TEXTBOX_TXT_Y,enteredKey);
        }
    }
    else
    {
        if(passKeyCount < PASSWORD_LENGTH)
        {
            if(key < 10)
            {
                enteredPassword[passKeyCount] = key + '0';
                passKeyCount++;
                
                SetFont(&arial_24ptFontInfo);
                SetColor(KEYBOARD_TEXTBOX_BG_COLOR,KEYBOARD_TEXTBOX_FG_COLOR);
                FillRectangle(KEYBOARD_TEXTBOX_X + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_Y + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_W - (2*KEYBOARD_TEXTBOX_OUTLINE_W),KEYBOARD_TEXTBOX_H - (2*KEYBOARD_TEXTBOX_OUTLINE_W));
                for(i = 0; i < passKeyCount; i++)
                {
                    passKeyStar[i] = '*';
                }
                passKeyStar[i] = '\0';
                DrawString(KEYBOARD_TEXTBOX_TXT_X,KEYBOARD_TEXTBOX_TXT_Y,passKeyStar);

                    
                
                if(passKeyCount == PASSWORD_LENGTH)
                {
                    if(memcmp((const char *)enteredPassword,(const char *)setPassword,PASSWORD_LENGTH) == 0)
                    {
                        enablePassword = 0;
                        if(enablePassSuccessWindow == 0)
                        {
                            ShowKeyboard();
                        }
                        else
                        {
                            ShowWindow(passwordSuccessWindow);
                        }
                        
                    }
                }
                
            }
            
        }
        
    }
}


void key1PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
    SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_1_X,KEY_1_Y,KEY_1_W,KEY_1_H);
	DrawStringInCenter(KEY_1_X,KEY_1_Y,KEY_1_W,KEY_1_H,"1");
}

void key1ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_1_X,KEY_1_Y,KEY_1_W,KEY_1_H);
	DrawStringInCenter(KEY_1_X,KEY_1_Y,KEY_1_W,KEY_1_H,"1");
	addKey(1);
}

void key2PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_2_X,KEY_2_Y,KEY_2_W,KEY_2_H);
	DrawStringInCenter(KEY_2_X,KEY_2_Y,KEY_2_W,KEY_2_H,"2");
}

void key2ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_2_X,KEY_2_Y,KEY_2_W,KEY_2_H);
	DrawStringInCenter(KEY_2_X,KEY_2_Y,KEY_2_W,KEY_2_H,"2");
	addKey(2);
}

void key3PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_3_X,KEY_3_Y,KEY_3_W,KEY_3_H);
	DrawStringInCenter(KEY_3_X,KEY_3_Y,KEY_3_W,KEY_3_H,"3");
}

void key3ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_3_X,KEY_3_Y,KEY_3_W,KEY_3_H);
	DrawStringInCenter(KEY_3_X,KEY_3_Y,KEY_3_W,KEY_3_H,"3");
	addKey(3);
}


void key4PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_4_X,KEY_4_Y,KEY_4_W,KEY_4_H);
	DrawStringInCenter(KEY_4_X,KEY_4_Y,KEY_4_W,KEY_4_H,"4");
}
void key4ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_4_X,KEY_4_Y,KEY_4_W,KEY_4_H);
	DrawStringInCenter(KEY_4_X,KEY_4_Y,KEY_4_W,KEY_4_H,"4");
	addKey(4);
}

void key5PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_5_X,KEY_5_Y,KEY_5_W,KEY_5_H);
	DrawStringInCenter(KEY_5_X,KEY_5_Y,KEY_5_W,KEY_5_H,"5");
}
void key5ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_5_X,KEY_5_Y,KEY_5_W,KEY_5_H);
	DrawStringInCenter(KEY_5_X,KEY_5_Y,KEY_5_W,KEY_5_H,"5");
	addKey(5);
}

void key6PressCb(void) 	
{
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_6_X,KEY_6_Y,KEY_6_W,KEY_6_H);
	DrawStringInCenter(KEY_6_X,KEY_6_Y,KEY_6_W,KEY_6_H,"6");
}
void key6ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_6_X,KEY_6_Y,KEY_6_W,KEY_6_H);
	DrawStringInCenter(KEY_6_X,KEY_6_Y,KEY_6_W,KEY_6_H,"6");
	addKey(6);
}

void keyClearPressCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_7_X,KEY_7_Y,KEY_7_W,KEY_7_H);
	DrawStringInCenter(KEY_7_X,KEY_7_Y,KEY_7_W,KEY_7_H,"<");
}
void keyClearReleaseCb(void)
{
	if(enablePassword == 0)
    {
        SetFont(&arial_24ptFontInfo);
        if(enteredKeyCount > 0)
        {
            enteredKeyCount--;
            enteredKey[enteredKeyCount] = '\0';
            SetColor(KEYBOARD_TEXTBOX_BG_COLOR,KEYBOARD_TEXTBOX_FG_COLOR);
            FillRectangle(KEYBOARD_TEXTBOX_X + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_Y + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_W - (2*KEYBOARD_TEXTBOX_OUTLINE_W),KEYBOARD_TEXTBOX_H - (2*KEYBOARD_TEXTBOX_OUTLINE_W));
            DrawString(KEYBOARD_TEXTBOX_TXT_X,KEYBOARD_TEXTBOX_TXT_Y,enteredKey);
        }
    }
    else
    {
        SetFont(&arial_24ptFontInfo);
        if(passKeyCount > 0)
        {
            passKeyCount--;
            enteredPassword[passKeyCount] = '\0';
            passKeyStar[passKeyCount] = '\0';
            SetColor(KEYBOARD_TEXTBOX_BG_COLOR,KEYBOARD_TEXTBOX_FG_COLOR);
            FillRectangle(KEYBOARD_TEXTBOX_X + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_Y + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_W - (2*KEYBOARD_TEXTBOX_OUTLINE_W),KEYBOARD_TEXTBOX_H - (2*KEYBOARD_TEXTBOX_OUTLINE_W));
            DrawString(KEYBOARD_TEXTBOX_TXT_X,KEYBOARD_TEXTBOX_TXT_Y,passKeyStar);
        }
    }
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_7_X,KEY_7_Y,KEY_7_W,KEY_7_H);
	DrawStringInCenter(KEY_7_X,KEY_7_Y,KEY_7_W,KEY_7_H,"<");
}

void key7PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_8_X,KEY_8_Y,KEY_8_W,KEY_8_H);
	DrawStringInCenter(KEY_8_X,KEY_8_Y,KEY_8_W,KEY_8_H,"7");
}
void key7ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_8_X,KEY_8_Y,KEY_8_W,KEY_8_H);
	DrawStringInCenter(KEY_8_X,KEY_8_Y,KEY_8_W,KEY_8_H,"7");
	addKey(7);
}

void key8PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_9_X,KEY_9_Y,KEY_9_W,KEY_9_H);
	DrawStringInCenter(KEY_9_X,KEY_9_Y,KEY_9_W,KEY_9_H,"8");
}
void key8ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_9_X,KEY_9_Y,KEY_9_W,KEY_9_H);
	DrawStringInCenter(KEY_9_X,KEY_9_Y,KEY_9_W,KEY_9_H,"8");
	addKey(8);
}

void key9PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_10_X,KEY_10_Y,KEY_10_W,KEY_10_H);
	DrawStringInCenter(KEY_10_X,KEY_10_Y,KEY_10_W,KEY_10_H,"9");
}
void key9ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_10_X,KEY_10_Y,KEY_10_W,KEY_10_H);
	DrawStringInCenter(KEY_10_X,KEY_10_Y,KEY_10_W,KEY_10_H,"9");
	addKey(9);
}

void key0PressCb(void) 	
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_11_X,KEY_11_Y,KEY_11_W,KEY_11_H);
	DrawStringInCenter(KEY_11_X,KEY_11_Y,KEY_11_W,KEY_11_H,"0");
}
void key0ReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_11_X,KEY_11_Y,KEY_11_W,KEY_11_H);
	DrawStringInCenter(KEY_11_X,KEY_11_Y,KEY_11_W,KEY_11_H,"0");
	addKey(0);
}

void keyDotPressCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_12_X,KEY_12_Y,KEY_12_W,KEY_12_H);
	DrawStringInCenter(KEY_12_X,KEY_12_Y,KEY_12_W,KEY_12_H,".");
}
void keyDotReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_12_X,KEY_12_Y,KEY_12_W,KEY_12_H);
	DrawStringInCenter(KEY_12_X,KEY_12_Y,KEY_12_W,KEY_12_H,".");
	addKey('.');
}

void keySymbolPressCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_13_X,KEY_13_Y,KEY_13_W,KEY_13_H);
	DrawStringInCenter(KEY_13_X,KEY_13_Y,KEY_13_W,KEY_13_H,currentSymbol);
}
void keySymbolReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
	FillRectangle(KEY_13_X,KEY_13_Y,KEY_13_W,KEY_13_H);
	DrawStringInCenter(KEY_13_X,KEY_13_Y,KEY_13_W,KEY_13_H,currentSymbol);
	addKey(':');
}

void keyboardClosePressCb(void)
{
	SetFont(&arial_24ptFontInfo);
    SetColor(KEY_BG_COLOR,RED); 
	FillRectangle(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_14_H);
	DrawStringInCenter(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_13_H,"X");
}
void keyboardCloseReleaseCb(void)
{
	SetFont(&arial_24ptFontInfo);
	SetColor(KEY_BG_COLOR,RED); 
	FillRectangle(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_14_H);
	DrawStringInCenter(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_13_H,"X");
  SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
  SetColor(0xFFFF,0xFFFF);
	FillRectangle(KEYBOARD_RECT_X,KEYBOARD_RECT_Y,KEYBOARD_RECT_W,KEYBOARD_RECT_H);
  ShowWindow(keyboardWindow.parent);
}

void DrawEnterKey(bool pressed)
{
	SetFont(&arial_16ptFontInfo);
  if(pressed == FALSE)
  {
    SetColor(KEY_BG_COLOR,LIGHTGREEN);
  }
  else
  {
    SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
  }
  
	FillRectangle(KEY_15_X,KEY_15_Y,KEY_15_W,KEY_15_H);
	DrawStringInCenter(KEY_15_X,KEY_15_Y,KEY_15_W,KEY_ENTER_TXT_H,"E");
	DrawStringInCenter(KEY_15_X,KEY_15_Y + (KEY_ENTER_TXT_H),KEY_15_W,KEY_ENTER_TXT_H,"N");
	DrawStringInCenter(KEY_15_X,KEY_15_Y + (2*KEY_ENTER_TXT_H),KEY_15_W,KEY_ENTER_TXT_H,"T");
	DrawStringInCenter(KEY_15_X,KEY_15_Y + (3*KEY_ENTER_TXT_H),KEY_15_W,KEY_ENTER_TXT_H,"E");
	DrawStringInCenter(KEY_15_X,KEY_15_Y + (4*KEY_ENTER_TXT_H),KEY_15_W,KEY_ENTER_TXT_H,"R");
  SetColor(KEY_BG_COLOR,KEY_FG_COLOR);
	SetFont(&arial_24ptFontInfo);
}

void keyEnterPressCb(void)
{
	SetColor(KEY_PRESSED_BG_COLOR,KEY_PRESSED_FG_COLOR); 
	FillRectangle(KEY_15_X,KEY_15_Y,KEY_15_W,KEY_15_H);
	DrawEnterKey(TRUE);
	//DrawStringInCenter(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_13_H,"X");
  
}

void keyEnterReleaseCb(void)
{
//	SetColor(KEY_BG_COLOR,KEY_FG_COLOR); 
//	FillRectangle(KEY_15_X,KEY_15_Y,KEY_15_W,KEY_15_H);
//	DrawEnterKey(FALSE);

  SetColor(0xFFFF,0xFFFF);
  FillRectangle(KEYBOARD_RECT_X,KEYBOARD_RECT_Y,KEYBOARD_RECT_W,KEYBOARD_RECT_H);
  if(enablePassword == 0)
  {
    keyboardRetCb(enteredKey);
  }
  ShowWindow(keyboardWindow.parent);
}


void ShowKeyboard(void)
{
	// draw the background rectangle
	SetColor(KEYBOARD_RECT_BG_COL,KEYBOARD_RECT_BG_COL);
	FillRectangle(KEYBOARD_RECT_X,KEYBOARD_RECT_Y,KEYBOARD_RECT_W,KEYBOARD_RECT_H);
	
	// draw textbox
	SetColor(KEYBOARD_TEXTBOX_BG_COLOR,KEYBOARD_TEXTBOX_OUTLINE_COLOR);
	DrawRectangle(KEYBOARD_TEXTBOX_X,KEYBOARD_TEXTBOX_Y,KEYBOARD_TEXTBOX_W,KEYBOARD_TEXTBOX_H,KEYBOARD_TEXTBOX_OUTLINE_W);
	SetColor(KEYBOARD_TEXTBOX_BG_COLOR,KEYBOARD_TEXTBOX_FG_COLOR);
	FillRectangle(KEYBOARD_TEXTBOX_X + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_Y + KEYBOARD_TEXTBOX_OUTLINE_W,KEYBOARD_TEXTBOX_W - (2*KEYBOARD_TEXTBOX_OUTLINE_W),KEYBOARD_TEXTBOX_H - (2*KEYBOARD_TEXTBOX_OUTLINE_W));

    if(enablePassword == 0)
    {
        // draw set label
        SetColor(KEYBOARD_LABEL_BG_COLOR,KEYBOARD_LABEL_FG_COLOR);
        SetFont(&arial_16ptFontInfo);
        DrawStringInCenter(KEYBOARD_LABEL_X,KEYBOARD_LABEL_Y,KEYBOARD_LABEL_W,KEYBOARD_LABEL_H,(uint8_t *)labelBuff);
        
        // draw range label
        SetColor(KEYBOARD_VAL_RANGE_BG_COLOR,KEYBOARD_VAL_RANGE_FG_COLOR);
        DrawStringInCenter(KEYBOARD_VAL_RANGE_X,KEYBOARD_VAL_RANGE_Y,KEYBOARD_LABEL_W,KEYBOARD_LABEL_H,(uint8_t *)rangeBuff);
    }
    else
    {
        // draw set label
        SetColor(KEYBOARD_LABEL_BG_COLOR,KEYBOARD_LABEL_FG_COLOR);
        SetFont(&arial_16ptFontInfo);
        DrawStringInCenter(KEYBOARD_LABEL_X,KEYBOARD_LABEL_Y,KEYBOARD_LABEL_W,KEYBOARD_LABEL_H,"Enter Password");
    }
	
	
	// draw all keys
	SetColor(KEY_BG_COLOR,KEY_FG_COLOR);
	SetFont(&arial_24ptFontInfo);
	FillRectangle(KEY_1_X,KEY_1_Y,KEY_1_W,KEY_1_H);
	DrawStringInCenter(KEY_1_X,KEY_1_Y,KEY_1_W,KEY_1_H,"1");
	FillRectangle(KEY_2_X,KEY_2_Y,KEY_2_W,KEY_2_H);
	DrawStringInCenter(KEY_2_X,KEY_2_Y,KEY_2_W,KEY_2_H,"2");
	FillRectangle(KEY_3_X,KEY_3_Y,KEY_3_W,KEY_3_H);
	DrawStringInCenter(KEY_3_X,KEY_3_Y,KEY_3_W,KEY_3_H,"3");
	FillRectangle(KEY_4_X,KEY_4_Y,KEY_4_W,KEY_4_H);
	DrawStringInCenter(KEY_4_X,KEY_4_Y,KEY_4_W,KEY_4_H,"4");
	FillRectangle(KEY_5_X,KEY_5_Y,KEY_5_W,KEY_5_H);
	DrawStringInCenter(KEY_5_X,KEY_5_Y,KEY_5_W,KEY_5_H,"5");
	FillRectangle(KEY_6_X,KEY_6_Y,KEY_6_W,KEY_6_H);
	DrawStringInCenter(KEY_6_X,KEY_6_Y,KEY_6_W,KEY_6_H,"6");
	FillRectangle(KEY_7_X,KEY_7_Y,KEY_7_W,KEY_7_H);
	DrawStringInCenter(KEY_7_X,KEY_7_Y,KEY_7_W,KEY_7_H,"<");
	
	FillRectangle(KEY_8_X,KEY_8_Y,KEY_8_W,KEY_8_H);
	DrawStringInCenter(KEY_8_X,KEY_8_Y,KEY_8_W,KEY_8_H,"7");
	FillRectangle(KEY_9_X,KEY_9_Y,KEY_9_W,KEY_9_H);
	DrawStringInCenter(KEY_9_X,KEY_9_Y,KEY_9_W,KEY_9_H,"8");
	FillRectangle(KEY_10_X,KEY_10_Y,KEY_10_W,KEY_10_H);
	DrawStringInCenter(KEY_10_X,KEY_10_Y,KEY_10_W,KEY_10_H,"9");
	FillRectangle(KEY_11_X,KEY_11_Y,KEY_11_W,KEY_11_H);
	DrawStringInCenter(KEY_11_X,KEY_11_Y,KEY_11_W,KEY_11_H,"0");
	
  FillRectangle(KEY_12_X,KEY_12_Y,KEY_12_W,KEY_12_H);
	if(currentKeyValue == KEY_FLOAT)
	{
    DrawStringInCenter(KEY_12_X,KEY_12_Y,KEY_12_W,KEY_12_H,".");
	}
	
	switch(currentKeySymbol)
	{
		case KEY_COLON:
			currentSymbol[0] = ':';currentSymbol[1] = '\0';
		break;
		
		case KEY_FORWARD_SLASH:
			currentSymbol[0] = '/';currentSymbol[1] = '\0';
		break;
	}
	FillRectangle(KEY_13_X,KEY_13_Y,KEY_13_W,KEY_13_H);
	if(currentKeySymbol != KEY_NO_SYMBOL)
	{
    DrawStringInCenter(KEY_13_X,KEY_13_Y,KEY_13_W,KEY_13_H,currentSymbol);
	}
	SetColor(KEY_BG_COLOR,BRIGHTRED);
  FillRectangle(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_14_H);
	DrawStringInCenter(KEY_14_X,KEY_14_Y,KEY_14_W,KEY_14_H,"X");
  
	FillRectangle(KEY_15_X,KEY_15_Y,KEY_15_W,KEY_15_H);
	DrawEnterKey(FALSE);
	enteredKeyCount = 0;
    passKeyCount = 0;
	//dotCount = 0;
}

void SetKeyboard(void)
{
	AddButton(KEY_1_X, KEY_1_Y,KEY_1_W,KEY_1_H,&key1PressCb,&key1ReleaseCb,'\0');
	AddButton(KEY_2_X, KEY_2_Y,KEY_2_W,KEY_2_H,&key2PressCb,&key2ReleaseCb,'\0');
	AddButton(KEY_3_X, KEY_3_Y,KEY_3_W,KEY_3_H,&key3PressCb,&key3ReleaseCb,'\0');
	AddButton(KEY_4_X, KEY_4_Y,KEY_4_W,KEY_4_H,&key4PressCb,&key4ReleaseCb,'\0');
	AddButton(KEY_5_X, KEY_5_Y,KEY_5_W,KEY_5_H,&key5PressCb,&key5ReleaseCb,'\0');
	AddButton(KEY_6_X, KEY_6_Y,KEY_6_W,KEY_6_H,&key6PressCb,&key6ReleaseCb,'\0');
	AddButton(KEY_7_X, KEY_7_Y,KEY_7_W,KEY_7_H,&keyClearPressCb,&keyClearReleaseCb,'\0');
	AddButton(KEY_8_X, KEY_8_Y,KEY_8_W,KEY_8_H,&key7PressCb,&key7ReleaseCb,'\0');
	AddButton(KEY_9_X, KEY_9_Y,KEY_9_W,KEY_9_H,&key8PressCb,&key8ReleaseCb,'\0');
	AddButton(KEY_10_X, KEY_10_Y,KEY_10_W,KEY_10_H,&key9PressCb,&key9ReleaseCb,'\0');
	AddButton(KEY_11_X, KEY_11_Y,KEY_11_W,KEY_11_H,&key0PressCb,&key0ReleaseCb,'\0');
	if(KEY_FLOAT == currentKeyValue)
	{
		AddButton(KEY_12_X, KEY_12_Y,KEY_12_W,KEY_12_H,&keyDotPressCb,&keyDotReleaseCb,'\0');
	}
	
	if( KEY_NO_SYMBOL != currentKeySymbol)
	{
		AddButton(KEY_13_X, KEY_13_Y,KEY_13_W,KEY_13_H,&keySymbolPressCb,&keySymbolReleaseCb,'\0');
	}
	
	AddButton(KEY_14_X, KEY_14_Y,KEY_14_W,KEY_14_H,&keyboardClosePressCb,&keyboardCloseReleaseCb,'\0');
	AddButton(KEY_15_X, KEY_15_Y,KEY_15_W,KEY_15_H,&keyEnterPressCb,&keyEnterReleaseCb,'\0');
}

void TaskKeyboard(void)
{
	if(keyboardWindow.parent == &hypoxicCycleWindow)
  {
    keyboardWindow.parent->task();
  }
}

void HideKeyboard(void)
{
	
}

window_t keyboardWindow = 
{
	'\0',
	ShowKeyboard,
	SetKeyboard,
	TaskKeyboard,
	HideKeyboard
};
