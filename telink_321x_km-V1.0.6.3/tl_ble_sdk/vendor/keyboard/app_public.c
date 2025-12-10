/********************************************************************************************************
 * @file     Public.c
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


_attribute_data_retention_user u32 power_on_tick = 0;
_attribute_data_retention_user u8 device_name_len = 0;
_attribute_data_retention_user u8 connect_ok = 0;
_attribute_data_retention_user u8 combination_flag = 0;

_attribute_data_retention_user custom_cfg_t user_cfg;
_attribute_data_retention_user u8 fun_mode = RF_1M_BLE_MODE;
_attribute_data_retention_user FLASH_DEV_INFO flash_dev_info;
u8 ble_status;


_attribute_data_retention_user u8 suspend_wake_up_enable = 1;
_attribute_data_retention_user u8 deep_flag = POWER_ON_ANA;
_attribute_data_retention_user u8 pair_flag = 0;
_attribute_data_retention_user u8 mode_change_flag = 0;
_attribute_data_retention_user u8 device_switch_flag = 0;

_attribute_data_retention_user u32 loop_cnt;
_attribute_data_retention_user u32 idle_tick;
_attribute_data_retention_user u32 idle_count;
_attribute_data_retention_user u32 adv_begin_tick;
_attribute_data_retention_user u32 adv_count = 0;

u8 keyboard_buf[BUF_SIZE_KEYBOARD] = {0};
_attribute_data_retention_user u8 keyboard_buf_last[BUF_SIZE_KEYBOARD];
_attribute_data_retention_user u8 has_new_report;
//_attribute_data_retention_user u8 has_new_key_event = 0;
_attribute_data_retention_user  u8 active_disconnect_reason=0;

keyboard_data_t key_buf;

u8 usb_device_status;
u8  last_usb_connected_flag=0;
u8 	now_usb_connected_flag=0;
u8 last_vbus_exist_flag=0;
u8 now_vbus_exist_flag=0;

int dev_info_idx;
int vbus_status = 0;
u32 main_loop_tick = 0;



/**
 * @brief	Reads data of a specified length from a specified address
 * @param	s_addr is specified address
 * @param	d_addr is the address where the read data is stored
 * @param	len is specified length
 * @return	Offset of the location of the current storage area
 */
int flash_info_load(u32 s_addr, u8 *d_addr,  int len)
{
    int idx;
    u32 buf;

    /* Polling the storage area, U32_MAX indicates that the storage area is not in use */
    for (idx = 0; idx < (4096 - len); idx += len)
    {
        flash_read_page((u32)(s_addr + idx), 4, (u8 *)(&buf));
        if (buf == U32_MAX)
        {
            break;
        }
    }

    /* idx = (idx-len), indicates the offset location of the last used storage address.
	 * if the idx < 0, the flash does not store data and returns it directly */
    idx -= len;
    if (idx < 0) // no binding
    {
        return idx;
    }

    /* Read stored data*/
    flash_read_page((u32)(s_addr + idx), len, d_addr);

    /* If the data location offset exceeds 3200, save the data from the beginning */
    if (idx > 3200)
    {  //when idx > 3200, erase flash and storage from begin
        flash_erase_sector((u32)s_addr);

        sleep_us(10);

        flash_write_page((u32)s_addr, len, d_addr);
		
        idx = 0;
    }

    return idx;
}

/**
 * @brief	Store data in flash
 * @param	addr: storage start flash address
 * @param	len: storage length
 * @param	buf: storage data
 * @return	none
 * @note 	Write eight bytes each time to prevent the write operation from taking too long and causing an interrupt failure
 */
void flash_write_page_user(unsigned long addr, unsigned long len, unsigned char *buf)
{
    u16 write_cnt = len / 8;
    u8 last_write_len = len % 8;

    for (int i = 0; i < write_cnt; i++) {
        flash_write_page((addr + 8 * i), 8, (buf + 8 * i));
        sleep_us(20);
    }

    if (last_write_len > 0)
        flash_write_page((addr + 8 * write_cnt), last_write_len, (buf + 8 * write_cnt));
}

#define SAVE_SUCCESS			0
#define SAVE_FAILED 			-1

/**
 * @brief	Save data to flash
 * @param	addr: first address of storage block
 * @param	len: storage length
 * @param	buf: storage data
 * @param	offset: offset of the location of the current data area
 * @return	save result
 */
int save_data_to_flash(unsigned long addr, unsigned long len, unsigned char *buf,int *offset)
{
	u8 tmp_buf[len];
	int tmp_offset = 0; //offset of save address


	if (*offset > (4096-2*len))
	{ //The storable block area is exceeded
		flash_erase_sector(addr); //Erase the block area for re-storage
	}
	else
	{
		tmp_offset = *offset+len;
	}
	
	for (u8 i=0; i<2; i++)
	{ //retry 2 times
		flash_write_page_user(addr+tmp_offset, len, buf);
		flash_read_page(addr+tmp_offset, len, tmp_buf);
		
		if (memcmp(tmp_buf, buf, len)==0)
		{
			//write success, return success
			*offset = tmp_offset;
			return SAVE_SUCCESS;
		}
		else
		{
			//write fail, Erase storage area for retry again
			flash_erase_sector(addr);
			tmp_offset = 0;
		}
	}

	return SAVE_FAILED; //save fail
}

/**
 * @brief	save device information to flash
 * @param	none
 * @return	none
 */
void save_dev_info_flash()
{
	#if BATT_CHECK_ENABLE
		extern void user_battery_power_check();
	if(gpio_read(PIN_USB_INSERT)==0)
	{
        user_battery_power_check();
	}
    #endif
	
	if (save_data_to_flash(flash_sector_2p4_inf, sizeof(FLASH_DEV_INFO), (u8 *)&flash_dev_info.dongle_id, &dev_info_idx) == SAVE_SUCCESS)
	{
		tlkapi_printf(APP_LOG_EN,"---save success.\r\n");
	}
	else
	{
		tlkapi_printf(APP_LOG_EN,"---save failed\r\n");
	}
}


