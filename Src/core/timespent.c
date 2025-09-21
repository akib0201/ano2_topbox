#include "timespent.h"

#define FULL_SCALE_VALUE		0xffffffff


uint8_t TimeSpent(uint32_t startTick,uint32_t totalTimeInMs)
{
	uint32_t counterTick = HAL_GetTick();
	
	
	if(counterTick >= startTick)
	{
		if((counterTick - startTick) < totalTimeInMs)
		{
			return 0;
		}
		else
		{
			return 1;
		}
		//return ((counterTick - startTick) < totalTimeInMs)?0:1;
	}
	else
	{
		if(((FULL_SCALE_VALUE - (startTick - counterTick)) < totalTimeInMs))
		{
			return 0;
		}
		else
		{
			return 1;
		}
	}
}

uint32_t GetStartTime(void)
{
	return HAL_GetTick();
}