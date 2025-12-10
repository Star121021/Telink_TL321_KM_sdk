/********************************************************************************************************
 * @file     AAA_Public_matrix.c
 *
 * @brief    This is the source file for KMD SDK
 *
 * @author	 KMD GROUP
 * @date         01,2022
 *
 * @par     Copyright (c) 2022, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *******************************************************************************************************/

#include "app_public.h"


#define SCAN_DISABLE	1
#define SCAN_ENABLE		0
#if(0)
u8 const map_window[TOTAL_ROW][TOTAL_COL] =
{   // 0            1            2             3         4           5            6          7            8              9          A
/*0*/{KB_LShift,	0,          KB_P1,		KB_P2,		KB_Z,		KB_J,		KB_douhao,	KB_K,        KB_denghao, KB_juhao,   KB_PrtSc},
/*1*/{KB_RShift,	0,          KB_P3,      KB_P4,		KP_8,		KB_fenhao,	KB_L,		KB_G,        KP_5,       KP_4,       KB_Enter},
/*2*/{0,            KB_LAlt,	0,          KB_K151,	KB_F1,		KB_Caps,	KB_Q,		KB_A,        KB_S,       KB_F,       KB_D},
/*3*/{0,            KB_RAlt,	0,          0,          KB_F2,		KB_F12,		KB_Lguohao,	KB_Rguohao,  KB_dunhao,  KB_2,       KB_1},
/*4*/{KB_K310,	    0,          KB_LCtrl,	0,          KB_6,		KB_Y,		KB_P,		KB_O,        KB_U,       KB_xiegang, KB_I},
/*5*/{KB_K311,      0,          KB_RCtrl,	0,          KB_W,		KB_X,		KB_T,       KB_K132,     KB_K133,    KB_K131,    KB_dunhao},
/*6*/{KB_K312,      0,          0,          KB_LWin,	KB_Tab,		KB_F9,		KB_F8,      KB_F7,       KB_jianhao, KB_0,       KB_4},
/*7*/{0,            KB_RWin,	0,          0,          0,          0,          0,          0,           0,          0,           0},
/*8*/{KB_H,		    KB_V,		KB_APP,		KB_5,       T_FN,       KB_F11,		KB_F10,     KB_9,        KB_3,       KB_7,       KB_8},
/*9*/{KB_PgDown,	KP_Del,     KP_jianhao,	KP_0,		KB_F6,		KB_F5,		KB_F4,      KB_F3,       KB_K150,    KB_R,       KB_Esc},
/*A*/{KB_Right,	    KB_Left,    KB_Down,	KB_Up,		KB_Space,	KB_N,		KB_B,		KP_chenghao, KP_chuhao, KB_C,        KB_M},
/*B*/{KB_PgUp,	    KB_Delete,  KB_End,		KB_Home,	KP_jiahao,	KB_Num,		KP_3,       KB_K107,     KP_2,       KP_1,       KB_E},
/*C*/{KB_Insert,	KB_wenhao,	KP_enter,	KB_yinhao,	KB_Back,	KP_9,		KP_6,	    KB_wenhao,   KP_7,       KB_K14,     KB_xiegang},
/*D*/{0,			0,          0,          0,			0,			0,          0,          0,           KB_Scroll,   0,          0},
};

