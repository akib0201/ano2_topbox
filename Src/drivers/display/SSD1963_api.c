#include "SSD1963.h"
#include "SSD1963_api.h"
#include "SSD1963_font.h"
#include "stdbool.h"
#include "fonts.h"

void LCD_Line(u16 x0, u16 y0, u16 x1, u16 y1,u16 color)
{
 	u16 x,y;
 	u16 dx;// = abs(x1 - x0);
 	u16 dy;// = abs(y1 - y0);

	if(y0==y1)
	{
		if(x0<=x1)
		{
			x=x0;
		}
		else
		{
			x=x1;
			x1=x0;
		}
  		while(x <= x1)
  		{
   			LCD_PutPixel(x,y0,color);
   			x++;
  		}
  		return;
	}
	else if(y0>y1)
	{
		dy=y0-y1;
	}
	else
	{
		dy=y1-y0;
	}
 
 	if(x0==x1)
	{
		if(y0<=y1)
		{
			y=y0;
		}
		else
		{
			y=y1;
			y1=y0;
		}
  		while(y <= y1)
  		{
   			LCD_PutPixel(x0,y,color);
   			y++;
  		}
  		return;
	}
	else if(x0 > x1)
 	{
		dx=x0-x1;
  		x = x1;
  		x1 = x0;
  		y = y1;
  		y1 = y0;
 	}
 	else
 	{
		dx=x1-x0;
  		x = x0;
  		y = y0;
 	}

 	if(dx == dy)
 	{
  		while(x <= x1)
  		{

   			x++;
			if(y>y1)
			{
				y--;
			}
			else
			{
   				y++;
			}
   			LCD_PutPixel(x,y,color);
  		}
 	}
 	else
 	{
 		LCD_PutPixel(x, y, color);
  		if(y < y1)
  		{
   			if(dx > dy)
   			{
    			s16 p = dy * 2 - dx;
    			s16 twoDy = 2 * dy;
    			s16 twoDyMinusDx = 2 * (dy - dx);
    			while(x < x1)
    			{
     				x++;
     				if(p < 0)
     				{
      					p += twoDy;
     				}
     				else
     				{
      					y++;
      					p += twoDyMinusDx;
     				}
     				LCD_PutPixel(x, y,color);
    			}
   			}
   			else
   			{
    			s16 p = dx * 2 - dy;
    			s16 twoDx = 2 * dx;
    			s16 twoDxMinusDy = 2 * (dx - dy);
    			while(y < y1)
    			{
     				y++;
     				if(p < 0)
     				{
      					p += twoDx;
     				}
     				else
     				{
      					x++;
      					p+= twoDxMinusDy;
     				}
     				LCD_PutPixel(x, y, color);
    			}
   			}
  		}
  		else
  		{
   			if(dx > dy)
   			{
    			s16 p = dy * 2 - dx;
    			s16 twoDy = 2 * dy;
	    		s16 twoDyMinusDx = 2 * (dy - dx);
    			while(x < x1)
    			{
     				x++;
     				if(p < 0)
	     			{
    	  				p += twoDy;
     				}
     				else
     				{
      					y--;
	      				p += twoDyMinusDx;
    	 			}
     				LCD_PutPixel(x, y,color);
    			}
   			}
	   		else
   			{
    			s16 p = dx * 2 - dy;
    			s16 twoDx = 2 * dx;
	    		s16 twoDxMinusDy = 2 * (dx - dy);
    			while(y1 < y)
    			{
     				y--;
     				if(p < 0)
	     			{
    	  				p += twoDx;
     				}
     				else
     				{
      					x++;
	      				p+= twoDxMinusDy;
    	 			}
     				LCD_PutPixel(x, y,color);
    			}
   			}
  		}
 	}
}