void user_config_default_init(void)
{
    if (user_cfg.dev_mac == U32_MAX) //no mac
	{
        //generateRandomNum(4, (u8 *) &user_cfg.dev_mac); //get rand dev mac
       // flash_write_page(flash_sector_mac_address, 4, (u8 *)&user_cfg.dev_mac); //write mac to mac addr
	}

    if (user_cfg.paring_tx_power == U8_MAX) // no set pair tx power
	{
        user_cfg.paring_tx_power = DEFAULT_PAIR_TX_POWER; //defualt pair tx power
	}

    if (user_cfg.tx_power == U8_MAX) // no set tx power
	{
        user_cfg.tx_power = DEFAULT_NORMAL_TX_POWER; //defualt tx power
	}

    if (user_cfg.emi_tx_power == U8_MAX)//no set emi
	{
        user_cfg.emi_tx_power = DEFAULT_EMI_TX_POWER;//emi tx power defualt
	}

#if BATT_CHECK_ENABLE
    /* The GPIO ADC is equipped with an external 1/2 divider resistor
     * So the sampling value corresponds to 1/2 of the voltage value */
    #if(0)
    if (user_cfg.bat_type == U8_MAX)  {
        //single dry battery
        alarm_vol_mv = 550; //1.1V
        min_vol_mv = 500; //1.0V
        max_vol_mv = 750; //1.5V
    } else if (user_cfg.bat_type == 0x01) {
        //double dry battery
        alarm_vol_mv = 1100; //2.2V
        min_vol_mv = 1000; //2.0V
        max_vol_mv = 1500; //3.0V
    } else if (user_cfg.bat_type == 0x02) {
        //li battery
        alarm_vol_mv = 1900; //3.8V
        min_vol_mv = 1850; //3.7V
        max_vol_mv = 2050; //4.1V
    }
	#endif
	 alarm_vol_mv = 2475;//3/4 *3300mv
     max_vol_mv = 3000;//3/4 * 4
     min_vol_mv = 2250;//3/4*3

#endif

}


/**
 * @brief	Initialize user configuration parameters
 * @param	none
 * @return	none
 * @note	Read user configuration information from CFG_ADR_MAC, if user configuration information is not burned, the default value is used
 */
void user_config(void)
{
	/* Read user configuration information from CFG_ADR_MAC */
	flash_read_page(flash_sector_mac_address, sizeof(custom_cfg_t), (u8*)&user_cfg.dev_mac);

    user_config_default_init();
	user_get_device_name();
}

/**
 * @brief       This function write data to ana0
 * @param[in]   buf	- 1 byte data
 * @return      
 * @note        
 */
void write_deep_ana1(u8 buf)
{
    deep_flag = buf;
    analog_write(USED_DEEP_ANA_REG, buf);
}


/**
 * @brief       This function use for reboot chip
 * @param[in]   reason	- reboot reason
 * @return      
 * @note        
 */
void user_reboot(u8 reason)
{
    write_deep_ana1(reason);
    start_reboot();
}


/**
 * @brief	ble_start_pair
 * @param	none
 * @return	none
 */
void ble_start_pair()
{
	tlkapi_printf(APP_LOG_EN, "---ble_start_pair.\r\n");
	
	set_pair_flag(); //set pair flag, when reboot finish will read back the flag and enter pair mode
	
	if (connect_ok)
	{
		//when BLE connecting, disconnect first and set disconnect reason = pair reboot
		active_disconnect_reason = BLE_PAIR_REBOOT_ANA;
	}
	else
	{
		//no connect, direct reboot
	#if REBOOT_WHEN_SWITCH_MODE_AND_CHANNEL_ENABLE
		user_reboot(BLE_PAIR_REBOOT_ANA);
	#else
		write_deep_ana1(BLE_PAIR_REBOOT_ANA); //write reason to analog register
		ble_status = POWER_ON_STATUS; //Wait for connection
	#endif
	}
}

/**
 * @brief	pair key check
 * @param	check_ms
 * @return	none
 */
void pair_key_check(u16 check_ms)
{
	static u32 key_press_hold_tick = 0;

	if ((pair_flag == 0) && (key_buf.special_key_press_f == COMB_BTN_PAIR)) //if pair_flag == 0 and pair key press
	{
		//my_fifo_reset(&fifo_km); //clear fifo

		if (clock_time_exceed(key_press_hold_tick, check_ms*1000)) //press time enough
		{
			power_on_tick = 0;
			
			if (fun_mode == RF_1M_BLE_MODE) 
			{
	    		ble_start_pair(); //call ble_start_pair();
	        } 
			else if(fun_mode == RF_2M_2P4G_MODE)
	        {
	            d24_start_pair(); //call d24_start_pair();
	        }
		}
	}
	else
	{
		key_press_hold_tick = clock_time();  //clear press count
	}
}


#if MUTI_DEVICE_SWITCH_DEBUG
/**
 * @brief	BLE channel switch key check
 * @param	check_ms
 * @return	none
 * @note	Just BLE mode can switch muti_channel
 */
void muti_device_change(u16 check_ms)
{
	static u32 key_press_hold_tick = 0;
	static u32 key_release_hold_tick = 0;

	if (fun_mode != RF_1M_BLE_MODE)
	{
		device_switch_flag = 0;
		key_press_hold_tick = clock_time(); //clear press count
	}
	else
	{
		if ((key_buf.special_key_press_f == COMB_BTN_CHANNEL1_SWITCH)|| \
	        (key_buf.special_key_press_f == COMB_BTN_CHANNEL2_SWITCH)|| \
	        (key_buf.special_key_press_f == COMB_BTN_CHANNEL3_SWITCH)|| \
	        (key_buf.special_key_press_f == COMB_BTN_CHANNEL4_SWITCH))
		{ //key press
			if (device_switch_flag == 0)
			{
				if (clock_time_exceed(key_press_hold_tick,check_ms*1000)) //press time enough
				{
					device_switch_flag = 1;

					if (fun_mode == RF_1M_BLE_MODE)
					{
						if ((key_buf.special_key_press_f == COMB_BTN_CHANNEL1_SWITCH) && flash_dev_info.mast_id != 0)
			                flash_dev_info.mast_id = 0;
			            else if ((key_buf.special_key_press_f == COMB_BTN_CHANNEL2_SWITCH) && flash_dev_info.mast_id != 1)
			                flash_dev_info.mast_id = 1;
			            else if ((key_buf.special_key_press_f == COMB_BTN_CHANNEL3_SWITCH) && flash_dev_info.mast_id != 2)
			                flash_dev_info.mast_id = 2;
			            else if ((key_buf.special_key_press_f == COMB_BTN_CHANNEL4_SWITCH) && flash_dev_info.mast_id != 3)
			                flash_dev_info.mast_id = 3;

					#if BLT_APP_LED_ENABLE
				        mult_dev_led_set(flash_dev_info.mast_id + 1); //LED indicate
					#endif

				        if (connect_ok)
				        { //when BLE connecting, disconnect first and set disconnect reason = switch muti_channel
				           active_disconnect_reason = MUTI_DEVICE_REBOOT_ANA;
				        }
				        else
				        { //no connect, direct reboot
							clear_pair_flag();
							save_dev_info_flash();
						#if REBOOT_WHEN_SWITCH_MODE_AND_CHANNEL_ENABLE
							user_reboot(MUTI_DEVICE_REBOOT_ANA);
						#else
							write_deep_ana1(MUTI_DEVICE_REBOOT_ANA); //write reason to analog register
							ble_status = POWER_ON_STATUS; //Wait for connection
						#endif
				        }
					}
				}
			}

			key_release_hold_tick = clock_time(); //clear release count
		}
		else
		{ //key release
			if (device_switch_flag)
			{
				if (key_release_hold_tick == 0)
				{
					key_release_hold_tick = clock_time();
				}
				else if (clock_time_exceed(key_release_hold_tick, 100*1000)) //release time enough
				{
					device_switch_flag = 0;
				}
			}

			key_press_hold_tick = clock_time(); //clear press count
		}
	}
}
#endif


