#ifndef __DATE_TIME_SCREEN_H
#define __DATE_TIME_SCREEN_H

#define DATE_W		112
#define DATE_H		25
#define DATE_X		649
#define DATE_Y		50

#define TIME_W		112
#define TIME_H		25
#define TIME_X		649
#define TIME_Y		78

#define DATE_BG_COLOR	0xFFFF	
#define DATE_FG_COLOR	0x786E

#define TIME_BG_COLOR	0xFFFF	
#define TIME_FG_COLOR	0x786E

#define DATE_STRING_FORMAT		"%02d-%02d-%02d"
#define TIME_STRING_FORMAT		"%02d:%02d:%02d"

void EnableDateTimeInScreen(void);
void DisableDateTimeInScreen(void);
void DrawDateTimeInScreen(void);
void UpdateDateTimeInScreen(void);
#endif