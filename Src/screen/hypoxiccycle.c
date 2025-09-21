#include "datetimesettings.h"
#include "datetimesettingsgui.h"
#include "setcalibrationscreen.h"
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
#include "calibrationval.h"
#include "settingsscreen.h"
#include "datetimesettings.h"
#include "datetimesettingsgui.h"
#include "hypoxiccycle.h"
#include "hypoxiccyclegui.h"
#include "hypoxiccyclescreen.h"
#include "displayformat.h"
#include "memoryapi.h"
#include "system_default_params.h"

uint8_t tempDisplayBuff1[10];

hypoxicCycleMemory_t* hcMem;
hypoxicCycleMemory_t hcMemSetVal;

typedef enum
{
	HCSV_KEYBOARD_NOT_SHOWN,
	KEY_SP_O2,
	KEY_SP_PR,
	KEY_SP_HR,
	KEY_SP_MIN
}hypoxicCycleSetValKeyState_t;


typedef enum
{
	SETPOINT_1,
	SETPOINT_2,
	SETPOINT_3,
	SETPOINT_4,
	SETPOINT_5
}setPointNum_t;

hypoxicCycleSetValKeyState_t setValKeyState = HCSV_KEYBOARD_NOT_SHOWN;
setPointNum_t keyboardSetpoint = SETPOINT_1;