void switch_to_ble_mode(u8 mast_id)
{
    flash_dev_info.mode = RF_1M_BLE_MODE;

    if (fun_mode == RF_1M_BLE_MODE) {
        if (flash_dev_info.mast_id != mast_id) {
            flash_dev_info.mast_id = mast_id;
            clear_pair_flag();//clear pair flag

            save_dev_info_flash();
            if (connect_ok)//con
            {
                active_disconnect_reason = MUTI_DEVICE_REBOOT_ANA;//active discon
            }
            else
            {
                user_reboot(MUTI_DEVICE_REBOOT_ANA);
            }
        }

    } else {
            connect_ok = 0;
            flash_dev_info.mast_id = mast_id;
            clear_pair_flag();
            save_dev_info_flash();
    }

    my_fifo_reset(&fifo_km);
    led_hw_init();
}


void switch_to_2p4g_mode(void)
{
    flash_dev_info.mode = RF_2M_2P4G_MODE;
    clear_pair_flag();//clear pair flag

    if (fun_mode == RF_1M_BLE_MODE) {
        save_dev_info_flash();

        if (connect_ok)//con ok
        {
            active_disconnect_reason = MODE_CHANGE_TO_2P4G;//act discon
        }
        else
        {
            user_reboot(MODE_CHANGE_TO_2P4G);
        }
    } else if (fun_mode == USB_MODE){
            save_dev_info_flash();
            user_reboot(MODE_CHANGE_TO_2P4G);
    }

    my_fifo_reset(&fifo_km);
    led_hw_init();
}

void switch_to_usb_mode(void)
{
    flash_dev_info.mode = USB_MODE;

    if (fun_mode == RF_1M_BLE_MODE) {
        save_dev_info_flash();
        if (connect_ok)//con
        {
            active_disconnect_reason = MODE_CHANGE_TO_USB;//active discon
        }
        else
        {
            user_reboot(MODE_CHANGE_TO_USB);
        }
    } else {
            save_dev_info_flash();
            user_reboot(MODE_CHANGE_TO_USB);
    }
    led_hw_init();
}




/**
 * @brief       This function check mode
 * @return      
 * @note        
 */
void change_mode_by_comb_key(void)
{
        static u32 key_press_hold_tick = 0;
        static u32 key_release_hold_tick = 0;

        if((key_buf.special_key_press_f == (FN_PRESS|T_DUNHAO_PRESS)) ||\
            (key_buf.special_key_press_f == (FN_PRESS|T_KB_1_PRESS)) ||\
            (key_buf.special_key_press_f == (FN_PRESS|T_KB_2_PRESS)) ||\
            (key_buf.special_key_press_f == (FN_PRESS|T_KB_3_PRESS)) ||\
            (key_buf.special_key_press_f == (FN_PRESS|T_KB_4_PRESS)) ||\
            (key_buf.special_key_press_f == (FN_PRESS|T_KB_5_PRESS)))

		{ //key press
			if (device_switch_flag == 0)
			{
				//if (fun_mode == RF_1M_BLE_MODE) my_fifo_reset(&fifo_km); //clear fifo

				if (clock_time_exceed(key_press_hold_tick, 200*1000)) //press time enough
				{
					device_switch_flag = 1;
                    combination_flag = 1;//combination
                    if(key_buf.special_key_press_f == (FN_PRESS|T_DUNHAO_PRESS))//Fn + ~
                    {
                        //switch to 2.4G mode
                        tlkapi_printf(APP_LOG_EN,"switch_to_2p4g_mode\r\n");
                        switch_to_2p4g_mode();
                    } else if (key_buf.special_key_press_f == (FN_PRESS|T_KB_1_PRESS)) {
                        //switch to ble 1
                        tlkapi_printf(APP_LOG_EN,"switch_to_ble_mode 0\r\n");
                        switch_to_ble_mode(0);
                    } else if (key_buf.special_key_press_f == (FN_PRESS|T_KB_2_PRESS)) {
                        //switch to ble 2
                        tlkapi_printf(APP_LOG_EN,"switch_to_ble_mode 1\r\n");
                        switch_to_ble_mode(1);
                    } else if (key_buf.special_key_press_f == (FN_PRESS|T_KB_3_PRESS)) {
                        //switch to ble 3
                        tlkapi_printf(APP_LOG_EN,"switch_to_ble_mode 2\r\n");
                        switch_to_ble_mode(2);
                    } else if (key_buf.special_key_press_f == (FN_PRESS|T_KB_4_PRESS)) {
                        //switch to ble 4
                        tlkapi_printf(APP_LOG_EN,"switch_to_ble_mode 3\r\n");
                        switch_to_ble_mode(3);
                    } else if (key_buf.special_key_press_f == (FN_PRESS|T_KB_5_PRESS)) {
                        //switch to usb
                        tlkapi_printf(APP_LOG_EN,"switch_to usb mode\r\n");
                        switch_to_usb_mode();
                    }
				}
			}
			key_release_hold_tick = clock_time(); //clear release count
		}
		else
		{ //key release
			if (device_switch_flag)
			{
				if (key_release_hold_tick == 0)
				{
					key_release_hold_tick = clock_time();
				}
				else if (clock_time_exceed(key_release_hold_tick, 100*1000)) //release time enough
				{
					device_switch_flag = 0;
				}
			}
			key_press_hold_tick = clock_time(); //clear press count
		}
}

/**
 * @brief	Key detection and processing
 * @param	none
 * @return	none
 */
void user_button_check_proc(void)
{
	/********** check button during main_loop ***********/
#if(CHARGE_CAN_USE_EN)
if(usb_connect_ok==0)
#endif
{
	pair_key_check(KEY_PRESS_HOLD_CHECK_TIME3); //ESC+W, press 3s to enter

#if MUTI_DEVICE_SWITCH_DEBUG
	muti_device_change(KEY_PRESS_HOLD_CHECK_TIME3); //ESC+KB1/2/3/4, press 3s to enter
#endif
    //change_mode_by_comb_key();
    #if(CHARGE_CAN_USE_EN)
	d24g_ble_mode_change_check(80);
	//vbus_check();
	#else
	mode_change_check_in_loop();
	#endif
}

	if (power_on_tick && (!clock_time_exceed(power_on_tick, (KEY_PRESS_HOLD_CHECK_TIME3 + 200) * 1000)))
	{ /********** check button during power-on ***********/

	#if EMI_TEST_FUN_ENABLE
		emi_key_check(KEY_PRESS_HOLD_CHECK_TIME3); //ESC+E, press 3s to enter
	#endif

        if(fun_mode == RF_2M_2P4G_MODE)
        {
            ota_key_check(KEY_PRESS_HOLD_CHECK_TIME2); //Ctrl+ F1
        }
	}
	else
	{ /********** check button after power-on is complete***********/
		power_on_tick = 0; //clear power on tick

	#if (ENTER_PAIR_WHEN_NEVER_PAIRED_ENABLE == 0)
		/*  when a unpaired device is powered on, enters deep sleep */
		if ((fun_mode == RF_2M_2P4G_MODE) && (pair_flag == 0) && (dongle_id == 0) && (device_led.repeatCount == 0) && (device_led.isOn == 0))
		{
			enter_deep(DEEP_SLEEP_ANA);
		}
	#endif
	}
}


