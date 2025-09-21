#ifndef __HYPOXICGUISCREEN_H
#define __HYPOXICGUISCREEN_H
#include "colors.h"

#define HYPOXIC_SCREEN_BG_COLOR	0xFFFF	
#define HYPOXIC_LBL_FG_COLOR	0x101E	
#define HYPOXIC_W	176
#define HYPOXIC_H	45
#define HYPOXIC_X	318
#define HYPOXIC_Y	14
// //#define DATETIME_FG_COLOR	0x786E
// //#define DATE_W		112
// //#define DATE_H		20
// //#define DATE_X		649
// //#define DATE_Y		50
// //#define TIME_W		74
// //#define TIME_H		20
// //#define TIME_X		668
// //#define TIME_Y		78



#define SET_VAL_BG_COLOR    DARKGRAY
#define SET_VAL_FG_COLOR    WHITE

#define HUMIDITY_BACK_IMG_X			10
#define HUMIDITY_BACK_IMG_Y			7
#define HUMIDITY_BACK_IMG_W			130
#define HUMIDITY_BACK_IMG_H			100

#define HUMIDITY_ICON_X			103
#define HUMIDITY_ICON_Y			16
#define HUMIDITY_ICON_W			33
#define HUMIDITY_ICON_H			45

//#define HUMIDITY_TEXT_FG_COLOR	0x0000
//#define HUMIDITY_TEXT_X			33
//#define HUMIDITY_TEXT_Y			59
//#define HUMIDITY_TEXT_W			70
//#define HUMIDITY_TEXT_H			45

#define HUMIDITY_VAL_TXT_FG_COLOR		0x0000
#define HUMIDITY_VAL_TXT_X			19
#define HUMIDITY_VAL_TXT_Y			17
#define HUMIDITY_VAL_TXT_W			80
#define HUMIDITY_VAL_TXT_H			45

#define HUMIDITY_SET_TXT_FG_COLOR		0xFFFF
#define HUMIDITY_SET_TXT_BG_COLOR		0x05bf
#define HUMIDITY_SET_VAL_TXT_X			90
#define HUMIDITY_SET_VAL_TXT_Y			70
#define HUMIDITY_SET_VAL_TXT_W			40
#define HUMIDITY_SET_VAL_TXT_H			30

#define HUMIDITY_SET_TXT_X			HUMIDITY_BACK_IMG_X
#define HUMIDITY_SET_TXT_Y			65
#define HUMIDITY_SET_TXT_W			85
#define HUMIDITY_SET_TXT_H			42

#define STATUS_MSG_TXT_COLOR	0x0000
#define STATUS_MSG_TXT_X		200		
#define STATUS_MSG_TXT_Y		71
#define STATUS_MSG_TXT_W		400
#define STATUS_MSG_TXT_H		39


//#define N2_CYLINDER_X			14
#define N2_CYLINDER_X			4
#define N2_CYLINDER_Y			131
#define N2_CYLINDER_W			53
#define N2_CYLINDER_H			200
//#define N2_LVL_X				31
#define N2_LVL_X				21
#define N2_LVL_Y				173
#define N2_LVL_W				20
#define N2_LVL_H				108

//#define O2_CYLINDER_X			74
#define O2_CYLINDER_X			56
#define O2_CYLINDER_Y			131
#define O2_CYLINDER_W			52
#define O2_CYLINDER_H			200
//#define O2_LVL_X				90
#define O2_LVL_X				72
#define O2_LVL_Y				173
#define O2_LVL_W				20
#define O2_LVL_H				108

//ADDED NEW FOR CO2
#define CO2_CYLINDER_X			111
#define CO2_CYLINDER_Y			131
#define CO2_CYLINDER_W			52
#define CO2_CYLINDER_H			200
#define CO2_LVL_X				128
#define CO2_LVL_Y				173
#define CO2_LVL_W				20
#define CO2_LVL_H				108



#define ICONS_SPACE_HORI		10
//#define O2_BACK_IMG_X			141
#define O2_BACK_IMG_X			170
#define O2_BACK_IMG_Y			125
#define O2_BACK_IMG_W			150
#define O2_BACK_IMG_H			200

//#define O2_ICON_IMG_X			142
#define O2_ICON_IMG_X			172
#define O2_ICON_IMG_Y			152
#define O2_ICON_IMG_W			62
#define O2_ICON_IMG_H			82


#define O2_VAL_TXT_FG_COLOR		0x0000
//#define O2_VAL_TXT_X			197
#define O2_VAL_TXT_X			228
#define O2_VAL_TXT_Y			148
#define O2_VAL_TXT_W			86
#define O2_VAL_TXT_H			45

//#define O2_PERCENT_SYM_X			218
#define O2_PERCENT_SYM_X			247
#define O2_PERCENT_SYM_Y			200
#define O2_PERCENT_SYM_W			27
#define O2_PERCENT_SYM_H			33