u8 const map_window_fn[TOTAL_ROW][TOTAL_COL] =
{   // 0            1            2             3         4           5            6          7            8              9          A
/*0*/{KB_LShift,	0,          KB_P1,		KB_P2,		KB_Z,		KB_J,		KB_douhao,	KB_K,        KB_denghao, KB_juhao,   KB_PrtSc},
/*1*/{KB_RShift,	0,          KB_P3,      KB_P4,		KP_8,		KB_fenhao,	KB_L,		KB_G,        KP_5,       KP_4,       KB_Enter},
/*2*/{0,            KB_LAlt,	0,          KB_K151,	KB_F1,		KB_Caps,	KB_Q,		KB_A,        KB_S,       KB_F,       KB_D},
/*3*/{0,            KB_RAlt,	0,          0,          KB_F2,		KB_F12,		KB_Lguohao,	KB_Rguohao,  KB_dunhao,  KB_2,       KB_1},
/*4*/{KB_K310,	    0,          KB_LCtrl,	0,          KB_6,		KB_Y,		KB_P,		KB_O,        KB_U,       KB_xiegang, KB_I},
/*5*/{KB_K311,      0,          KB_RCtrl,	0,          KB_W,		KB_X,		KB_T,       KB_K132,     KB_K133,    KB_K131,    KB_dunhao},
/*6*/{KB_K312,      0,          0,          KB_LWin,	KB_Tab,		KB_F9,		KB_F8,      KB_F7,       KB_jianhao, KB_0,       KB_4},
/*7*/{0,            KB_RWin,	0,          0,          0,          0,          0,          0,           0,          0,           0},
/*8*/{KB_H,		    KB_V,		KB_APP,		KB_5,       T_FN,       KB_F11,		KB_F10,     KB_9,        KB_3,       KB_7,       KB_8},
/*9*/{KB_PgDown,	KP_Del,     KP_jianhao,	KP_0,		KB_F6,		KB_F5,		KB_F4,      KB_F3,       KB_K150,    KB_R,       KB_Esc},
/*A*/{KB_Right,	    KB_Left,    KB_Down,	KB_Up,		KB_Space,	KB_N,		KB_B,		KP_chenghao, KP_chuhao, KB_C,        KB_M},
/*B*/{KB_PgUp,	    KB_Delete,  KB_End,		KB_Home,	KP_jiahao,	KB_Num,		KP_3,       KB_K107,     KP_2,       KP_1,       KB_E},
/*C*/{KB_Insert,	KB_wenhao,	KP_enter,	KB_yinhao,	KB_Back,	KP_9,		KP_6,	    KB_wenhao,   KP_7,       KB_K14,     KB_xiegang},
/*D*/{0,			0,          0,          0,			0,			0,          0,          0,           KB_Scroll,   0,          0},
};
#else
u8 const map_window[TOTAL_ROW][TOTAL_COL] =
{
    {KB_Pause,	S_POWER,	0,	        S_SLEEP,	KB_RCtrl,	KB_RWin,	KB_LCtrl,	KB_F5},
    {KB_Q,		KB_Tab,		KB_A,	    KB_Esc,		KB_Z,		KB_LShift,	KB_dunhao,	KB_1},
    {KB_W,		KB_Caps,	KB_S,		KB_K45,		KB_X,		KB_RShift,	KB_F1,	    KB_2},
    {KB_E,	    KB_F3,		KB_D,		KB_F4,		KB_C,		KB_LWin,	KB_F2,		KB_3},
    {KB_R,		KB_T,		KB_F,		KB_G,		KB_V,		KB_B,	    KB_5,	    KB_4},
    {KB_U,      KB_Y,	    KB_J,		KB_H,	    KB_M,		KB_N,		KB_6,	    KB_7},
    {KB_I,		KB_Rguohao,	KB_K,		KB_F6,      KB_douhao,	KB_K56,		KB_denghao,	KB_8},
    {KB_O,      KB_F7,	    KB_L,		0,	        KB_juhao,	KB_APP,	    KB_F8,	    KB_9},
    {KB_P,		KB_Lguohao,	KB_fenhao,	KB_yinhao,	KB_K42,	    KB_wenhao,	KB_jianhao,	KB_0},
    {KB_Scroll,	KB_K150,	T_FN,		KB_LAlt,	0,	        KB_RAlt,	KB_K151,	KB_PrtSc},
    {KB_K14,	KB_Back,	KB_xiegang,	KB_F11,	    KB_Enter,	KB_F12,		KB_F9,	    KB_F10},
    {KP_7,	    KP_4,		KP_1,		KB_Space,	KB_Num,		KB_Down,    KB_Delete,  S_POWER},
    {KP_8,	    KP_5,		KP_2,		KP_0,	    KP_chuhao,	KB_Right,	KB_Insert,	S_SLEEP},
    {KP_9,		KP_6,		KP_3,		KP_Del,     KP_chenghao,KP_jianhao,	KB_PgUp,    KB_PgDown},
    {KP_jiahao,	KB_K107,    KP_enter,	KB_Up,	    C_Play,	    KB_Left,	KB_Home,	KB_End},
    {0,	        KB_LShift,	KB_RShift,	C_volDown,	C_volUP,	C_nextTrace,C_prevTrace,C_Media},
    {0,	        KB_LWin,	C_wForward,	C_wStop,	C_wBack,	C_wRefresh,	0,			C_wSearch},
    {0,	        0,		    0,		    0,	        C_mute,	    C_computer,	C_wHome,	KB_K151},
};