void DrawSpO2(float val,uint8_t highlightFlag,setPointNum_t setPointNum)
{
	snprintf((char *)tempDisplayBuff1,sizeof(tempDisplayBuff1),OXYGEN_STRING_FORMAT,val);
	SetFont(&arial_24ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(HC_HIGHLIGHT_VAL_BG_COLOR,HC_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(HC_SET_VAL_BG_COLOR,HC_SET_VAL_FG_COLOR);
	}
	switch(setPointNum)
	{
		case SETPOINT_1:
			FillRectangle(HYPOXIC_CYCLE_SETPT1_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT1_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
		
		case SETPOINT_2:
			FillRectangle(HYPOXIC_CYCLE_SETPT2_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT2_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	
		case SETPOINT_3:
			FillRectangle(HYPOXIC_CYCLE_SETPT3_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT3_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	
		case SETPOINT_4:
			FillRectangle(HYPOXIC_CYCLE_SETPT4_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT4_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
		
		case SETPOINT_5:
			FillRectangle(HYPOXIC_CYCLE_SETPT5_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT5_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT5_O2_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT5_O2_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
		
	}
	
}

void DrawSpPSI(float val,uint8_t highlightFlag,setPointNum_t setPointNum)
{
	snprintf((char *)tempDisplayBuff1,sizeof(tempDisplayBuff1),CO2_STRING_FORMAT,val);
	SetFont(&arial_24ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(HC_HIGHLIGHT_VAL_BG_COLOR,HC_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(HC_SET_VAL_BG_COLOR,HC_SET_VAL_FG_COLOR);
	}
	switch(setPointNum)
	{
		case SETPOINT_1:
			FillRectangle(HYPOXIC_CYCLE_SETPT1_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT1_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
		
		case SETPOINT_2:
			FillRectangle(HYPOXIC_CYCLE_SETPT2_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT2_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	
		case SETPOINT_3:
			FillRectangle(HYPOXIC_CYCLE_SETPT3_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT3_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);

		break;
	
		case SETPOINT_4:
			FillRectangle(HYPOXIC_CYCLE_SETPT4_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT4_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
			
		case SETPOINT_5:
			FillRectangle(HYPOXIC_CYCLE_SETPT5_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT5_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT5_PSI_BOX_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT5_PSI_BOX_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
    
	}
	
}

void DrawSpHour(uint8_t val,uint8_t highlightFlag,setPointNum_t setPointNum)
{
	snprintf((char *)tempDisplayBuff1,sizeof(tempDisplayBuff1),"%02d",val);
	SetFont(&arial_24ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(HC_HIGHLIGHT_VAL_BG_COLOR,HC_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(HC_SET_VAL_BG_COLOR,HC_SET_VAL_FG_COLOR);
	}
	switch(setPointNum)
	{
		case SETPOINT_1:
			FillRectangle(HYPOXIC_CYCLE_SETPT1_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT1_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
		
		case SETPOINT_2:
		FillRectangle(HYPOXIC_CYCLE_SETPT2_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT2_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	
		case SETPOINT_3:
			FillRectangle(HYPOXIC_CYCLE_SETPT3_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT3_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);

		break;
	
		case SETPOINT_4:
			FillRectangle(HYPOXIC_CYCLE_SETPT4_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT4_HR_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_HR_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	}
	
}

void DrawSpMin(uint8_t val,uint8_t highlightFlag,setPointNum_t setPointNum)
{
	snprintf((char *)tempDisplayBuff1,sizeof(tempDisplayBuff1),"%02d",val);
	SetFont(&arial_24ptFontInfo);
	if(highlightFlag ==1)
	{
		SetColor(HC_HIGHLIGHT_VAL_BG_COLOR,HC_HIGHLIGHT_VAL_FG_COLOR);
	}
	else
	{
		SetColor(HC_SET_VAL_BG_COLOR,HC_SET_VAL_FG_COLOR);
	}
	switch(setPointNum)
	{
		case SETPOINT_1:
			FillRectangle(HYPOXIC_CYCLE_SETPT1_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT1_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT1_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
		
		case SETPOINT_2:
			FillRectangle(HYPOXIC_CYCLE_SETPT2_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT2_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT2_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	
		case SETPOINT_3:
			FillRectangle(HYPOXIC_CYCLE_SETPT3_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT3_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT3_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	
		case SETPOINT_4:
			FillRectangle(HYPOXIC_CYCLE_SETPT4_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W));
			DrawStringInCenter(HYPOXIC_CYCLE_SETPT4_MIN_X+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_SETPT4_MIN_Y+HYPOXIC_CYCLE_OUTLINE_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W-(2*HYPOXIC_CYCLE_OUTLINE_W),HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H-(2*HYPOXIC_CYCLE_OUTLINE_W),tempDisplayBuff1);
		break;
	}
}

void keyboardReturnHCSVCb(uint8_t *result)
{
	float setVal;
	uint8_t setHrMin;
	switch(setValKeyState)
	{
		case KEY_SP_O2:
			setVal = atof((char *)result);
			if(setVal != 0)
			{
				if(O2_SET_MIN <= setVal  && O2_SET_MAX >= setVal)
				{
					//DrawSpO2(setVal,0,keyboardSetpoint);
					switch(keyboardSetpoint)
					{
						case SETPOINT_1:
							hcMemSetVal.oxygenSetPoint1 = setVal;
						break;
						
						case SETPOINT_2:
							hcMemSetVal.oxygenSetPoint2 = setVal;
						break;
						
						case SETPOINT_3:
							hcMemSetVal.oxygenSetPoint3 = setVal;
						break;
						
						case SETPOINT_4:
							hcMemSetVal.oxygenSetPoint4 = setVal;
						break;
						
						case SETPOINT_5:
							hcMemSetVal.oxygenSetPoint5 = setVal;
						break;
					}
				}
			}
		break;
		
		case KEY_SP_PR:
			setVal = atof((char *)result);
			if(setVal != 0)
			{
				if(CO2_SET_MIN <= setVal  && CO2_SET_MAX >= setVal)
				{
					//DrawSpPSI(setVal,0,keyboardSetpoint);
					switch(keyboardSetpoint)
					{
						case SETPOINT_1:
							hcMemSetVal.co2SetPoint1 = setVal;
						break;
						
						case SETPOINT_2:
							hcMemSetVal.co2SetPoint2 = setVal;
						break;
						
						case SETPOINT_3:
							hcMemSetVal.co2SetPoint3 = setVal;
						break;
						
						case SETPOINT_4:
							hcMemSetVal.co2SetPoint4 = setVal;
						break;
						
						case SETPOINT_5:
							hcMemSetVal.co2SetPoint5 = setVal;
						break;
					}
				}
			}
		break;
		
		case KEY_SP_HR:
			setHrMin = atoi((char *)result);
			if(setHrMin <= HCSV_MAX_HOUR)
			{
				//DrawSpHour(setHrMin,0,keyboardSetpoint);
				switch(keyboardSetpoint)
				{
					case SETPOINT_1:
						hcMemSetVal.hourSetPoint1 = setHrMin;
					break;
					
					case SETPOINT_2:
						hcMemSetVal.hourSetPoint2 = setHrMin;
					break;
					
					case SETPOINT_3:
						hcMemSetVal.hourSetPoint3 = setHrMin;
					break;
					
					case SETPOINT_4:
						hcMemSetVal.hourSetPoint4 = setHrMin;
					break;
					
					case SETPOINT_5:
						hcMemSetVal.hourSetPoint5 = setHrMin;
					break;
				}
			}
		break;
		
		case KEY_SP_MIN:
			setHrMin = atoi((char *)result);
			if(setHrMin <= HCSV_MAX_MIN)
			{
				//DrawSpMin(setHrMin,0,keyboardSetpoint);
				switch(keyboardSetpoint)
				{
					case SETPOINT_1:
						hcMemSetVal.minSetPoint1 = setHrMin;
					break;
					
					case SETPOINT_2:
						hcMemSetVal.minSetPoint2 = setHrMin;
					break;
					
					case SETPOINT_3:
						hcMemSetVal.minSetPoint3 = setHrMin;
					break;
					
					case SETPOINT_4:
						hcMemSetVal.minSetPoint4 = setHrMin;
					break;
					
					case SETPOINT_5:
						hcMemSetVal.minSetPoint5 = setHrMin;
					break;
				}
			}
		break;
	}
	
}
void setSetPt1O2PressCb(void)
{
	DrawSpO2(hcMemSetVal.oxygenSetPoint1,1,SETPOINT_1);
}
void setSetPt1O2ReleaseCb(void)
{
	setValKeyState = KEY_SP_O2;
	keyboardSetpoint = SETPOINT_1;
	SetKeyboardDetails("Setpoint1 O2",(unsigned char *)o2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt2O2PressCb(void)
{
	DrawSpO2(hcMemSetVal.oxygenSetPoint2,1,SETPOINT_2);
}
void setSetPt2O2ReleaseCb(void)
{
	setValKeyState = KEY_SP_O2;
	keyboardSetpoint = SETPOINT_2;
	SetKeyboardDetails("Setpoint2 O2",(unsigned char *)o2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt3O2PressCb(void)
{
	DrawSpO2(hcMemSetVal.oxygenSetPoint3,1,SETPOINT_3);
}
void setSetPt3O2ReleaseCb(void)
{
	setValKeyState = KEY_SP_O2;
	keyboardSetpoint = SETPOINT_3;
	SetKeyboardDetails("Setpoint3 O2",(unsigned char *)o2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt4O2PressCb(void)
{
	DrawSpO2(hcMemSetVal.oxygenSetPoint4,1,SETPOINT_4);
}
void setSetPt4O2ReleaseCb(void)
{
	setValKeyState = KEY_SP_O2;
	keyboardSetpoint = SETPOINT_4;
	SetKeyboardDetails("Setpoint4 O2",(unsigned char *)o2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt5O2PressCb(void)
{
	DrawSpO2(hcMemSetVal.oxygenSetPoint5,1,SETPOINT_5);
}
void setSetPt5O2ReleaseCb(void)
{
	setValKeyState = KEY_SP_O2;
	keyboardSetpoint = SETPOINT_5;
	SetKeyboardDetails("Setpoint5 O2",(unsigned char *)o2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt1PSIPressCb(void)
{
	DrawSpPSI(hcMemSetVal.co2SetPoint1,1,SETPOINT_1);
}
void setSetPt1PSIReleaseCb(void)
{
	setValKeyState = KEY_SP_PR;
	keyboardSetpoint = SETPOINT_1;
	SetKeyboardDetails("Setpoint1 CO2",(unsigned char *)co2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt2PSIPressCb(void)
{
	DrawSpPSI(hcMemSetVal.co2SetPoint2,1,SETPOINT_2);
}

void setSetPt2PSIReleaseCb(void)
{
	setValKeyState = KEY_SP_PR;
	keyboardSetpoint = SETPOINT_2;
	SetKeyboardDetails("Setpoint2 CO2",(unsigned char *)co2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt3PSIPressCb(void)
{
	DrawSpPSI(hcMemSetVal.co2SetPoint3,1,SETPOINT_3);
}
void setSetPt3PSIReleaseCb(void)
{
	setValKeyState = KEY_SP_PR;
	keyboardSetpoint = SETPOINT_3;
	SetKeyboardDetails("Setpoint3 CO2",(unsigned char *)co2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}
void setSetPt4PSIPressCb(void)
{
	DrawSpPSI(hcMemSetVal.co2SetPoint4,1,SETPOINT_4);
}

void setSetPt4PSIReleaseCb(void)
{
	setValKeyState = KEY_SP_PR;
	keyboardSetpoint = SETPOINT_4;
	SetKeyboardDetails("Setpoint4 CO2",(unsigned char *)co2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt5PSIPressCb(void)
{
	DrawSpPSI(hcMemSetVal.co2SetPoint5,1,SETPOINT_5);
}

void setSetPt5PSIReleaseCb(void)
{
	setValKeyState = KEY_SP_PR;
	keyboardSetpoint = SETPOINT_5;
	SetKeyboardDetails("Setpoint5 CO2",(unsigned char *)co2SetLimitStr,KEY_NO_SYMBOL,KEY_FLOAT,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt1HRPressCb(void)
{
	DrawSpHour(hcMemSetVal.hourSetPoint1,1,SETPOINT_1);
}
void setSetPt1HRReleaseCb(void)
{
	setValKeyState = KEY_SP_HR;
	keyboardSetpoint = SETPOINT_1;
	SetKeyboardDetails("Setpoint1 HR",(unsigned char *)"0 to 24",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt2HRPressCb(void)
{
	DrawSpHour(hcMemSetVal.hourSetPoint2,1,SETPOINT_2);
}
void setSetPt2HRReleaseCb(void)
{
	setValKeyState = KEY_SP_HR;
	keyboardSetpoint = SETPOINT_2;
	SetKeyboardDetails("Setpoint2 HR",(unsigned char *)"0 to 24",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}
void setSetPt3HRPressCb(void)
{
	DrawSpHour(hcMemSetVal.hourSetPoint3,1,SETPOINT_3);
}
void setSetPt3HRReleaseCb(void)
{
	setValKeyState = KEY_SP_HR;
	keyboardSetpoint = SETPOINT_3;
	SetKeyboardDetails("Setpoint3 HR",(unsigned char *)"0 to 24",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}
void setSetPt4HRPressCb(void)
{
	DrawSpHour(hcMemSetVal.hourSetPoint4,1,SETPOINT_4);
}
void setSetPt4HRReleaseCb(void)
{
	setValKeyState = KEY_SP_HR;
	keyboardSetpoint = SETPOINT_4;
	SetKeyboardDetails("Setpoint4 HR",(unsigned char *)"0 to 24",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt1MINPressCb(void)
{
	DrawSpMin(hcMemSetVal.minSetPoint1,1,SETPOINT_1);
}
void setSetPt1MINReleaseCb(void)
{
	setValKeyState = KEY_SP_MIN;
	keyboardSetpoint = SETPOINT_1;
	SetKeyboardDetails("Setpoint1 MIN",(unsigned char *)"0 to 59",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt2MINPressCb(void)
{
	DrawSpMin(hcMemSetVal.minSetPoint2,1,SETPOINT_2);
}
void setSetPt2MINReleaseCb(void)
{
	setValKeyState = KEY_SP_MIN;
	keyboardSetpoint = SETPOINT_2;
	SetKeyboardDetails("Setpoint2 MIN",(unsigned char *)"0 to 59",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void setSetPt3MINPressCb(void)
{
	DrawSpMin(hcMemSetVal.minSetPoint3,1,SETPOINT_3);
}
void setSetPt3MINReleaseCb(void)
{
	setValKeyState = KEY_SP_MIN;
	keyboardSetpoint = SETPOINT_3;
	SetKeyboardDetails("Setpoint3 MIN",(unsigned char *)"0 to 59",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}
void setSetPt4MINPressCb(void)
{
	DrawSpMin(hcMemSetVal.minSetPoint4,1,SETPOINT_4);
}
void setSetPt4MINReleaseCb(void)
{
	setValKeyState = KEY_SP_MIN;
	keyboardSetpoint = SETPOINT_4;
	SetKeyboardDetails("Setpoint4 MIN",(unsigned char *)"0 to 59",KEY_NO_SYMBOL,KEY_INTEGER,keyboardReturnHCSVCb);
	keyboardWindow.parent = &hypoxicCycleSetValueWindow;
	ShowWindow(&keyboardWindow);
}

void saveHypoxicCyclePressCb(void)
{
	
}
void saveHypoxicCycleReleaseCb(void)
{
	// copy the hcMemSetVal to the struct pointer
	memcpy(hcMem,&hcMemSetVal,sizeof(hypoxicCycleMemory_t));
	// save the struct to memory
	SaveHypoxicCycleInMemory(hcMem);
	ShowWindow(&hypoxicCycleWindow);
	
}
void cancelHypoxicCyclePressCb(void)
{
  DrawImage(HYPOXIC_CYCLE_CANCEL_IMG_X,HYPOXIC_CYCLE_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_pressed_calib_set);
}
void cancelHypoxicCycleReleaseCb(void)
{
 ShowWindow(&hypoxicCycleWindow);
}

void UpdateSetVals(void)
{
	DrawSpO2(hcMemSetVal.oxygenSetPoint1,0,SETPOINT_1);
	DrawSpO2(hcMemSetVal.oxygenSetPoint2,0,SETPOINT_2);
	DrawSpO2(hcMemSetVal.oxygenSetPoint3,0,SETPOINT_3);
	DrawSpO2(hcMemSetVal.oxygenSetPoint4,0,SETPOINT_4);
	DrawSpO2(hcMemSetVal.oxygenSetPoint5,0,SETPOINT_5);

	DrawSpPSI(hcMemSetVal.co2SetPoint1,0,SETPOINT_1);
	DrawSpPSI(hcMemSetVal.co2SetPoint2,0,SETPOINT_2);
	DrawSpPSI(hcMemSetVal.co2SetPoint3,0,SETPOINT_3);
	DrawSpPSI(hcMemSetVal.co2SetPoint4,0,SETPOINT_4);
	DrawSpPSI(hcMemSetVal.co2SetPoint5,0,SETPOINT_5);

	DrawSpHour(hcMemSetVal.hourSetPoint1,0,SETPOINT_1);
	DrawSpHour(hcMemSetVal.hourSetPoint2,0,SETPOINT_2);
	DrawSpHour(hcMemSetVal.hourSetPoint3,0,SETPOINT_3);
	DrawSpHour(hcMemSetVal.hourSetPoint4,0,SETPOINT_4);

	DrawSpMin(hcMemSetVal.minSetPoint1,0,SETPOINT_1);
	DrawSpMin(hcMemSetVal.minSetPoint2,0,SETPOINT_2);
	DrawSpMin(hcMemSetVal.minSetPoint3,0,SETPOINT_3);
	DrawSpMin(hcMemSetVal.minSetPoint4,0,SETPOINT_4);
}

void DrawHypoxicCycleSetValScreen(void)
{
	LCD_Clear(HYPOXIC_CYCLE_SCREEN_BG_COLOR);
	SetFont(&arial_34ptFontInfo);
	SetColor(HYPOXIC_CYCLE_SCREEN_BG_COLOR,HYPOXIC_CYCLE_LBL_FG_COLOR);
	DrawStringInCenter(HYPOXIC_CYCLE_TEXT_X,HYPOXIC_CYCLE_TEXT_Y,HYPOXIC_CYCLE_TEXT_W,HYPOXIC_CYCLE_TEXT_H,"HYPOXIC    CYCLE    SET    VALUES");

	SetFont(&arial_24ptFontInfo);
	SetColor(HYPOXIC_CYCLE_SCREEN_BG_COLOR,BLACK);
	DrawString(HYPOXIC_CYCLE_O2_LBL_X,HYPOXIC_CYCLE_O2_LBL_Y,"O2(%)");
	DrawString(HYPOXIC_CYCLE_PRESSURE_LBL_X,HYPOXIC_CYCLE_PRESSURE_LBL_Y,"CO2(%)");
	DrawString(HYPOXIC_CYCLE_SETPT2_HR_X,HYPOXIC_CYCLE_TIME_LBL_Y,"HH");
	DrawString(HYPOXIC_CYCLE_SETPT2_MIN_X,HYPOXIC_CYCLE_TIME_LBL_Y,"MM");

	DrawString(HYPOXIC_CYCLE_CONTINIOUS_LBL_X,HYPOXIC_CYCLE_CONTINIOUS_LBL_Y,"Cont..");
	//DrawString(HYPOXIC_CYCLE_SETPT2_SEC_X,HYPOXIC_CYCLE_TIME_LBL_Y,"SS");


	DrawString(HYPOXIC_CYCLE_SETPOINT1_LBL_X,HYPOXIC_CYCLE_SETPOINT1_LBL_Y,"SetPoint1");
	DrawString(HYPOXIC_CYCLE_SETPOINT2_LBL_X,HYPOXIC_CYCLE_SETPOINT2_LBL_Y,"SetPoint2");
	DrawString(HYPOXIC_CYCLE_SETPOINT3_LBL_X,HYPOXIC_CYCLE_SETPOINT3_LBL_Y,"SetPoint3");
	DrawString(HYPOXIC_CYCLE_SETPOINT4_LBL_X,HYPOXIC_CYCLE_SETPOINT4_LBL_Y,"SetPoint4");
	DrawString(HYPOXIC_CYCLE_SETPOINT5_LBL_X,HYPOXIC_CYCLE_SETPOINT5_LBL_Y,"SetPoint5");

	SetColor(HYPOXIC_CYCLE_SCREEN_BG_COLOR,HYPOXIC_CYCLE_LBL_FG_COLOR);
	DrawRectangle(HYPOXIC_CYCLE_SETPT1_O2_BOX_X, HYPOXIC_CYCLE_SETPT1_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT2_O2_BOX_X, HYPOXIC_CYCLE_SETPT2_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT3_O2_BOX_X, HYPOXIC_CYCLE_SETPT3_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT4_O2_BOX_X, HYPOXIC_CYCLE_SETPT4_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT5_O2_BOX_X, HYPOXIC_CYCLE_SETPT5_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);

	DrawRectangle(HYPOXIC_CYCLE_SETPT1_PSI_BOX_X, HYPOXIC_CYCLE_SETPT1_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT2_PSI_BOX_X, HYPOXIC_CYCLE_SETPT2_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT3_PSI_BOX_X, HYPOXIC_CYCLE_SETPT3_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT4_PSI_BOX_X, HYPOXIC_CYCLE_SETPT4_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT5_PSI_BOX_X, HYPOXIC_CYCLE_SETPT5_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,3);
  
	DrawRectangle(HYPOXIC_CYCLE_SETPT1_HR_X, HYPOXIC_CYCLE_SETPT1_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT1_MIN_X, HYPOXIC_CYCLE_SETPT1_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,3);

	DrawRectangle(HYPOXIC_CYCLE_SETPT2_HR_X, HYPOXIC_CYCLE_SETPT2_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT2_MIN_X, HYPOXIC_CYCLE_SETPT2_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,3);

	DrawRectangle(HYPOXIC_CYCLE_SETPT3_HR_X, HYPOXIC_CYCLE_SETPT3_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT3_MIN_X, HYPOXIC_CYCLE_SETPT3_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,3);

	DrawRectangle(HYPOXIC_CYCLE_SETPT4_HR_X, HYPOXIC_CYCLE_SETPT4_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,3);
	DrawRectangle(HYPOXIC_CYCLE_SETPT4_MIN_X, HYPOXIC_CYCLE_SETPT4_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,3);

	DrawImage(HYPOXIC_CYCLE_SAVE_IMG_X,HYPOXIC_CYCLE_SAVE_IMG_Y,(uint8_t *)gImage_save_calib_set);
	DrawImage(HYPOXIC_CYCLE_CANCEL_IMG_X,HYPOXIC_CYCLE_CANCEL_IMG_Y,(uint8_t *)gImage_cancel_calib_set);
	
	UpdateSetVals();
}

void ShowHypoxicCycleSetValueScreen(void)
{
	
	if(setValKeyState == HCSV_KEYBOARD_NOT_SHOWN)
	{
		hcMem = GetHypoxicCycleMemory();
		// get the copy into memory
		memcpy(&hcMemSetVal,hcMem,sizeof(hypoxicCycleMemory_t));
		DrawHypoxicCycleSetValScreen();
	}
	else
	{
		DrawHypoxicCycleSetValScreen();
		setValKeyState = HCSV_KEYBOARD_NOT_SHOWN;
	}
}

void SetHypoxicCycleSetValueScreen(void)
{
	AddButton(HYPOXIC_CYCLE_SETPT1_O2_BOX_X, HYPOXIC_CYCLE_SETPT1_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt1O2PressCb,&setSetPt1O2ReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT2_O2_BOX_X, HYPOXIC_CYCLE_SETPT2_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt2O2PressCb,&setSetPt2O2ReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT3_O2_BOX_X, HYPOXIC_CYCLE_SETPT3_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt3O2PressCb,&setSetPt3O2ReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT4_O2_BOX_X, HYPOXIC_CYCLE_SETPT4_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt4O2PressCb,&setSetPt4O2ReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT5_O2_BOX_X, HYPOXIC_CYCLE_SETPT5_O2_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt5O2PressCb,&setSetPt5O2ReleaseCb,NULL);
	
	AddButton(HYPOXIC_CYCLE_SETPT1_PSI_BOX_X, HYPOXIC_CYCLE_SETPT1_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt1PSIPressCb,&setSetPt1PSIReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT2_PSI_BOX_X, HYPOXIC_CYCLE_SETPT2_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt2PSIPressCb,&setSetPt2PSIReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT3_PSI_BOX_X, HYPOXIC_CYCLE_SETPT3_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt3PSIPressCb,&setSetPt3PSIReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT4_PSI_BOX_X, HYPOXIC_CYCLE_SETPT4_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt4PSIPressCb,&setSetPt4PSIReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT5_PSI_BOX_X, HYPOXIC_CYCLE_SETPT5_PSI_BOX_Y,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_W,HYPOXIC_CYCLE_SETPOINT_O2_PSI_BOX_COMMON_H,&setSetPt5PSIPressCb,&setSetPt5PSIReleaseCb,NULL);
	
	AddButton(HYPOXIC_CYCLE_SETPT1_HR_X, HYPOXIC_CYCLE_SETPT1_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt1HRPressCb,&setSetPt1HRReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT2_HR_X, HYPOXIC_CYCLE_SETPT2_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt2HRPressCb,&setSetPt2HRReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT3_HR_X, HYPOXIC_CYCLE_SETPT3_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt3HRPressCb,&setSetPt3HRReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT4_HR_X, HYPOXIC_CYCLE_SETPT4_HR_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt4HRPressCb,&setSetPt4HRReleaseCb,NULL);
	
	AddButton(HYPOXIC_CYCLE_SETPT1_MIN_X, HYPOXIC_CYCLE_SETPT1_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt1MINPressCb,&setSetPt1MINReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT2_MIN_X, HYPOXIC_CYCLE_SETPT2_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt2MINPressCb,&setSetPt2MINReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT3_MIN_X, HYPOXIC_CYCLE_SETPT3_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt3MINPressCb,&setSetPt3MINReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_SETPT4_MIN_X, HYPOXIC_CYCLE_SETPT4_MIN_Y,HYPOXIC_CYCLE_TIME_BOX_COMMON_W,HYPOXIC_CYCLE_TIME_BOX_COMMON_H,&setSetPt4MINPressCb,&setSetPt4MINReleaseCb,NULL);
	
	AddButton(HYPOXIC_CYCLE_SAVE_IMG_X, HYPOXIC_CYCLE_SAVE_IMG_Y,HYPOXIC_CYCLE_SAVE_IMG_W,HYPOXIC_CYCLE_SAVE_IMG_H,&saveHypoxicCyclePressCb,&saveHypoxicCycleReleaseCb,NULL);
	AddButton(HYPOXIC_CYCLE_CANCEL_IMG_X, HYPOXIC_CYCLE_CANCEL_IMG_Y,HYPOXIC_CYCLE_CANCEL_IMG_W,HYPOXIC_CYCLE_CANCEL_IMG_H,&cancelHypoxicCyclePressCb,&cancelHypoxicCycleReleaseCb,NULL);
}

void TaskHypoxicCycleSetValueScreen(void)
{

}

void HideHypoxicCycleSetValueScreen(void)
{

}

window_t hypoxicCycleSetValueWindow = 
{
	'\0',
	ShowHypoxicCycleSetValueScreen,
	SetHypoxicCycleSetValueScreen,
	TaskHypoxicCycleSetValueScreen,
	HideHypoxicCycleSetValueScreen
};