void LCD_Circle(u16 cx,u16 cy,u16 r,u16 color,u8 fill)
{
	u16 x,y;
	s16 delta,tmp;
	x=0;
	y=r;
	delta=3-(r<<1);

	while(y>x)
	{
		if(fill)
		{
			LCD_Line(cx+x,cy+y,cx-x,cy+y,color);
			LCD_Line(cx+x,cy-y,cx-x,cy-y,color);
			LCD_Line(cx+y,cy+x,cx-y,cy+x,color);
			LCD_Line(cx+y,cy-x,cx-y,cy-x,color);
		}
		else
		{
			LCD_PutPixel(cx+x,cy+y,color);
			LCD_PutPixel(cx-x,cy+y,color);
			LCD_PutPixel(cx+x,cy-y,color);
			LCD_PutPixel(cx-x,cy-y,color);
			LCD_PutPixel(cx+y,cy+x,color);
			LCD_PutPixel(cx-y,cy+x,color);
			LCD_PutPixel(cx+y,cy-x,color);
			LCD_PutPixel(cx-y,cy-x,color);
		}
		x++;
		if(delta>=0)
		{
			y--;
			tmp=(x<<2);
			tmp-=(y<<2);
			delta+=(tmp+10);
		}
		else
		{
			delta+=((x<<2)+6);
		}
	}
}

/*********************************************************************
* Function: WORD LCD_Rectangle(SHORT left, SHORT top, SHORT right, SHORT bottom)
*
* PreCondition: none
*
* Input: left,top - top left corner coordinates,
*        right,bottom - bottom right corner coordinates
*
* Output: For Blocking configuration:
*         - Always return 1.
*
* Side Effects: none
*
* Overview: draws rectangle filled with current color
*
* Note: none
*
********************************************************************/

void LCD_Rectangle(u16 left, u16 top, u16 right, u16 bottom, u16 color, u8 fill)
{
	register u16  x,y;


  if (!fill) {
    LCD_Line(left,top,left,bottom,color);
    LCD_Line(left,bottom,right,bottom,color);
    LCD_Line(right,bottom,right,top,color);
    LCD_Line(right,top,left,top,color);
  
  } else { // Filled Rectangle
	if(_clipRgn){
		if(left<_clipLeft)
			left = _clipLeft;
		if(right>_clipRight)
			right= _clipRight;
		if(top<_clipTop)
			top = _clipTop;
		if(bottom>_clipBottom)
			bottom = _clipBottom;
	}

	LCD_SetArea(left,top,right,bottom);
	LCD_WriteCommand(CMD_WR_MEMSTART);

	for(y=top; y<bottom+1; y++){
		for(x=left; x<right+1; x++){
			LCD_WriteData(color);
		}
	}
  }
}

void LCD_Square(u16 x0, u16 y0, u16 width, u16 color,u8 fill)
{
	LCD_Rectangle(x0, y0, x0+width, y0+width,color,fill);
}

void LCD_ClearCharBox(u16 x,u16 y,u16 color)
{
	LCD_Rectangle(x*8,y*16,x*8+8,y*16+16,color,TRUE); 
}

void LCD_DispPic_FullSize(const unsigned char *str)
{

	u32 temp;
	ColorTypeDef color;

	LCD_SetArea(0,0,GetMaxX(),GetMaxY());
	LCD_WriteCommand(CMD_WR_MEMSTART);
  
	for (temp = 2; temp < ((GetMaxX()+1)*(GetMaxY()+1))+2; temp++)
	{  
		color.U8[1] =*(unsigned short *)(&str[ 2 * temp]);
		color.U8[0]=*(unsigned short *)(&str[ 2 * temp+1]);
		//DataToWrite(i);
	
		LCD_WriteData(color.U16);
	}

//==============================  
}
extern const u16 linuxImg[];
void LCD_ShowImg(void)
{
    u32 temp;
    u32 total = 320*400;

	LCD_SetArea(0,0,320-1,400-1);
	LCD_WriteCommand(CMD_WR_MEMSTART);

    for(temp = 0; temp <(total); temp++)
    {
        LCD_WriteData(linuxImg[temp]);
    }
}