#if CONSUMER_FUN_ENABLE
#if CONSUMER_REPORT_BYTE
u8 consumer_buf;
u8 consumer_buf_last;

const u16 consumer_list[]={
    0x221,		//0xa3 C_WWW_SEARCH		
    0x223,		//0xa4 C_WWW_HOME
    0x224,		//0xa5 C_WWW_BACKWARD
    0x225,		//0xa6 C_WWW_FORWARD
    0x226,		//0xa7 C_WWW_STOP
    0x227,		//0xa8 C_WWW_REFRESH
    0x22A,		//0xa9 C_MY_FAVORITE
    0x183,		//0xaa C_MEDIA_SELECT
    	
    0x18A,		//0xab C_EMAIL
    0x192,		//0xac C_CALCULATOR
    0x194,		//0xad C_MY_COMPUTER
    0xB5,		//0xae C_NEXT_TRACK
    0xB6,		//0xaf C_PRE_TRACK
    0xB7,		//0xb0 C_STOP
    0xCD,		//0xb1 C_PLAY_PAUSE
    0xE2,		//0xb2 C_MUTE	
    	
    0xE9,		//0xb3 C_VOL_INC
    0xEA,		//0xb4 C_VOL_DEC	
    0x00,		//0xb5 telink
    0x22D,		//0xb6 USAGE ZOOM IN
    0x22E,		//0xb7 USAGE ZOOM OUT
    0x236,		//0xb8 USAGE PAN LEFT
    0x237,		//0xb9 USAGE PAN RIGHT
    0x30B,		//0xba C_BRIGHT_INC
    	
    0x30A,		//0xbb	C_BRIGHT_DEC
    0xB8,		//0Xbc	c_rject
    0x30,		//0Xbd	C_POWER 		
    0x19E,		//0Xbe	C_TERMINAL_LOCK 
};
#else
	u32 consumer_buf;
	u32 consumer_buf_last;
#endif

#if SYSTEM_KEY_FUN_ENABLE
    u8 system_buf;
    u8 system_buf_last;
#endif
#endif

/**
 * @brief	GPIO wake up from suspend set
 * @param	enable 0:disable wake up , 1:enable wake up
 * @return	none
 */
void btn_set_wakeup_level_suspend(u8 enable)
{

	for (int i=0; i < TOTAL_ROW; i++)
	{
		if (gpio_read(row_pins[i]))
		{
			cpu_set_gpio_wakeup(row_pins[i], 0, enable);
		}
		else
		{
			cpu_set_gpio_wakeup(row_pins[i], 1, enable);
		}
	}
	if(gpio_read(PIN_MODE_SWITCH))
	{
		cpu_set_gpio_wakeup(PIN_MODE_SWITCH,0,enable);
	}
	else
	{
		cpu_set_gpio_wakeup(PIN_MODE_SWITCH,1,enable);
	}
}

/**
 * @brief	GPIO wake up from deep sleep set
 * @param	en 0:disable wake up , 1:enable wake up
 * @return	none
 */
void set_deepsleep_wakeup_level(u8 en)
{
	//Diable col out low
	for (int i=0; i < TOTAL_COL; i++)
	{
		gpio_set_output_en(col_pins[i], 0);
		gpio_setup_up_down_resistor(col_pins[i],PM_PIN_PULLDOWN_100K);
	}

	//Disable row wakeup
	for (int i=0; i <TOTAL_ROW; i++)
	{
		gpio_setup_up_down_resistor(row_pins[i],PM_PIN_PULLUP_10K);
		cpu_set_gpio_wakeup(row_pins[i], 0, 0);
	}
	
	sleep_ms(2);

	//Enable col wakeup
	for (int i=0; i < TOTAL_COL; i++)
	{
		if (gpio_read(col_pins[i]))
		{
			cpu_set_gpio_wakeup(col_pins[i], 0, en); //pad wakeup deep
		}
		else
		{
			cpu_set_gpio_wakeup(col_pins[i], 1, en);
		}
	}
	if(gpio_read(PIN_MODE_SWITCH))
	{
		cpu_set_gpio_wakeup(PIN_MODE_SWITCH,0,en);
	}
	else
	{
		cpu_set_gpio_wakeup(PIN_MODE_SWITCH,1,en);
	}
}

/**
 * @brief	initial matrix key and LED
 * @param	none
 * @return	none
 */
void hw_init()
{
	matrix_init();

#if BLT_APP_LED_ENABLE
    led_hw_init();
#endif
}