#define O2_SET_TXT_FG_COLOR		0xFFFF
#define O2_SET_TXT_BG_COLOR		0x05bf
#define O2_SET_VAL_TXT_X			O2_BACK_IMG_X
#define O2_SET_VAL_TXT_Y			247
#define O2_SET_VAL_TXT_W			O2_BACK_IMG_W
#define O2_SET_VAL_TXT_H			39

//#define O2_SET_TXT_X				185
#define O2_SET_TXT_X				214
#define O2_SET_TXT_Y				287
#define O2_SET_TXT_W				90
#define O2_SET_TXT_H				21


//#define PRSR_BACK_IMG_X			312
#define PRSR_BACK_IMG_X			328
#define PRSR_BACK_IMG_Y			125
#define PRSR_BACK_IMG_W			150
#define PRSR_BACK_IMG_H			200

//#define PRSR_ICON_IMG_X			317
#define PRSR_ICON_IMG_X			333
#define PRSR_ICON_IMG_Y			158
#define PRSR_ICON_IMG_W			46
#define PRSR_ICON_IMG_H			63

#define PRSR_VAL_TXT_FG_COLOR		0x0000
//#define PRSR_VAL_TXT_X			368
#define PRSR_VAL_TXT_X			386
#define PRSR_VAL_TXT_Y			148
#define PRSR_VAL_TXT_W			86
#define PRSR_VAL_TXT_H			45

//#define PRSR_PSI_SYM_X			384
#define PRSR_PSI_SYM_X			400
#define PRSR_PSI_SYM_Y			192
#define PRSR_PSI_SYM_W			46
#define PRSR_PSI_SYM_H			33

#define PRSR_SET_TXT_FG_COLOR		0xFFFF
#define PRSR_SET_TXT_BG_COLOR		0x05bf
#define PRSR_SET_VAL_TXT_X			PRSR_BACK_IMG_X
#define PRSR_SET_VAL_TXT_Y			247
#define PRSR_SET_VAL_TXT_W			PRSR_BACK_IMG_W
#define PRSR_SET_VAL_TXT_H			39

//#define PRSR_SET_TXT_X				318
#define PRSR_SET_TXT_X				334
#define PRSR_SET_TXT_Y				286
#define PRSR_SET_TXT_W				125
#define PRSR_SET_TXT_H				21

//#define TEMP_BACK_IMG_X			481
#define TEMP_BACK_IMG_X			486
#define TEMP_BACK_IMG_Y			125
#define TEMP_BACK_IMG_W			150
#define TEMP_BACK_IMG_H			200

//#define TEMP_ICON_IMG_X			492
#define TEMP_ICON_IMG_X			497
#define TEMP_ICON_IMG_Y			150
#define TEMP_ICON_IMG_W			46
#define TEMP_ICON_IMG_H			63

#define TEMP_VAL_TXT_FG_COLOR		0x0000
//#define TEMP_VAL_TXT_X			542
#define TEMP_VAL_TXT_X			542
#define TEMP_VAL_TXT_Y			147
#define TEMP_VAL_TXT_W			86
#define TEMP_VAL_TXT_H			45

#define TEMP_SYM_1_X			564
#define TEMP_SYM_1_Y			192
#define TEMP_SYM_1_W			14
#define TEMP_SYM_1_H			21

#define TEMP_SYM_2_X			580
#define TEMP_SYM_2_Y			192
#define TEMP_SYM_2_W			22
#define TEMP_SYM_2_H			33

#define TEMP_SET_TXT_FG_COLOR		0xFFFF
#define TEMP_SET_TXT_BG_COLOR		0x05bf
#define TEMP_SET_VAL_TXT_X			TEMP_BACK_IMG_X
#define TEMP_SET_VAL_TXT_Y			247
#define TEMP_SET_VAL_TXT_W			TEMP_BACK_IMG_W
#define TEMP_SET_VAL_TXT_H			39

//#define TEMP_SET_TXT_X				511
#define TEMP_SET_TXT_X				515
#define TEMP_SET_TXT_Y				285
#define TEMP_SET_TXT_W				94
#define TEMP_SET_TXT_H				21


// #define HUM_BACK_IMG_X			643
// #define HUM_BACK_IMG_Y			125
// #define HUM_BACK_IMG_W			150
// #define HUM_BACK_IMG_H			200

// #define HUM_ICON_IMG_X			656
// #define HUM_ICON_IMG_Y			159
// #define HUM_ICON_IMG_W			46
// #define HUM_ICON_IMG_H			63

// #define HUM_VAL_TXT_FG_COLOR		0x0000
// #define HUM_VAL_TXT_X			711
// #define HUM_VAL_TXT_Y			147
// #define HUM_VAL_TXT_W			44
// #define HUM_VAL_TXT_H			45

// #define HUM_SYM_X			716
// #define HUM_SYM_Y			200
// #define HUM_SYM_W			45
// #define HUM_SYM_H			39