u8 const map_window_fn[TOTAL_ROW][TOTAL_COL] =
{
    {KB_Pause,	S_POWER,	0,	        S_SLEEP,	KB_RCtrl,	KB_RWin,	KB_LCtrl,	C_stop},
    {KB_Q,		KB_Tab,		KB_A,	    KB_Esc,		KB_Z,		KB_LShift,	KB_dunhao,	KB_1},
    {KB_W,		KB_Caps,	KB_S,		KB_K45,		KB_X,		KB_RShift,	C_Media,	KB_2},
    {KB_E,	    C_volUP,	KB_D,		C_mute,		KB_C,		KB_LWin,	C_volDown,	KB_3},
    {KB_R,		KB_T,		KB_F,		KB_G,		KB_V,		KB_B,	    KB_5,	    KB_4},
    {KB_U,      KB_Y,	    KB_J,		KB_H,	    KB_M,		KB_N,		KB_6,	    KB_7},
    {KB_I,		KB_Rguohao,	KB_K,		C_prevTrace,KB_douhao,	KB_K56,		KB_denghao,	KB_8},
    {KB_O,      C_Play,	    KB_L,		0,	        KB_juhao,	KB_APP,	    C_nextTrace,KB_9},
    {KB_P,		KB_Lguohao,	KB_fenhao,	KB_yinhao,	KB_K42,	    KB_wenhao,	KB_jianhao,	KB_0},
    {KB_Scroll,	KB_K150,	T_FN,		KB_LAlt,	0,	        KB_RAlt,	KB_K151,	KB_PrtSc},
    {KB_K14,	KB_Back,	KB_xiegang,	C_calculator,KB_Enter,	KB_F12,		C_email,	C_wHome},
    {KP_7,	    KP_4,		KP_1,		KB_Space,	KB_Num,		KB_Down,    KB_Delete,  S_POWER},
    {KP_8,	    KB_5,		KP_2,		KP_0,	    KP_chuhao,	KB_Right,	KB_Insert,	S_SLEEP},
    {KP_9,		KB_6,		KP_3,		KP_Del,     KP_chenghao,KP_jianhao,	KB_PgUp,    KB_PgDown},
    {KP_jiahao,	KB_K107,    KP_enter,	KB_Up,	    C_Play,	    KB_Left,	KB_Home,	KB_End},
    {0,	        KB_LShift,	KB_RShift,  C_volDown,	C_volUP,	C_nextTrace,C_prevTrace,C_Media},
    {0,	        KB_LWin,	C_wForward,	C_wStop,	C_wBack,	C_wRefresh,	0,			C_wSearch},
    {0,	        0,		    0,		    0,	        C_mute,	    C_computer,	C_wHome,	KB_K151},
};
#endif

enum {
    WINDOW_TYPE,
    ANDROID_TYPE,
    APPLE_TYPE,
};
u8 ios_type = WINDOW_TYPE;

u32 row_pins[TOTAL_ROW] = GPIO_ROW_PIN;
u32 col_pins[TOTAL_COL] = GPIO_COL_PIN;
u32 scan_buf[TOTAL_COL]={0, 0, 0, 0, 0, 0, 0, 0};

/**
 * @brief	initial matrix key
 * @param	none
 * @return	none
 */