/**
 * @brief	push KM_data to FIFO
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void push_report_fifo(void)
{
    TX_PACKET kb_dat;

#if CONSUMER_FUN_ENABLE
	if (has_new_report & HAS_CONSUMER_REPORT)
	{ //consumer data
	    kb_dat.type = HAS_CONSUMER_REPORT;
        kb_dat.len = BUF_SIZE_CONSUMER;
        kb_dat.buf[0] = consumer_buf;

        if (!my_fifo_push(&fifo_km, (u8*)(&kb_dat), sizeof(TX_PACKET)))
        { //push success
            has_new_report &= ~HAS_CONSUMER_REPORT;
        }      
	}
#endif

#if KEYBOARD_FUN_ENABLE
	if (has_new_report & HAS_KEYBOARD_REPORT)
	{ //normal data
		kb_dat.type = HAS_KEYBOARD_REPORT;
        kb_dat.len = BUF_SIZE_KEYBOARD;
        memcpy(&kb_dat.buf[0], keyboard_buf, BUF_SIZE_KEYBOARD);
        
		if (!my_fifo_push(&fifo_km, (u8*)(&kb_dat), sizeof(TX_PACKET)))
		{ //push success
			has_new_report &= ~HAS_KEYBOARD_REPORT;
		}
	}
#endif

#if SYSTEM_KEY_FUN_ENABLE
    if (has_new_report & HAS_SYSYTEM_REPORT)
	{ //system data
        kb_dat.type = HAS_SYSYTEM_REPORT;
        kb_dat.len = 1;
        kb_dat.buf[0] = system_buf;

        if (!my_fifo_push(&fifo_km, (u8*)(&kb_dat), sizeof(TX_PACKET)))
		{ //push success
			has_new_report &= ~HAS_SYSYTEM_REPORT;
		}
	}
#endif
}


_attribute_ram_code_ ble_sts_t	app_km_notify_data_to_host  (u16 connHandle, u16 attHandle, u8 *p, int len)
{

#if HID_MOUSE_ATT_ENABLE
	if (attHandle==HID_MOUSE_REPORT_INPUT_DP_H)
	{
		if(ccc_flag&MOUSE_REPORT_CCC_EN)
		{
			return blc_gatt_pushHandleValueNotify(connHandle, attHandle, p, len);		
		}
	}
#endif
#if HID_KEYBOARD_ATT_ENABLE
	if (attHandle==HID_NORMAL_KB_REPORT_INPUT_DP_H)
	{
		if(ccc_flag&KB_NORMAL_KEY_CCC_EN)
		{
			return blc_gatt_pushHandleValueNotify(connHandle, attHandle, p, len);		
		}
	}
	else if (attHandle==HID_CONSUME_REPORT_INPUT_DP_H)
	{
		if(ccc_flag&KB_CONSUME_KEY_CCC_EN)
		{
			return blc_gatt_pushHandleValueNotify(connHandle, attHandle, p, len);		
		}
	}
#endif
	return BLE_SUCCESS;
}

/**
 * @brief	data notify process
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void ble_notify_data_proc(void)
{
    u8 ret = 0;
    u8 txFifoNumber = blc_ll_getTxFifoNumber(conn_dev_list[0].conn_handle);

	if (my_fifo_get(&fifo_km) != 0)
	{
		TX_PACKET *p = (TX_PACKET*) my_fifo_get(&fifo_km); //get FIFO address

		if (combination_flag || active_disconnect_reason)
		{
			memset(p->buf, 0, p->len); //clear data
		}

		if (p->type == HAS_CONSUMER_REPORT)
		{ //data's type is consumer
		#if CONSUMER_REPORT_BYTE
			u16 temp = 0;
			/* get consumer value */
			if (p->buf[0] != 0)
			{
				temp = consumer_list[p->buf[0] - C_INDEX_START];
			}
			else
			{
				temp = 0;
			}

			if (txFifoNumber < (ACL_PERIPHR_TX_FIFO_NUM - 2)) //FIFO not full
			{ //notify consumer data
                u8 status = app_km_notify_data_to_host  (conn_dev_list[0].conn_handle, HID_CONSUME_REPORT_INPUT_DP_H, (u8*)&temp, 2);
				if (status == BLE_SUCCESS)
				{
					my_fifo_pop(&fifo_km);
					ret = 1;
				}
				else
				{
					tlkapi_printf(APP_LOG_EN, "notify_fail_reason=%x\r\n", status);
				}
			}
		#else
			if (txFifoNumber < (ACL_PERIPHR_TX_FIFO_NUM - 2))
			{
                u8 status = app_km_notify_data_to_host  (conn_dev_list[0].conn_handle, HID_CONSUME_REPORT_INPUT_DP_H, (u8*)&temp, 2);
				if (status == BLE_SUCCESS), 
				{
					my_fifo_pop(&fifo_km);
					ret = 1;
				}
				else
				{
					tlkapi_printf(APP_LOG_EN, "notify_fail_reason=%x\r\n", status);
				}
			}
		#endif
		}
		else if (p->type == HAS_KEYBOARD_REPORT)
		{ //data's type is normal(keyboard)
			if (txFifoNumber < (ACL_PERIPHR_TX_FIFO_NUM - 2)) //FIFO not full
			{ //notify normal data
                //tlkapi_send_str_data ("kb data:", p->buf, p->len);

                u8 status = app_km_notify_data_to_host  (conn_dev_list[0].conn_handle, HID_NORMAL_KB_REPORT_INPUT_DP_H, p->buf, p->len);
                if (status == BLE_SUCCESS)
				{
					my_fifo_pop(&fifo_km);
					ret=1;
				}
				else
				{
                    tlkapi_send_str_data ("notify_fail_reason", &status, 1);
				}
			}
		}
		else if (p->type == HAS_SYSYTEM_REPORT)
		{ //data's type is system
			/* get system value */
			u8 temp = 1<<(p->buf[0] - S_SLEEP);

			if (txFifoNumber < (ACL_PERIPHR_TX_FIFO_NUM - 2)) //FIFO not full
			{
				if (blc_gatt_pushHandleValueNotify(conn_dev_list[0].conn_handle, HID_NORMAL_KB_SYSTEM_INPUT_DP_H, (u8*)&temp, 1) == BLE_SUCCESS)
				{
					my_fifo_pop(&fifo_km);
					ret = 1;
				}
			}
		}
		else
		{ //else type
			my_fifo_pop(&fifo_km);
			ret=1;
		}
	}
	else if (active_disconnect_reason)
	{ //active_disconnect_reason > 0, means need disconnect with host
		u8 buf[8] = {0,0,0,0,0,0,0,0};
	#if CONSUMER_REPORT_BYTE
		u8 consume_bytes = 1;
	#else
		u8 consume_bytes = 2;
	#endif
		blc_gatt_pushHandleValueNotify(conn_dev_list[0].conn_handle, HID_NORMAL_KB_REPORT_INPUT_DP_H, buf, 8);
		blc_gatt_pushHandleValueNotify(conn_dev_list[0].conn_handle, HID_CONSUME_REPORT_INPUT_DP_H, buf, consume_bytes);
		blc_gatt_pushHandleValueNotify(conn_dev_list[0].conn_handle, HID_NORMAL_KB_SYSTEM_INPUT_DP_H, buf, 1);
		blc_ll_disconnect(conn_dev_list[0].conn_handle, HCI_ERR_REMOTE_USER_TERM_CONN);
    }
#if BATT_CHECK_ENABLE
	else if (need_batt_data_notify)
	{ //battery need notify
		if (ccc_flag & BATTERY_LEVEL_CCC_EN)
		{
				u8 status = blc_gatt_pushHandleValueNotify(conn_dev_list[0].conn_handle, BATT_LEVEL_INPUT_DP_H, my_batVal, 1);
				if (status == BLE_SUCCESS)
				{
				   tlkapi_printf(APP_LOG_EN, "notify battery %d\n",my_batVal[0]);
					need_batt_data_notify = 0;
				}
			
		}
	}
#endif
}

/**
 * @brief	get matrix key value
 * @param	none
 * @return	none
 */
_attribute_ram_code_ u8 get_data_report()
{
	u8 has_new_key_event = 0;
	combination_flag = 0;

    has_new_key_event |= matrix_scan();	//matrix key scan

    if (has_new_key_event)
    { //have new key
    #if(CHARGE_CAN_USE_EN)
	    if(fun_mode == RF_1M_BLE_MODE||usb_connect_ok)
	#else
        if (fun_mode == RF_1M_BLE_MODE|| fun_mode == USB_MODE) 
	#endif
		{
        	/* clear key value */
		#if KEYBOARD_FUN_ENABLE
            memset(keyboard_buf, 0, BUF_SIZE_KEYBOARD);
		#endif
		#if CONSUMER_FUN_ENABLE
            consumer_buf = 0;
		#endif
		#if SYSTEM_KEY_FUN_ENABLE
            system_buf = 0;
		#endif

            /* get key value */
            key_data_handle();
        }
        else
        {
        	/* clear key value */
    		memset(keyboard_buf, 0, sizeof(keyboard_buf));
    		/* get key value */
    		memcpy(keyboard_buf, &key_buf.keycode[0], sizeof(keyboard_buf) - 2);
        }
    }
#if(CHARGE_CAN_USE_EN)
    if((connect_ok && (ble_status == T5S_CONNECTED_STATUS))||usb_connect_ok)
#else
	if ((connect_ok && (ble_status == T5S_CONNECTED_STATUS))|| (fun_mode == USB_MODE))
#endif
	{
    	push_report_fifo(); //push KM_data to FIFO
	}

	return has_new_key_event;
}