extern const u16 tiger[];
void LCD_ShowTiger(void)
{
    u32 temp;
    u32 total = 320*240;

	LCD_SetArea(400,50,720-1,290-1);
	LCD_WriteCommand(CMD_WR_MEMSTART);

    for(temp = 0; temp <(total); temp++)
    {
        LCD_WriteData(tiger[temp]);
    }
}
void LCD_DispPic(u16 x0, u16 y0, const unsigned char *str)
{

	u32 temp;
    //u32  i;
    //u32 difference;
    
    u16 x1;
    u16 y1;
    u16 imageWidth;
    u16 imageHeight;
    
    ColorTypeDef color;
    
    color.U8[1] =*(unsigned short *)(&str[ 0]);
	color.U8[0]=*(unsigned short *)(&str[ 1]);
    imageWidth = color.U16;
    x1 = imageWidth-1 + x0;

    color.U8[1] =*(unsigned short *)(&str[ 2]);
	color.U8[0]=*(unsigned short *)(&str[ 3]);
    imageHeight = color.U16;
    y1 = imageHeight-1 + y0;
    
	LCD_SetArea(x0,y0,x1,y1);
	LCD_WriteCommand(CMD_WR_MEMSTART);
  

	for (temp = 2; temp < (imageWidth*imageHeight)+2; temp++)
	{  
		color.U8[1] =*(unsigned short *)(&str[ 2 * temp]);
		color.U8[0]=*(unsigned short *)(&str[ 2 * temp+1]);
		//DataToWrite(i);
	
		LCD_WriteData(color.U16);
	}

//==============================  
}


int power (int base, int n) {
    int     i,
            p;
    p = 1;
    for (i = 1; i <= n; ++i)
	p *= base;
    return p;
}
/*
void LCD_PutChar(u16 x, u16 y, u8 Character, u16 ForeColor, u16 BackColor)
        {
        int row = 0;
        int column = 0;
        int offset = (Character - 32) * MyFont[0];
        
        LCD_SetArea(x, y, x+MyFont[1]-1, y+MyFont[2]-1);
        LCD_WriteCommand(CMD_WR_MEMSTART);
        Clr_Cs;        

            for (row = 0; row < MyFont[2]; row++)
            {
                for (column = 0; column < MyFont[1]; column++)
                {
                    if (row == 0)
                    {
                        if ((MyFont[2 * column + 1 +3+offset] & 1) > 0)
                        {
                            LCD_WriteData(ForeColor);
                        } else {
                            LCD_WriteData(BackColor);
                        }
                    }

                    if (row > 0 && row < 8)
                    {
                        if ((MyFont[2 * column + 1 + 3+offset] & (power(2, row))) > 0)  // Math.Pow = ^ (opløftet i)
                        {
                            LCD_WriteData(ForeColor);
                        } else {
                            LCD_WriteData(BackColor);
                        }
                    }

                    if (row == 8)
                    {
                        if ((MyFont[2 * column + 2 + 3+offset] & 1) > 0)
                        {
                            LCD_WriteData(ForeColor);
                        } else {
                            LCD_WriteData(BackColor);
                        }
                    }

                    if (row > 8 && row < 16)
                    {
                        if ((MyFont[2 * column + 2 + 3+offset] & (power(2, (row - 8)))) > 0)  // Math.Pow = ^ (opløftet i)
                        {
                            LCD_WriteData(ForeColor);
                        } else {
                            LCD_WriteData(BackColor);
                        }
                    }

                }
            }
        Set_Cs;
}    

void LCD_Text(u16 x, u16 y, u8 *str, u16 len, u16 ForeColor, u16 BackColor)
{
  u8 i;
  
  for (i=0;i<len;i++)
  {
    LCD_PutChar((x+MyFont[1]*i),y,*str++,ForeColor,BackColor);
  }
}
*/


u16 TextWidth(u8 *str, const unsigned char *Font)
{
    u32 CharacterOffset;
    u16 Width = 0;
    
    while (*str != 0)
    {
        CharacterOffset = ((*str - Font[4]) * (((uint16_t)Font[0] << 8) + Font[1])) + 5;
        Width += Font[CharacterOffset];
        str++;        
    }
    return Width;
}