void matrix_init()
{
	u8 i;

	for (i = 0; i < TOTAL_COL; i++)
	{
		/* set COL(8) pin to pull-down 100K, output low level */
		gpio_set_gpio_en(col_pins[i]);
		gpio_set_output_en(col_pins[i], 0);
		gpio_set_input_en(col_pins[i],1);
		gpio_setup_up_down_resistor(col_pins[i],PM_PIN_PULLDOWN_100K);
		gpio_write(col_pins[i],SCAN_ENABLE);
	}
	
	for (i = 0; i < TOTAL_ROW; i++)
	{
		/* set ROW(18) pin to pull-up 10K */
		gpio_set_gpio_en(row_pins[i]);
		gpio_set_output_en(row_pins[i], 0);
		gpio_set_input_en(row_pins[i],1);
		gpio_setup_up_down_resistor(row_pins[i],PM_PIN_PULLUP_1M);
		//gpio_setup_up_down_resistor(row_pins[i],PM_PIN_PULLUP_10K);
	}
}

/**
 * @brief	get row value
 * @param	none
 * @return	row value
 * @note	when key press, if row pin level == 0, means have key press, bit0~bit17 correspond row0~row17
 */
_attribute_ram_code_ u32 get_row_value()
{
	u32 value=0;

	for (u8 cnt = 0; cnt < TOTAL_ROW; cnt++)
	{
		if (gpio_read(row_pins[cnt]) == 0)
		{
			value |= 1<<cnt; //save key press
		}

	#if EMI_TEST_FUN_ENABLE_AAA
		emi_cd_push_fifo();
	#endif
	}

	return value; //return key press result
}

/**
 * @brief	set row pin wake up from suspend
 * @param	enable 0:disable wake up , 1:enable wake up
 * @return	none
 */
_attribute_ram_code_ void set_suspend_wakeup_level( u8 en)
{
	for (int i = 0; i < TOTAL_ROW; i++)
	{
		if (gpio_read(row_pins[i]))
		{
			cpu_set_gpio_wakeup(row_pins[i], 0, en); //low level wakeup suspend
		}
		else
		{
			cpu_set_gpio_wakeup(row_pins[i], 1, en); //high level wakeup suspend
		}
	}
}


u8 has_new_key_event_f = 0;
u8 scan_count = 0;
u32 last_scan_result = 0;
u8 flag_count = 0;

u8 key_fn_flag = 0;
u8 key_fn_test = 0;

#if EMI_TEST_FUN_ENABLE
/**
 * @brief	emi key scan process
 * @param	none
 * @return	key scan result, 0:no key, 1:have new key
 */
_attribute_ram_code_ u8  emi_key_scan()
{
	u32 scan_result;
	u8  col,x;
	u8  has_new_key_event_f = 0;
	u32 delay_clock;

	key_buf.keycode[0] = 0; //clear key code

	for (col = 0; col < TOTAL_COL; col++)
	{
		emi_cd_push_fifo(); //refresh emi cd fifo

		/* set col_pins[col] output low */
		gpio_set_output_en(col_pins[col],1);
		gpio_write(col_pins[col],0);
		delay_clock = clock_time();

		do{
			emi_cd_push_fifo(); //refresh emi cd fifo
		} while(!clock_time_exceed(delay_clock, 20));

		scan_result = get_row_value(); //get row value

		/* disable col_pins[col] output */
		gpio_set_output_en(col_pins[col],0);

		emi_cd_push_fifo(); //refresh emi cd fifo

		if (scan_result != scan_buf[col])
		{ //has new key
			scan_buf[col] = scan_result;

			has_new_key_event_f = 1;
		}
		
		if (has_new_key_event_f)
		{
			for (x = 0; x < TOTAL_ROW; x++)
			{
				emi_cd_push_fifo(); //refresh emi cd fifo

				if (scan_result & (1<<x))
				{
					key_buf.keycode[0] = map_window[x][col]; //get key code
				}
			}
		}
	}

	return has_new_key_event_f;
}
#endif

/**
 * @brief	normal key scan process
 * @param	flag
 * @return	key scan result, 0:no key, 1:have new key
 */