/**
 * @brief	modify key code value
 * @param	key_code
 * @return	modify result, 0:failed, 1:success
 */
_attribute_ram_code_ u8 proc_hotkey(u8 key_code)
{
#if KEYBOARD_FUN_ENABLE
	 if ((key_code >= 0xe0) && (key_code < 0xe8))
	 { //control code
		 keyboard_buf[0] |= (1<<(key_code-0xe0));
		 return 1;
	 } 
#endif

#if CONSUMER_FUN_ENABLE
    #if CONSUMER_REPORT_BYTE
		if ((key_code >= C_INDEX_START) && (key_code <= C_INDEX_END))
		{ //consumer code
			consumer_buf = key_code;
			return 1;
		}
    #else
		if ((key_code >= C_INDEX_START) && (key_code <= C_INDEX_END))
		{
			u8 index = key_code - C_INDEX_START;
			consumer_buf |= (1<<index);
			return 1;
		}
    #endif
#endif

#if SYSTEM_KEY_FUN_ENABLE
    if ((key_code >= S_SLEEP) && (key_code <= S_WAKEUP))
    { //system code
        system_buf = key_code;
        return 1;
    }
#endif

    if (key_code > 0x9f)
    { //unknown code
        return 1;
    }

    return 0; //normal code
}

/**
 * @brief	save key code process
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void key_data_handle(void)
{
	u8 i;
	u8 normal_cnt = 2;

	for (i=0; i<key_buf.cnt; i++)
	{
		if (proc_hotkey(key_buf.keycode[i]) == 0)
		{ //normal code
		#if KEYBOARD_FUN_ENABLE
			keyboard_buf[normal_cnt++] = key_buf.keycode[i];
		#endif
		}
	}

#if KEYBOARD_FUN_ENABLE
	for (i=0; i<BUF_SIZE_KEYBOARD; i++)
	{
		if (keyboard_buf_last[i] != keyboard_buf[i])
		{ //normal code is new
			keyboard_buf_last[i] = keyboard_buf[i];
			has_new_report |= HAS_KEYBOARD_REPORT;
		}
	}
#endif

#if CONSUMER_FUN_ENABLE
	if (consumer_buf_last != consumer_buf)
	{ //consumer code is new
		consumer_buf_last = consumer_buf;
		has_new_report |= HAS_CONSUMER_REPORT;
	}
#endif

#if SYSTEM_KEY_FUN_ENABLE
	if (system_buf_last != system_buf)
	{//system code is new
		system_buf_last = system_buf;
		has_new_report |= HAS_SYSYTEM_REPORT;
	}
#endif
}

/**
 * @brief	set special key flag
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void set_special_key_flag(u8 key_code)
{
	if (!key_code)  //key_code=0 not save
		return;
	
	if (key_code == T_FN)
	{
		key_buf.special_key_press_f |= FN_PRESS;
		return ;
	}
	else if (key_code == KB_Esc)
	{
		key_buf.special_key_press_f |= T_ESC_PRESS;
		return ;
	}
	else if (key_code == KB_Q)
	{
		key_buf.special_key_press_f |= T_Q_PRESS;
		return ;
	}
	else if (key_code == KB_W)
	{
		key_buf.special_key_press_f |= T_W_PRESS;
		return ;
	}
	else if (key_code == KB_E)
	{
		key_buf.special_key_press_f |= T_E_PRESS;
		return ;
	}
	else if (key_code == KB_R)
	{
		key_buf.special_key_press_f |= T_R_PRESS;
		return ;
	}
	else if (key_code == KB_T)
	{
		key_buf.special_key_press_f |= T_T_PRESS;
		return ;
	}
	else if (key_code == KB_Y)
	{
		key_buf.special_key_press_f |= T_Y_PRESS;
		return ;
	}
	else if (key_code == KB_U)
	{
		key_buf.special_key_press_f |= T_U_PRESS;
		return ;
	}
	else if (key_code == KB_I)
	{
		key_buf.special_key_press_f |= T_I_PRESS;
		return ;
	}
	else if (key_code == KB_O)
	{
		key_buf.special_key_press_f |= T_O_PRESS;
		return ;
	}
	else if (key_code == T_bind)
	{
		key_buf.special_key_press_f |= T_BIND_PRESS;
		return ;
	}
	else if (key_code == KB_F1)
	{
		key_buf.special_key_press_f |= T_F1_PRESS;
		return ;
	}
	else if (key_code == KB_Space)
	{
		key_buf.special_key_press_f |= T_SPACE_PRESS;
		return ;
	}
	else if (key_code == KB_1)
	{
		key_buf.special_key_press_f |= T_KB_1_PRESS;
		return ;
	}
	else if (key_code == KB_2)
	{
		key_buf.special_key_press_f |= T_KB_2_PRESS;
		return ;
	}
	else if (key_code == KB_3)
	{
		key_buf.special_key_press_f |= T_KB_3_PRESS;
		return ;
	}
	else if (key_code == KB_4)
	{
		key_buf.special_key_press_f |= T_KB_4_PRESS;
		return ;
	}
	else if (key_code == KB_dunhao)
	{
		key_buf.special_key_press_f |= T_DUNHAO_PRESS;
		return ;
	}

}
 
/**
 * @brief	push key_code to KM_data FIFO
 * @param	key_code
 * @return	none
 */
_attribute_ram_code_ void key_fifo(u8 key_code)
{
	key_buf.cnt ++;

	if (key_buf.cnt > MAX_BTN_CNT)
	{
		return;
	}

	key_buf.keycode[key_buf.cnt-1] = key_code;
}

/**
 * @brief	special key process
 * @param	key_code
 * @return	process result
 */