u16 LCD_PutChar(u16 x, u16 y, u8 Character, const unsigned char *Font, u16 ForeColor, u16 BackColor)
{
    u8 row = 0;
    u8 column = 0;
    u32 offset = ((Character - Font[4]) * (((uint16_t)Font[0] << 8) + Font[1])) + 5;
    u8 RowOffset = 1;
       
    u8 CharacterWidth = Font[2];
    u8 CharacterHeight = Font[3];
    u8 ReturnWidth = Font[offset];
        
    u8 BytesPrColumn = CharacterHeight / 8;
    if ((CharacterWidth % 8) > 0)
        BytesPrColumn += 1;
             
    if (Character == ' ') // This is just a space - return the width of the selected character set
        return ReturnWidth;
    
    LCD_SetArea(x, y, x+CharacterWidth-1, y+CharacterHeight-1);
    LCD_WriteCommand(CMD_WR_MEMSTART);      
    for (row = 0; row < CharacterHeight; row++)
    {
        for (column = 0; column < CharacterWidth; column++)
        {
            if (row == 0)
            {
                if ((Font[BytesPrColumn * column + RowOffset + offset] & 1) > 0)
                {
                    LCD_WriteData(ForeColor);
                } else {
                    LCD_WriteData(BackColor);
                }
            }
            else if ((row % 8) == 0)
            {
                if (column == 0) RowOffset++;                 
                if ((Font[BytesPrColumn * column + RowOffset + offset] & 1) > 0)
                {
                    LCD_WriteData(ForeColor);
                } else {
                    LCD_WriteData(BackColor);
                }
            }
            else if ((row % 8) > 0)
            {
                if ((Font[BytesPrColumn * column + RowOffset + offset] & (power(2, (row % 8)))) > 0)  // Math.Pow = ^ (power)
                {
                    LCD_WriteData(ForeColor);
                } else {
                    LCD_WriteData(BackColor);
                }
            }                               
        }
    }
    return ReturnWidth;
}    


void LCD_Text(u16 x, u16 y, u8 *str, const unsigned char *Font, u16 ForeColor, u16 BackColor)
{
  while (*str != 0)
  {
    x += LCD_PutChar(x,y,*str,Font,ForeColor,BackColor);
    x += LCD_PutChar(x,y,*str,Font,ForeColor,BackColor);
    str++;
  }
}
void LCD_Text_Center(u16 x0, u16 y0, u16 x1, u16 y1, u8 *str, const unsigned char *Font, u16 ForeColor, u16 BackColor)
{
  u8 i = 0;
  u16 x, y;

  u8 CharacterCount = 0;
  u8 *tmpPtr = str;
  while (*tmpPtr != 0)
  {
    tmpPtr++;
    CharacterCount++;
  }
  
  if (x0 != x1)
    x = (((x1-x0) - TextWidth(str, Font)) / 2) + x0;
  else
    x = x0;
   
  if (y0 != y1)
    y = (((y1-y0) - Font[3]) / 2) + y0;
  else
    y = y0;


  for (i = 0; i < CharacterCount; i++)
  {
    x += LCD_PutChar(x,y,*str,Font,ForeColor,BackColor);
    str++;
  }
}

u16 LCD_PutTransparentChar(u16 x, u16 y, u8 Character, const unsigned char *Font, u16 ForeColor)
{
    u32 offset;
    u8 row = 0;
    u8 column = 0;
    offset = ((Character - Font[4]) * (((uint16_t)Font[0] << 8) + Font[1])) + 5;
    u8 RowOffset = 1;
    u8 ReturnWidth = Font[offset];
    bool SetPosition = false;
       
    u8 CharacterWidth = Font[2];
    u8 CharacterHeight = Font[3];
        
    u8 BytesPrColumn = CharacterHeight / 8;
    if ((CharacterWidth % 8) > 0)
        BytesPrColumn += 1;
        
    if (Character == ' ') // This is just a space - return the width of the selected character set
        return ReturnWidth;
    
    LCD_SetArea(x, y, x+CharacterWidth-1, y+CharacterHeight-1);
    LCD_WriteCommand(CMD_WR_MEMSTART);      

    for (row = 0; row < CharacterHeight; row++)
    {
        for (column = 0; column < CharacterWidth; column++)
        {
            if (SetPosition == true) {
                LCD_SetArea(x+column, y+row, x+Font[2]-1, y+Font[3]-1);
                LCD_WriteCommand(CMD_WR_MEMSTART);
                SetPosition = false;
            }
                
            if (row == 0)
            {
                if ((Font[BytesPrColumn * column + RowOffset + offset] & 1) > 0)
                {
                    LCD_WriteData(ForeColor);
                } else {
                    SetPosition = true;
                }
            }
            else if ((row % 8) == 0)
            {
                if (column == 0) RowOffset++;                 
                if ((Font[BytesPrColumn * column + RowOffset + offset] & 1) > 0)
                {
                    LCD_WriteData(ForeColor);
                } else {
                    SetPosition = true;
                }
            }
            else if ((row % 8) > 0)
            {
                if ((Font[BytesPrColumn * column + RowOffset + offset] & (power(2, (row % 8)))) > 0)  // Math.Pow = ^ (power)
                {
                    LCD_WriteData(ForeColor);
                } else {
                    SetPosition = true;
                }
            }                               
        }
    }
    
    return ReturnWidth;
}    