_attribute_ram_code_ u8 scan(u8 flag)
{
	u32 scan_result = 0;
	u8  col, x;
	u8  has_new_key_event_f = 0;
	u32 delay_clock;
	
	scan_result = get_row_value(); //get row result
	
	flag_count++; //scan count plus 1
	
	if (last_scan_result != scan_result)
	{ //current scan result != last scan result, means have new key
		last_scan_result = scan_result;
		
		flag_count = 0; //if have new key then clear scan count(flag_count)
	}

	if ((flag_count > 2) && (key_buf.press_cnt == 0))
	{ //means have no new key, return directly
		flag_count = 0x3F;

		return 0;
	}

	/* The row value changed, scan the keyboard to get key value */
	key_buf.special_key_press_f = 0; //clear key press flag
	key_buf.press_cnt = 0; //clear key press cnt
	
	for (col = 1; col < TOTAL_COL; col++)
	{ //Disable col pin output from 1 to TOTAL_COL(8)
		gpio_set_output_en(col_pins[col], 0);
		//gpio_write(col_pins[col], 0);
	}

	/* col_0 output low level */
	gpio_set_output_en(col_pins[0], 1);
	gpio_write(col_pins[0], 0);

	/* save current time */
	delay_clock = clock_time();
		
	/* Start scanning column by column */
	for (col = 0; col < TOTAL_COL; col++)
	{
	
		/* Wait for the level signal to stabilize */
		while (!clock_time_exceed(delay_clock, 5));
		/* get row value */
		scan_result = get_row_value();

		/* disable current COL output */
		gpio_set_output_en(col_pins[col], 0);
		//gpio_write(col_pins[col], 0);
		
		/* enable next column output low level */
		if (col < (TOTAL_COL-1))
		{
			gpio_set_output_en(col_pins[col+1], 1); //enable output
			gpio_write(col_pins[col+1], 0); //set output low
			delay_clock = clock_time(); //save current time
		}
	   
		u8 cnt = 0; //The number of buttons in the current column

		//check which row have value(when key link to row be press, row value be set) in current column
		for (x = 0; x < TOTAL_ROW; x++)
		{			
			if (scan_result & (1<<x)) //check row value, bit0~bit17 correspond row0~row17
	        { //row[x] have value, means col_pins[col]/row_pins[x] be press
				set_special_key_flag(map_window[x][col]); //set key flag for special function
				
				key_buf.press_cnt ++; //press_cnt plus 1

				cnt ++; //The number be pressed in the current column plus 1

				if (cnt > 1)
				{ //there is more than 1 key press in current column
					scan_result|= BIT(31); //set bit(31) to indicate there has ghost key
				}
	        }		
		}
		
		if (scan_result != scan_buf[col])
		{ //current row value(col) != last row value(col)
			scan_buf[col] = scan_result; //save current row valueto scan_buf_aaa[col]

			has_new_key_event_f = 1; //set has new key flag
		}
	}

	/* key scan complete, set all col output low, wait for next key scan */
	for (col = 0; col < TOTAL_COL; col++)
	{
		gpio_set_output_en(col_pins[col],1); //enable output

		gpio_write(col_pins[col],0); //set output low
	}

	if (has_new_key_event_f)
	{ //if has new key, reset idle count
		reset_idle_status();
	}
	
#if IOS_TYPE_CHAECK_FUN_ENABLE
	if (key_buf.special_key_press_f == (T_ESC_PRESS|T_U_PRESS))
	{
		ios_type = WINDOW_TYPE;
		combination_flag = 1;
	}
	else if (key_buf.special_key_press_f == (T_ESC_PRESS|T_I_PRESS))
	{
		ios_type = ANDROID_TYPE;
		combination_flag = 1;
	}
	else if (key_buf.special_key_press_f == (T_ESC_PRESS|T_O_PRESS))
	{
		ios_type = APPLE_TYPE;
		combination_flag = 1;
	}
#endif

	if (key_buf.special_key_press_f == (FN_PRESS|T_ESC_PRESS))
	{ //if FN+ESC both press, reverse FN function
		if (key_fn_test == 0)
		{
			key_fn_test = 1; //key press
			key_fn_flag = ~key_fn_flag;
		}
	}
	else 
	{
		key_fn_test = 0; //key release
	}

	return has_new_key_event_f;
}

/**
 * @brief	key scan process
 * @param	flag
 * @return	key scan result, 0:no key, 1:have new key
 */