_attribute_ram_code_ u8 special_key_process(u8 key_code)
{
    if (key_buf.special_key_press_f & FN_PRESS)
    {
        if (key_code == KB_F1)
        {
            key_fifo(S_SLEEP);
            return 1;
        }
        else if (key_code == KB_F2)
        {
            key_fifo(KB_LWin);
            key_fifo(KB_L);
            return 1;
        }
        else if (key_code == KB_F3)
        {
            key_fifo(KB_LWin);
            key_fifo(KB_E);
            return 1;
        }
        else if (key_code == KB_F4)
        {
            key_fifo(KB_LWin);
            key_fifo(KB_P);
            return 1;
        }
        else if (key_code == KB_F5)
        {
            key_fifo(KB_LCtrl);
            key_fifo(KB_LAlt);
            key_fifo(KB_F16);
            return 1;
        }
        else if (key_code == KB_F6)
        {
            key_fifo(KB_LCtrl);
            key_fifo(KB_LAlt);
            key_fifo(KB_F17);
            return 1;
        }
        else if (key_code == KB_F8)
        {
            key_fifo(KB_LWin);
            key_fifo(KB_LShift);
            key_fifo(KB_F21);
            return 1;
        }
        else if (key_code == KB_F9)
        {
            key_fifo(KB_LWin);
            key_fifo(KB_LCtrl);
            key_fifo(KB_F21);
            return 1;
        }
        else if (key_code == KB_F10)
        {
            key_fifo(KB_PrtSc);
            return 1;
        }
    }

    return 0;
}

/**
 * @brief	save key process
 * @param	key_code
 * @return	none
 */
_attribute_ram_code_ void save_key(u8 key_code)
{
    if ((key_code == 0) || (key_code == T_FN) ||(key_code == KB_WIN_LOCK)) //
    	return; //no need save

    /*if (win_lock){
        if ((key_code==KB_LWin)||(key_code==KB_RWin)){
            return;
        }
    }

    if (special_key_process(key_code))
    {
        return;
    }*/

    key_fifo(key_code); //save key_code to KM_data FIFO
}

/**
 * @brief	clear_pair_flag
 * @param	none
 * @return	none
 */
void clear_pair_flag()
{
    tlkapi_printf(APP_LOG_EN, "[PUBLIC] clear_pair_flag");
    pair_flag = 0;
    analog_write(USED_PAIR_ANA_REG, pair_flag);
}


/**
 * @brief	set_pair_flag
 * @param	none
 * @return	none
 */
void set_pair_flag()
{
    pair_flag = 1;
    tlkapi_printf(APP_LOG_EN, "[PUBLIC] set_pair_flag %d", pair_flag);
    analog_write(USED_PAIR_ANA_REG, pair_flag);
}



/**
 * @brief	clear idle count
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void reset_idle_status()
{
	if (pair_flag)
	{
		return;
	}
	idle_count = 0;
	loop_cnt = 0;
	idle_tick = clock_time();
	adv_begin_tick = idle_tick|1;
	adv_count = 0;
}

/**
 * @brief	idle count poll
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void idle_status_poll()
{
    u8 n;

    n = ((u32)(clock_time() - idle_tick)) / SYSTEM_TIMER_TICK_1S;

    idle_tick += n * SYSTEM_TIMER_TICK_1S;

    idle_count += n;
}

/**
 * @brief	ADV count poll
 * @param	none
 * @return	none
 */
_attribute_ram_code_ void adv_count_poll()
{
    u8 n;

    n = ((u32)(clock_time() - adv_begin_tick)) / SYSTEM_TIMER_TICK_1S;

    adv_begin_tick += n * SYSTEM_TIMER_TICK_1S;

    adv_count += n;
}

/**
 * @brief	Enter deep sleep process
 * @param	reason: Enter deep sleep reason
 * @return	none
 */
void enter_deep(void)
{
    tlkapi_printf(APP_LOG_EN,"enter_deep\n");
	
    write_deep_ana1(DEEP_SLEEP_ANA);

	set_deepsleep_wakeup_level(1); //enable key wake up from deep sleep

    clear_pair_flag(); //clear pair flag

    cpu_sleep_wakeup(DEEPSLEEP_MODE, PM_WAKEUP_PAD, 0); //Enter deep sleep
}


