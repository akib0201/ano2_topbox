#ifndef __KEYBOARDSCREENGUI_H
#define __KEYBOARDSCREENGUI_H

#define KEYBOARD_RECT_X			0
#define KEYBOARD_RECT_Y			330
#define KEYBOARD_RECT_W			800
#define KEYBOARD_RECT_H			150
#define KEYBOARD_RECT_BG_COL	0xBDF7

#define KEYBOARD_TEXTBOX_X		11		
#define KEYBOARD_TEXTBOX_Y		349
#define KEYBOARD_TEXTBOX_W		178
#define KEYBOARD_TEXTBOX_H		47


#define KEYBOARD_TEXTBOX_OUTLINE_W		2
#define KEYBOARD_TEXTBOX_TXT_X	(KEYBOARD_TEXTBOX_X +KEYBOARD_TEXTBOX_OUTLINE_W+5)
#define KEYBOARD_TEXTBOX_TXT_Y	(KEYBOARD_TEXTBOX_Y + KEYBOARD_TEXTBOX_OUTLINE_W +7)
#define KEYBOARD_TEXTBOX_BG_COLOR		0xFFFF
#define KEYBOARD_TEXTBOX_FG_COLOR		0x0000
#define KEYBOARD_TEXTBOX_OUTLINE_COLOR		0x9eff

#define KEYBOARD_LABEL_X		6
#define KEYBOARD_LABEL_Y		400
#define KEYBOARD_LABEL_W		192
#define KEYBOARD_LABEL_H		35
#define KEYBOARD_LABEL_FG_COLOR		0xFFFF
#define KEYBOARD_LABEL_BG_COLOR		KEYBOARD_RECT_BG_COL

#define KEYBOARD_VAL_RANGE_X	6
#define KEYBOARD_VAL_RANGE_Y	439
#define KEYBOARD_VAL_RANGE_W	192
#define KEYBOARD_VAL_RANGE_H	35
#define KEYBOARD_VAL_RANGE_FG_COLOR		0xFFFF
#define KEYBOARD_VAL_RANGE_BG_COLOR		KEYBOARD_RECT_BG_COL

#define KEY_BG_COLOR			0x0000
#define KEY_FG_COLOR			0xFFFF

#define KEY_PRESSED_BG_COLOR	0xFFFF
#define KEY_PRESSED_FG_COLOR	0x0000

#define KEY_W			72
#define KEY_H			72
#define KEY_COL_SPACING 2
#define KEY_ROW_SPACING 2

#define KEY_1_X		203
#define KEY_1_Y		332
#define KEY_1_W		KEY_W
#define KEY_1_H		KEY_H

#define KEY_2_X		277
#define KEY_2_Y		KEY_1_Y
#define KEY_2_W		KEY_W
#define KEY_2_H		KEY_H

#define KEY_3_X		351
#define KEY_3_Y		KEY_1_Y
#define KEY_3_W		KEY_W
#define KEY_3_H		KEY_H

#define KEY_4_X		425
#define KEY_4_Y		KEY_1_Y
#define KEY_4_W		KEY_W
#define KEY_4_H		KEY_H

#define KEY_5_X		499
#define KEY_5_Y		KEY_1_Y
#define KEY_5_W		KEY_W
#define KEY_5_H		KEY_H

#define KEY_6_X		573
#define KEY_6_Y		KEY_1_Y
#define KEY_6_W		KEY_W
#define KEY_6_H		KEY_H

#define KEY_7_X		647
#define KEY_7_Y		KEY_1_Y
#define KEY_7_W		KEY_W
#define KEY_7_H		KEY_H

#define KEY_8_X		KEY_1_X
#define KEY_8_Y		406
#define KEY_8_W		KEY_W
#define KEY_8_H		KEY_H

#define KEY_9_X		KEY_2_X
#define KEY_9_Y		KEY_8_Y
#define KEY_9_W		KEY_W
#define KEY_9_H		KEY_H

#define KEY_10_X		KEY_3_X
#define KEY_10_Y		KEY_8_Y
#define KEY_10_W		KEY_W
#define KEY_10_H		KEY_H

#define KEY_11_X		KEY_4_X
#define KEY_11_Y		KEY_8_Y
#define KEY_11_W		KEY_W
#define KEY_11_H		KEY_H

#define KEY_12_X		KEY_5_X
#define KEY_12_Y		KEY_8_Y
#define KEY_12_W		KEY_W
#define KEY_12_H		KEY_H

#define KEY_13_X		KEY_6_X
#define KEY_13_Y		KEY_8_Y
#define KEY_13_W		KEY_W
#define KEY_13_H		KEY_H

#define KEY_14_X		KEY_7_X
#define KEY_14_Y		KEY_8_Y
#define KEY_14_W		KEY_W
#define KEY_14_H		KEY_H

#define KEY_15_X		(KEY_7_X + 74)
#define KEY_15_Y		KEY_1_Y
#define KEY_15_W		KEY_W
#define KEY_15_H		((KEY_H*2) + 2)

#define KEY_ENTER_TXT_H		(KEY_15_H/5)


#endif