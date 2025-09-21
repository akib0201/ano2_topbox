#ifndef __SSD1963_H
#define __SSD1963_H


#include "variable_type.h"
#include "stm32f4xx_hal.h"
#include "fonts.h"

u16 Lcd_Color565(u32 RGB);  // RGB颜色转为16位(565)
typedef union
{
  u16 U16;
  u8 U8[2];
}ColorTypeDef;

//void LCD_Text(u16 x, u16 y, u8 *str, u16 len,u16 Color, u16 bkColor);
void LCD_Text(u16 x, u16 y, u8 *str, const unsigned char *Font, u16 ForeColor, u16 BackColor);
void LCD_Line(u16 x0, u16 y0, u16 x1, u16 y1,u16 color);
void LCD_Circle(u16 cx,u16 cy,u16 r,u16 color,u8 fill); 
void LCD_Rectangle(u16 left, u16 top, u16 right, u16 bottom, u16 color, u8 fill);
void LCD_Square(u16 x0, u16 y0, u16 width, u16 color,u8 fill);
void LCD_ClearCharBox(u16 x,u16 y,u16 color);

void LCD_DispPic_FullSize(const unsigned char *str);
void LCD_DispPic(u16 x0, u16 y0, const unsigned char *str);
void LCD_ShowImg(void);
void LCD_ShowTiger(void);
void LCD_DrawImage(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t *src);
void LCD_DrawImage332(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t *src);
void LCD_ShowLoading(uint16_t x,uint16_t y);

void DrawImage(uint16_t x,uint16_t y,uint8_t *src);
uint16_t DrawChar(uint16_t x, uint16_t y, uint8_t Character);
void SetColor(uint16_t backgroundColor,uint16_t foregroundColor);
void SetFont(const fontInfo_t *font);

uint16_t GetCharWidth(uint8_t character);
uint16_t GetStringWidth(uint8_t *src);

void DrawString(uint16_t x, uint16_t y,uint8_t *src);
// returns 0 on error
uint8_t DrawStringInCenter(uint16_t x, uint16_t y,uint16_t w, uint16_t h,uint8_t *src);
void DrawRectangle(uint16_t x,uint16_t y,uint16_t w, uint16_t h, uint8_t lineWidth);
void FillRectangle(uint16_t x,uint16_t y,uint16_t w,uint16_t h);



int power (int m, int n);

#endif