#if (IS_SINGLE_GPIO_CHANGE_MODE)
void sing_gpio_mode_poll(void)
{
	_attribute_data_retention_user static u32 tick;

	if (IS_BLE_MODE)
	{
		flash_dev_info.mode = RF_1M_BLE_MODE;
	}
	else
	{
		flash_dev_info.mode = RF_2M_2P4G_MODE;
	}
    if (fun_mode!=flash_dev_info.mode)
    {
        if (clock_time_exceed(tick,300000))
        {
        	user_reboot(BLE_PAIR_REBOOT_ANA);
        }
    }
    else
    {
    	tick = clock_time();
    }
}	
#endif
u8 ble_24g_btn_check()
{
	if(!gpio_read(PIN_MODE_SWITCH))
	{
		//tlkapi_printf(APP_LOG_EN, "mode_btn press\n");
		reset_idle_status();
		return 1;
	}
	else
	{
		return 0;
	}
}
u8 last_btn =0;
u8 btn_value =0;
u32 mode_btn_press_tick =0;
u8 mode_pair_btn(u16 check_ms)
{
	//static u8 stable_cnt = 0;
	static u32 key_press_hold_tick = 0;
	static u32 key_release_hold_tick = 0;

	btn_value = ble_24g_btn_check();
	if(btn_value==1)
	{
		if (mode_change_flag == 0)
		{
			//my_fifo_reset(&fifo_km); //clear fifo

			if (clock_time_exceed(key_press_hold_tick, check_ms*1000)) //press time enough
			{
				mode_change_flag = 1;
				clear_pair_flag();
				return 1;
			}
		}
		key_release_hold_tick =clock_time();
		return 0;
	}
	else
	{ //key release
		if (mode_change_flag)
		{
			if (key_release_hold_tick == 0)
			{
				key_release_hold_tick = clock_time();
			}
			else if (clock_time_exceed(key_release_hold_tick, 100*1000)) //release time enough
			{
				mode_change_flag = 0;
			}
		}

		key_press_hold_tick = clock_time(); //clear press count
		return 0;
	}
}
void three_switch_mode_change()
{
	sleep_us(20);
	static u8 stable_cnt =0;
	if(gpio_read(PIN_USB_INSERT))
	{
		reset_idle_status();
		stable_cnt++;
		if(stable_cnt>=3)
		{
			if(fun_mode!=USB_MODE)
			{
				flash_dev_info.mode = USB_MODE;
			}
		}
	}
	else
	{
		if(mode_pair_btn(80)==1)
		{
			tlkapi_printf(APP_LOG_EN, "change btn up to 80ms\n");
			reset_idle_status();
			if(fun_mode==RF_1M_BLE_MODE)
			{
				flash_dev_info.mode=RF_2M_2P4G_MODE;
			}
			else if(fun_mode==RF_2M_2P4G_MODE)
			{
				flash_dev_info.mode= RF_1M_BLE_MODE;
			}
		}
		else if( fun_mode == USB_MODE)
		{
			flash_dev_info.mode= RF_1M_BLE_MODE;
		}
	}
	//tlkapi_printf(APP_LOG_EN, "fun mode is %d \n",flash_dev_info.mode);
	
}
void mode_change_check_in_loop()
{
	three_switch_mode_change();
	if(fun_mode !=flash_dev_info.mode)
	{
		clear_pair_flag();
	    if (fun_mode == RF_1M_BLE_MODE) {
	        save_dev_info_flash();

	        if (connect_ok)//con ok
	        {
	        	if(flash_dev_info.mode == RF_2M_2P4G_MODE)
	        	{
	            	active_disconnect_reason = MODE_CHANGE_TO_2P4G;//act discon
	            	tlkapi_printf(APP_LOG_EN, "connect ble change to 24g\n");
	        	}
				else
				{
					active_disconnect_reason = MODE_CHANGE_TO_USB;
					tlkapi_printf(APP_LOG_EN, "connect ble change to USB\n");
				}
	        }
	        else
	        {
	         #if REBOOT_WHEN_SWITCH_MODE_AND_CHANNEL_ENABLE
			 if(flash_dev_info.mode == RF_2M_2P4G_MODE)
			 {
			 	tlkapi_printf(APP_LOG_EN, "ble change to 24g\n");
	            user_reboot(MODE_CHANGE_TO_2P4G);
			 }
			 else
			 {
			 	tlkapi_printf(APP_LOG_EN, "ble change to USB\n");
			 	user_reboot(MODE_CHANGE_TO_USB);
			 }
	         #endif
	        }
	    } 
		else if(fun_mode == RF_2M_2P4G_MODE)
		{
			save_dev_info_flash();
			if(flash_dev_info.mode == RF_1M_BLE_MODE)
			 {
			 	tlkapi_printf(APP_LOG_EN, "24g change to ble\n");
	            user_reboot(MODE_CHANGE_TO_BLE);
			 }
			 else
			 {
			 	tlkapi_printf(APP_LOG_EN, "24g change to usb\n");
			 	user_reboot(MODE_CHANGE_TO_USB);
			 }
		}
		else if(fun_mode == USB_MODE)
		{
			save_dev_info_flash();
			if(flash_dev_info.mode == RF_1M_BLE_MODE)
			 {
			 	tlkapi_printf(APP_LOG_EN, "USB change to ble\n");
	            user_reboot(MODE_CHANGE_TO_BLE);
			 }
			 else
			 {
			 	tlkapi_printf(APP_LOG_EN, "USB change to 24g\n");
			 	user_reboot(MODE_CHANGE_TO_2P4G);
			 }
		}
	}
}
#if(CHARGE_CAN_USE_EN)
u8 d24g_ble_mode_change_check(u16 check_ms)
{
	static u32 key_press_hold_tick = 0;
	static u32 key_release_hold_tick = 0;

	btn_value = ble_24g_btn_check();
	if(btn_value==1)
	{
		if (mode_change_flag == 0)
		{
			//my_fifo_reset(&fifo_km); //clear fifo

			if (clock_time_exceed(key_press_hold_tick, check_ms*1000)) //press time enough
			{
				mode_change_flag = 1;
				clear_pair_flag();
				if (fun_mode == RF_1M_BLE_MODE)
                {
                	
                	tlkapi_printf(APP_LOG_EN,"ble change to 24G mode\n");
					#if(1)
                  	if(connect_ok)
					{
						active_disconnect_reason = MODE_CHANGE_TO_2P4G;
					}
					else
					#endif
					{
						flash_dev_info.mode = RF_2M_2P4G_MODE;
        				save_dev_info_flash();
        				user_reboot(MODE_CHANGE_REBOOT_ANA);
					}
       				
                }
                else
                {
                	tlkapi_printf(APP_LOG_EN,"24g change to BLE mode\n");
		  			//flash_dev_info.mast_id = 0;//mast 1
                	flash_dev_info.mode = RF_1M_BLE_MODE;
                	save_dev_info_flash();
                	user_reboot(MODE_CHANGE_REBOOT_ANA);
                }
				return 1;
			}
		}
		key_release_hold_tick =clock_time();
		return 0;
	}
	else
	{ //key release
		if (mode_change_flag)
		{
			if (key_release_hold_tick == 0)
			{
				key_release_hold_tick = clock_time();
			}
			else if (clock_time_exceed(key_release_hold_tick, 100*1000)) //release time enough
			{
				mode_change_flag = 0;
			}
		}

		key_press_hold_tick = clock_time(); //clear press count
		return 0;
	}
}
void vbus_check(void)
{
	static  u8 last_vbus_status = 0;
	if(gpio_read(PIN_USB_INSERT))
	{
		vbus_status =1;
	}
	else
	{
		vbus_status =0;
	}
	if (vbus_status != last_vbus_status)
	{
		last_vbus_status = vbus_status;


		if (vbus_status == 1)
		{
			usb_device_status = 0;

			app_usb_init();

			usb_init_tick = clock_time()|1;
		}
		else if (vbus_status == 0)
		{
			//5V Vbus OUT
			usb_init_tick = 0;

			pm_set_suspend_power_cfg(FLD_PD_USB_EN, 0);

			usb_dp_pullup_en (0);

			if (usb_connect_ok)
			{
				usb_connect_ok = 0;
			}

		#if (BLT_APP_LED_ENABLE)
			gpio_write(GPIO_LED_SCR, LED_OFF);
		#endif
		}

	}
}

void usb_check_loop()
{
	if (vbus_status == 1)
	{
		static u8 usb_last_connect_ok;

		if (usb_last_connect_ok != usb_connect_ok)
		{
			usb_last_connect_ok = usb_connect_ok;

			if (usb_connect_ok)
			{
				main_loop_tick = clock_time()|1;

				if (fun_mode == RF_1M_BLE_MODE)
				{
					if (connect_ok)
					{
						active_disconnect_reason = MODE_CHANGE_TO_USB_REBOOT_ANA;

						u8 buf[8] ={0};
						app_km_notify_data_to_host  (conn_dev_list[0].conn_handle, HID_NORMAL_KB_REPORT_INPUT_DP_H, buf, 8);
						blc_ll_disconnect(conn_dev_list[0].conn_handle, HCI_ERR_REMOTE_USER_TERM_CONN); //disconnect
					}
					#if (BLT_SOFTWARE_TIMER_ENABLE)
					delet_soft_time();
					#endif
					blc_ll_setAdvEnable(0);
				}

			#if (BLT_APP_LED_ENABLE)
				led_hw_init();

				gpio_write(GPIO_LED_SCR, LED_ON);
			#endif

				my_fifo_reset(&fifo_km); //clear fifo
			}
		}
		usb_mode_loop();
	}
}


#endif
/**
 * @brief	The keyboard display the PC status
 * @param	status, PC status indicator
 * @return	none
 */
_attribute_ram_code_ void kb_led_out(u8 status)
{
#if HAS_NUM_LED
	led_num_set((status&0x01)?LED_ON:LED_OFF);
#endif

#if HAS_CAPS_LED
	led_caps_set((status&0x02)?LED_ON:LED_OFF);
#endif

#if HAS_SCROLL_LED
	led_scroll_set((status&0x04)?LED_ON:LED_OFF);
#endif
}