void LCD_TransparentText(u16 x, u16 y, u8 *str, const unsigned char *Font, u16 ForeColor)
{
  while (*str != 0)
  {
    x += LCD_PutTransparentChar(x,y,*str,Font,ForeColor);
    str++;
  }
}
void LCD_TransparentText_Center(u16 x0, u16 y0, u16 x1, u16 y1, u8 *str, const unsigned char *Font, u16 ForeColor)
{
  u8 i = 0;
  u16 x, y;
  u8 CharacterCount = 0;

  u8 *tmpPtr = str;
  while (*tmpPtr != 0)
  {
    tmpPtr++;
    CharacterCount++;
  }
  
  if (x0 != x1)
    x = (((x1-x0) - TextWidth(str, Font)) / 2) + x0;
  else
    x = x0;
   
  if (y0 != y1)
    y = (((y1-y0) - Font[3]) / 2) + y0;
  else
    y = y0;


  for (i = 0; i < CharacterCount; i++)
  {
    x += LCD_PutTransparentChar(x,y,*str,Font,ForeColor);
    str++;
  }
}

typedef union
{
    uint16_t val;
    uint8_t  v[2];
}uint8to16;

void LCD_DrawImage(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t *src)
{
    u32 i;
    u32 total = w*h*2;
    uint8to16 pixelVal;
	LCD_SetArea(x,y,x + w - 1,y + h -1);
	LCD_WriteCommand(CMD_WR_MEMSTART);
    for(i = 0; i <(total); i+=2)
    {
        pixelVal.v[0] = src[i];
        pixelVal.v[1] = src[i+1];
        LCD_WriteData(pixelVal.val);
    }
}

