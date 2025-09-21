#ifndef __TOUCH_SCREEN_H
#define __TOUCH_SCREEN_H

#include "stm32f4xx_hal.h"

typedef	struct POINT 
{
   uint16_t x;
   uint16_t y;
}Coordinate;


typedef struct Matrix 
{						
long double An,  
            Bn,     
            Cn,   
            Dn,    
            En,    
            Fn,     
            Divider ;
} Matrix ;

void InitialiseTouchscreen(void);
Coordinate *Read_XPT2046(void);
FunctionalState getDisplayPoint(Coordinate * displayPtr,Coordinate * screenPtr);

void TouchPanel_Calibrate(void);

#endif