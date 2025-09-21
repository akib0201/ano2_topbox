#ifndef __FONTS_H
#define __FONTS_H

#include "stm32f4xx_hal.h"

typedef struct
{
	uint8_t width;
	uint16_t offset;
}fontCharInfo_t;

typedef struct
{
	uint8_t height;
	uint8_t startChar;
	uint8_t endChar;
	uint8_t spaceWidth;
	const fontCharInfo_t *descriptors;
	const uint8_t *bitmap;
}fontInfo_t;

#include "arial16PtsBold.h"
#include "arial24PtsBold.h"
#include "arial34PtsBold.h"


#endif