// #define HUM_SET_TXT_FG_COLOR		0xFFFF
// #define HUM_SET_TXT_BG_COLOR		0x05bf
// #define HUM_SET_VAL_TXT_X			HUM_BACK_IMG_X
// #define HUM_SET_VAL_TXT_Y			247
// #define HUM_SET_VAL_TXT_W			HUM_BACK_IMG_W
// #define HUM_SET_VAL_TXT_H			39

// #define HUM_SET_TXT_X				654
// #define HUM_SET_TXT_Y				285
// #define HUM_SET_TXT_W				132
// #define HUM_SET_TXT_H				21

#define CO2_BACK_IMG_X			643
#define CO2_BACK_IMG_Y			125
#define CO2_BACK_IMG_W			150
#define CO2_BACK_IMG_H			200

#define CO2_ICON_IMG_X			649
#define CO2_ICON_IMG_Y			152
#define CO2_ICON_IMG_W			60
#define CO2_ICON_IMG_H			60

#define CO2_VAL_TXT_FG_COLOR		0x0000
#define CO2_VAL_TXT_X			710
#define CO2_VAL_TXT_Y			147
#define CO2_VAL_TXT_W			86
#define CO2_VAL_TXT_H			45

#define CO2_SYM_X			718
#define CO2_SYM_Y			200
#define CO2_SYM_W			27
#define CO2_SYM_H			33

#define CO2_SET_TXT_FG_COLOR		0xFFFF
#define CO2_SET_TXT_BG_COLOR		0x05bf
#define CO2_SET_VAL_TXT_X			CO2_BACK_IMG_X
#define CO2_SET_VAL_TXT_Y			247
#define CO2_SET_VAL_TXT_W			CO2_BACK_IMG_W
#define CO2_SET_VAL_TXT_H			39

#define CO2_SET_TXT_X				677
#define CO2_SET_TXT_Y				285
#define CO2_SET_TXT_W				82
#define CO2_SET_TXT_H				21


#define MAIN_PURGE_BACK_IMG_X		48
#define MAIN_PURGE_BACK_IMG_Y		343
#define MAIN_PURGE_BACK_IMG_W		88
#define MAIN_PURGE_BACK_IMG_H		120

#define MAIN_PURGE_ON_OFF_X			65
#define MAIN_PURGE_ON_OFF_Y			358
#define MAIN_PURGE_ON_OFF_W			50
#define MAIN_PURGE_ON_OFF_H			50

#define INTERLOCK_BACK_IMG_X		165
#define INTERLOCK_BACK_IMG_Y		343
#define INTERLOCK_BACK_IMG_W		88
#define INTERLOCK_BACK_IMG_H		120

#define INTERLOCK_ON_OFF_IMG_X		183
#define INTERLOCK_ON_OFF_IMG_Y		358
#define INTERLOCK_ON_OFF_IMG_W		50
#define INTERLOCK_ON_OFF_IMG_H		50

#define BULB1_BACK_IMG_X			283
#define BULB1_BACK_IMG_Y			343
#define BULB1_BACK_IMG_W			92
#define BULB1_BACK_IMG_H			120

#define BULB1_ON_OFF_IMG_X			306
#define BULB1_ON_OFF_IMG_Y			356
#define BULB1_ON_OFF_IMG_W			50
#define BULB1_ON_OFF_IMG_H			50

#define BULB2_BACK_IMG_X			411	
#define BULB2_BACK_IMG_Y			343
#define BULB2_BACK_IMG_W			94
#define BULB2_BACK_IMG_H			120

#define BULB2_ON_OFF_IMG_X			438
#define BULB2_ON_OFF_IMG_Y			356
#define BULB2_ON_OFF_IMG_W			50
#define BULB2_ON_OFF_IMG_H			50

#define SOCKET_BACK_IMG_X			528
#define SOCKET_BACK_IMG_Y			343
#define SOCKET_BACK_IMG_W			88
#define SOCKET_BACK_IMG_H			120

#define SOCKET_ON_OFF_IMG_X			547
#define SOCKET_ON_OFF_IMG_Y			357
#define SOCKET_ON_OFF_IMG_W			50
#define SOCKET_ON_OFF_IMG_H			50

#define BACK_ICON_X					654
#define BACK_ICON_Y					353
#define BACK_ICON_W					100
#define BACK_ICON_H					100

#define WATER_LVL_ICON_X    13
#define WATER_LVL_ICON_Y    18
#define WATER_LVL_ICON_W    75
#define WATER_LVL_ICON_H    84


#define WATER_LVL_BG_COLOR		0xFFFF
#define WATER_LVL_FG_COLOR		0x0000

#define WATER_LVL_LBL_X     97
#define WATER_LVL_LBL_Y     34
#define WATER_LVL_LBL_W     127
#define WATER_LVL_LBL_H     24

#define WATER_LVL_VAL_X     97
#define WATER_LVL_VAL_Y     60
#define WATER_LVL_VAL_W     127
#define WATER_LVL_VAL_H     24
#endif