const uint16_t RGB332to565lookupTable[256] = {
    0x0000, 0x000a, 0x0015, 0x001f, 0x0120, 0x012a, 0x0135, 0x013f, 
    0x0240, 0x024a, 0x0255, 0x025f, 0x0360, 0x036a, 0x0375, 0x037f, 
    0x0480, 0x048a, 0x0495, 0x049f, 0x05a0, 0x05aa, 0x05b5, 0x05bf, 
    0x06c0, 0x06ca, 0x06d5, 0x06df, 0x07e0, 0x07ea, 0x07f5, 0x07ff, 
    0x2000, 0x200a, 0x2015, 0x201f, 0x2120, 0x212a, 0x2135, 0x213f, 
    0x2240, 0x224a, 0x2255, 0x225f, 0x2360, 0x236a, 0x2375, 0x237f, 
    0x2480, 0x248a, 0x2495, 0x249f, 0x25a0, 0x25aa, 0x25b5, 0x25bf, 
    0x26c0, 0x26ca, 0x26d5, 0x26df, 0x27e0, 0x27ea, 0x27f5, 0x27ff, 
    0x4800, 0x480a, 0x4815, 0x481f, 0x4920, 0x492a, 0x4935, 0x493f, 
    0x4a40, 0x4a4a, 0x4a55, 0x4a5f, 0x4b60, 0x4b6a, 0x4b75, 0x4b7f, 
    0x4c80, 0x4c8a, 0x4c95, 0x4c9f, 0x4da0, 0x4daa, 0x4db5, 0x4dbf, 
    0x4ec0, 0x4eca, 0x4ed5, 0x4edf, 0x4fe0, 0x4fea, 0x4ff5, 0x4fff, 
    0x6800, 0x680a, 0x6815, 0x681f, 0x6920, 0x692a, 0x6935, 0x693f, 
    0x6a40, 0x6a4a, 0x6a55, 0x6a5f, 0x6b60, 0x6b6a, 0x6b75, 0x6b7f, 
    0x6c80, 0x6c8a, 0x6c95, 0x6c9f, 0x6da0, 0x6daa, 0x6db5, 0x6dbf, 
    0x6ec0, 0x6eca, 0x6ed5, 0x6edf, 0x6fe0, 0x6fea, 0x6ff5, 0x6fff, 
    0x9000, 0x900a, 0x9015, 0x901f, 0x9120, 0x912a, 0x9135, 0x913f, 
    0x9240, 0x924a, 0x9255, 0x925f, 0x9360, 0x936a, 0x9375, 0x937f, 
    0x9480, 0x948a, 0x9495, 0x949f, 0x95a0, 0x95aa, 0x95b5, 0x95bf, 
    0x96c0, 0x96ca, 0x96d5, 0x96df, 0x97e0, 0x97ea, 0x97f5, 0x97ff, 
    0xb000, 0xb00a, 0xb015, 0xb01f, 0xb120, 0xb12a, 0xb135, 0xb13f, 
    0xb240, 0xb24a, 0xb255, 0xb25f, 0xb360, 0xb36a, 0xb375, 0xb37f, 
    0xb480, 0xb48a, 0xb495, 0xb49f, 0xb5a0, 0xb5aa, 0xb5b5, 0xb5bf, 
    0xb6c0, 0xb6ca, 0xb6d5, 0xb6df, 0xb7e0, 0xb7ea, 0xb7f5, 0xb7ff, 
    0xd800, 0xd80a, 0xd815, 0xd81f, 0xd920, 0xd92a, 0xd935, 0xd93f, 
    0xda40, 0xda4a, 0xda55, 0xda5f, 0xdb60, 0xdb6a, 0xdb75, 0xdb7f, 
    0xdc80, 0xdc8a, 0xdc95, 0xdc9f, 0xdda0, 0xddaa, 0xddb5, 0xddbf, 
    0xdec0, 0xdeca, 0xded5, 0xdedf, 0xdfe0, 0xdfea, 0xdff5, 0xdfff, 
    0xf800, 0xf80a, 0xf815, 0xf81f, 0xf920, 0xf92a, 0xf935, 0xf93f, 
    0xfa40, 0xfa4a, 0xfa55, 0xfa5f, 0xfb60, 0xfb6a, 0xfb75, 0xfb7f, 
    0xfc80, 0xfc8a, 0xfc95, 0xfc9f, 0xfda0, 0xfdaa, 0xfdb5, 0xfdbf, 
    0xfec0, 0xfeca, 0xfed5, 0xfedf, 0xffe0, 0xffea, 0xfff5, 0xffff 
};

void LCD_DrawImage332(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t *src)
{
    u32 i;
    u32 total = w*h;
	LCD_SetArea(x,y,x + w - 1,y + h -1);
	LCD_WriteCommand(CMD_WR_MEMSTART);
    for(i = 0; i <total; i++)
    {
        LCD_WriteData(RGB332to565lookupTable[src[i]]);
    }
}
//
//void LCD_ShowLoading(uint16_t x,uint16_t y)
//{
//    LCD_Circle(600,100,50,,1);
//}

const fontInfo_t *currentFont = &arial_16ptFontInfo;
uint16_t currentBackgroundColor = WHITE;
uint16_t currentForegroundColor = BLACK;

void SetFont(const fontInfo_t *font)
{
	currentFont = font;
}

void SetColor(uint16_t backgroundColor,uint16_t foregroundColor)
{
	currentBackgroundColor = backgroundColor;
	currentForegroundColor = foregroundColor;
}