_attribute_ram_code_ u8 key_scan()
{
	u8 col, x;
	u8 has_new_key_event_f = 0;

	u8 result = scan(0); //get scan result

	scan_count ++; //scan count plus 1

	if (result)
	{ //if have new key, clear scan_count
		scan_count = 0;
	}

	if (scan_count == 1)
	{ //if scan_count == 1, means there has a new key value and already debounce 1 times(debounce time = 1 suspend interval),
		if (result == 0)
		{ //if result == 0, means key value have no change
			has_new_key_event_f = 1; //set has new key event
		}
	}
	else if (scan_count > 1)
	{  //if scan_count > 1, means key value have no change(have no new key)
		scan_count = 2;
	}
	
	if (has_new_key_event_f)
	{
	    if (key_buf.press_cnt == 0)
	    { //all key release
            key_buf.special_key_press_f = 0;
        }

	    /* clear key cnt and key buffer */
		key_buf.cnt = 0;
		memset(&key_buf.keycode[0], 0, MAX_BTN_CNT);

		/* check ghsot, in any two columns, each column stores more than two rows of key values, which is considered to have ghost keys */
		for (col = 0; col < TOTAL_COL; col++)
		{
			for (int j = (col+1); j < TOTAL_COL; j++)
			{
				if (((scan_buf[col] & BIT(31)) || (scan_buf[j] & BIT(31))) && (scan_buf[col] & scan_buf[j] & (~ BIT(31))))
				{ //col_pins[col] and col_pins[i] both have more than two row value, so there has ghost key
					tlkapi_printf(APP_LOG_EN, "has ghost key\n");
					return 0; //has ghost, return directly
				}
			}

			/* get normal key value */
			for (x = 0; x < TOTAL_ROW; x++)
			{
				if (scan_buf[col] & (1<<x))		//
			  	{
					u8 keycode = 0;
					
					if (key_buf.special_key_press_f & FN_PRESS)
					{
						keycode = map_window_fn[x][col]; //get FN code
					}
					else
					{
						keycode = map_window[x][col]; //get normal code
					}

                    //tlkapi_send_string_data(APP_HOST_EVT_LOG_EN, "x", &x, 1);
                    //tlkapi_send_string_data(APP_HOST_EVT_LOG_EN, "col", &col, 1);

                    set_special_key_flag(map_window[x][col]); //set special flag

					save_key(keycode); //save code
					
					//printf("---col=%d, row=%d, keycode=0x%1x.\r\n", col, x, keycode);
			  	}
			}
		}
	}

	return has_new_key_event_f;
}

/**
 * @brief	check ghost key
 * @param	none
 * @return	none
 * @note 	in any two columns, each column stores more than two rows of key values, which is considered to have ghost keys
 */
u8 check_ghost(void)
{
#if 0
	unsigned char pt1, scan_line,tmp;
	unsigned char phantom = 0x00;
	for (pt1 = 0; pt1 < TOTAL_COL; pt1++)
	{
		scan_line = scan_buf_aaa[pt1];
		tmp = phantom & scan_line;		//if tmp==0,no need to count 1bits
		phantom |= scan_line;
		if (tmp)
		{
			//count 1bits in tmp
			tmp = (tmp & 0x55) + ((tmp >> 1) & 0x55);
			tmp = (tmp & 0x33) + ((tmp >> 2) & 0x33);
			tmp = (tmp & 0x0F) + ((tmp >> 4) & 0x0F);

			if (tmp > 1)
			{
				return 1;
			}
		}
	}
#else
	for (int i = 0; i < TOTAL_COL; i++)
	{
		for (int j = (i+1); j < TOTAL_COL; j++)
		{
			if (((scan_buf[i] & BIT(31)) || (scan_buf[j] & BIT(31)))&& (scan_buf[i] & scan_buf[j] & (~ BIT(31))))
			{
				return 1;
			}
		}
	}
#endif

	return 0;
}

/**
 * @brief	matrix key scan
 * @param	none
 * @return	none
 * @note 	key scan result, 0:no key, 1:have new key
 */
_attribute_ram_code_ u8 matrix_scan()
{
	u8 has_report_f = 0;

	has_report_f = key_scan(); //get key scan result

#if 0
	if (has_report_f)
	{
		if (check_ghost())
		{
			printf("ghost\n");
			has_report_f = 0;
		}
	}
#endif

    return has_report_f;
}