// this function draws the single character
uint16_t DrawChar(uint16_t x, uint16_t y, uint8_t Character)
{
	uint16_t characterOffset;
	uint16_t characterWidth;
	uint8_t characterHeight;
	uint8_t numBytesEachRow = 0;
	characterHeight = currentFont->height;
	uint8_t bitCounter = 0;
	uint8_t byteCounter = 0;
	uint8_t i,j;
    uint8_t mask;
	
	// validate the input character
	if(Character < currentFont->startChar && Character > currentFont->endChar)
	{
		// no such character in this font
		return 0;
	}
	
	characterOffset = currentFont->descriptors[Character - currentFont->startChar].offset;
	characterWidth = currentFont->descriptors[Character - currentFont->startChar].width;
	numBytesEachRow = (characterWidth/8);
	if(characterWidth%8)
	{
		numBytesEachRow++;
	}
	// set the region 
	LCD_SetArea(x, y, x+characterWidth-1, y+characterHeight-1);
    LCD_WriteCommand(CMD_WR_MEMSTART);
	
	for(i = 0; i < characterHeight; i++)
	{
		bitCounter = 0;
		byteCounter = 0;
		mask = 0x80;
		for(j = 0; j < characterWidth; j++)
		{
			if(currentFont->bitmap[characterOffset]&mask)
			{
				LCD_WriteData(currentForegroundColor);
			}
			else
			{
				LCD_WriteData(currentBackgroundColor);
			}
			
			bitCounter++;
			
			if(bitCounter < 8)
			{
				mask = mask >> 1;
			}
			else
			{
				mask = 0x80;
				bitCounter = 0;
				characterOffset++;
				byteCounter++;
			}
		}
		
		if(byteCounter < numBytesEachRow)
		{
			characterOffset++;
		}
	}
    
    return characterWidth;
}

void DrawString(uint16_t x, uint16_t y,uint8_t *src)
{
    uint8_t count = 0;
    while(src[count] != '\0')
    {
        // skip spacewidth for the last 
        if(count != 0)
        {
           FillRectangle(x,y,currentFont->spaceWidth,currentFont->height);
            x += currentFont->spaceWidth;
        }
        
        x += DrawChar(x,y,src[count]);
        count++;
        
    }
}

uint16_t GetCharWidth(uint8_t character)
{
    return currentFont->descriptors[character - currentFont->startChar].width;
}

uint16_t GetStringWidth(uint8_t *src)
{
    uint16_t width = 0;
    uint8_t count = 0;
    while(src[count] != '\0')
    {
        // skip spacewidth for the last 
        if(count != 0)
        {
            width += currentFont->spaceWidth;
        }
        width += GetCharWidth(src[count]);
        count++;
    }
    return width;
}

uint8_t DrawStringInCenter(uint16_t x, uint16_t y,uint16_t w, uint16_t h,uint8_t *src)
{
	// calculate the x y position
	uint16_t calX,calY;
	uint16_t strWidth;
	strWidth = GetStringWidth(src);
	if(strWidth > w)
	{
		return 0;
	}
	else if(currentFont->height > h)
	{
		return 0;
	}
	else
	{
		calX = x + (w - strWidth)/2;
		calY = y + (h - currentFont->height)/2;
		DrawString(calX,calY,src);
		return 1;
	}
}

void DrawImage(uint16_t x,uint16_t y,uint8_t *src)
{
    u32 i;
	uint8to16 width;
	uint8to16 height;
                        
	width.v[0] = src[2];
	width.v[1] = src[3];
	
	height.v[0] = src[4];
	height.v[1] = src[5];
	
    u32 total = width.val * height.val;
	LCD_SetArea(x,y,x + width.val - 1,y + height.val -1);
	LCD_WriteCommand(CMD_WR_MEMSTART);
    for(i = 0; i < total; i++)
    {
        LCD_WriteData(RGB332to565lookupTable[src[i + 6]]);
    }
}

void DrawRectangle(uint16_t x,uint16_t y,uint16_t w, uint16_t h, uint8_t lineWidth)
{
    uint16_t right,bottom;
    uint8_t i;
    right = x + w;
    bottom = y + h;
    for(i = 0 ; i < lineWidth; i++)
    {
        LCD_Line(x,y,x,bottom,currentForegroundColor);
        LCD_Line(x,bottom,right,bottom,currentForegroundColor);
        LCD_Line(right,bottom,right,y,currentForegroundColor);
        LCD_Line(right,y,x,y,currentForegroundColor);
        
        x++; y++; right--; bottom--;
    }
}

void FillRectangle(uint16_t x,uint16_t y,uint16_t w,uint16_t h)
{
    uint32_t total = w*h;
    //uint16_t i;
    LCD_SetArea(x,y,x + w - 1,y + h -1);
    LCD_WriteCommand(CMD_WR_MEMSTART);
    while(total--)
    {
        LCD_WriteData(currentBackgroundColor);
    }
}