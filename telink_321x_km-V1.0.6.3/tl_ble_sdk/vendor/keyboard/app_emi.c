/********************************************************************************************************
 * @file     emi.c
 *
 * @brief    This is the source file for TLSR8258
 *
 * @author	 Driver Group
 * @date     May 8, 2018
 *
 * @par      Copyright (c) 2018, Telink Semiconductor (Shanghai) Co., Ltd.
 *           All rights reserved.
 *
 *           The information contained herein is confidential property of Telink
 *           Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *           of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *           Co., Ltd. and the licensee or the terms described here-in. This heading
 *           MUST NOT be removed from this file.
 *
 *           Licensees are granted free, non-transferable use of the information in this
 *           file under Mutual Non-Disclosure Agreement. NO WARRENTY of ANY KIND is provided.
 * @par      History:
 * 			 1.initial release(DEC. 26 2018)
 *
 * @version  A001
 *
 *******************************************************************************************************/
#include "app_public.h"

#if EMI_TEST_FUN_ENABLE
_attribute_data_retention_user u8 mode = 0;
_attribute_data_retention_user u8 channel = 0;
_attribute_data_retention_user u8 run_flag = 0;
u8 enter_emi_flag = 0;

enum {
	EMI_cmd_chn_l  = 0,
	EMI_cmd_chn_m  = 1,
	EMI_cmd_chn_h  = 2,
	EMI_cmd_carrier= 0,
	EMI_cmd_cd		= 1,
	EMI_cmd_rx		= 2,
	EMI_cmd_tx		= 3,
};

/**
 * @brief	push carrier to fifo
 * @param	none
 * @return	none
 */
void emi_cd_push_fifo(void)
{
	if (enter_emi_flag && (mode == EMI_cmd_cd))
	{
		rf_continue_mode_run();
	}
}

/**
 * @brief	Switch EMI mode or channel by key
 * @param	none
 * @return	none
 */
_attribute_ram_code_ u8 emi_has_change()
{
	static u32 tick;
	u8 has_new_event = 0;

	if (clock_time_exceed(tick,10000))
	{
		tick = clock_time();

		has_new_event = emi_key_scan(); //get key value
		
		if (has_new_event)
		{
			if (key_buf.keycode[0] == KB_F1)
		    {
				channel = EMI_cmd_chn_l % 0x03;
				mode = EMI_cmd_carrier % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F2)
		    {
				channel = EMI_cmd_chn_l % 0x03;
				mode = EMI_cmd_cd % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F3)
		    {
				channel = EMI_cmd_chn_l % 0x03;
				mode = EMI_cmd_rx % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F4)
		    {
				channel = EMI_cmd_chn_l % 0x03;
				mode = EMI_cmd_tx % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F5)
		    {
				channel = EMI_cmd_chn_m % 0x03;
				mode = EMI_cmd_carrier % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F6)
		    {
				channel = EMI_cmd_chn_m % 0x03;
				mode = EMI_cmd_cd % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F7)
		    {
				channel = EMI_cmd_chn_m % 0x03;
				mode = EMI_cmd_rx % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F8)
		    {
				channel = EMI_cmd_chn_m % 0x03;
				mode = EMI_cmd_tx % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F9)
		    {
				channel = EMI_cmd_chn_h % 0x03;
				mode = EMI_cmd_carrier % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F10)
		    {
				channel = EMI_cmd_chn_h % 0x03;
				mode = EMI_cmd_cd % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F11)
		    {
				channel = EMI_cmd_chn_h % 0x03;
				mode = EMI_cmd_rx % 0x04;
				run_flag = 1;
			}
			else if (key_buf.keycode[0] == KB_F12)
		    {
				channel = EMI_cmd_chn_h % 0x03;
				mode = EMI_cmd_tx % 0x04;
				run_flag = 1;
			}
		}
	}

	return run_flag;
}

/**
 * @brief	emi_init
 * @param	none
 * @return	none
 */
void emi_init()
{
	//unsigned char chnidx=0;
    rf_access_code_comm(EMI_ACCESS_CODE); 

    /*diasble fast settle*/
    rf_tx_fast_settle_dis();
    rf_rx_fast_settle_dis();

}

void emicarrieronly(rf_mode_e rf_mode, rf_power_level_e pwr, signed char rf_chn)
{
    rf_emi_tx_single_tone(pwr, rf_chn);
    while (!emi_has_change())
    {

    }
    rf_emi_stop();
    rf_set_tx_rx_off();
    rf_dma_reset();
    rf_clr_dig_logic_state();
}

void emi_con_tx55(rf_mode_e rf_mode, rf_power_level_e pwr, signed char rf_chn)
{
    rf_emi_tx_continue_update_data(rf_mode, pwr, rf_chn, 2);

    while (!emi_has_change())
    {
        rf_continue_mode_run();

    }
    rf_emi_stop();
    rf_dma_reset();
    rf_clr_dig_logic_state();
}
/**
 * @brief       This function emi carrier data
 * @param[in]   data_type	-  
 * @param[in]   pwr	- 
 * @param[in]   rf_chn	- 
 * @param[in]   rf_mode	- 
 * @return      
 * @note        
 */
void emi_carrier_data(rf_mode_e rf_mode, rf_power_level_e pwr, signed char rf_chn,u8 data_type)
{
    rf_emi_tx_continue_update_data(rf_mode, pwr, rf_chn, data_type);

    while (!emi_has_change())
    {
        rf_continue_mode_run();
    }
    rf_emi_stop();
    rf_set_tx_rx_off();
    rf_dma_reset();
    rf_clr_dig_logic_state();
}


void emitx55(rf_mode_e rf_mode, rf_power_level_e pwr, signed char rf_chn)
{
    rf_emi_tx_burst_setup(rf_mode, pwr, rf_chn, 2);
    while (!emi_has_change())
    {
        rf_emi_tx_burst_loop(rf_mode, 2);
    }
    rf_emi_stop();
}
/**
* @brief	   This function emi tx mode
* @param[in]   data_type   - The type of data sent
* @param[in]   pwr - rf power
* @param[in]   rf_chn  - rf channel 
* @param[in]   rf_mode - rf mode
* @return	   
* @note 	   
*/
void emi_tx_mode(rf_mode_e rf_mode, rf_power_level_e pwr, signed char rf_chn,u8 data_type)
{
    rf_emi_tx_burst_setup(rf_mode, pwr, rf_chn, data_type);
    while (!emi_has_change())
    {
        rf_emi_tx_burst_loop(rf_mode, data_type);
    }
    rf_emi_stop();
}


/**
 * @brief       This function emi rx mode
 * @param[in]   pwr	- rf_power
 * @param[in]   rf_chn	- rf_channel
 * @param[in]   rf_mode	- rf mode
 * @return      
 * @note        
 */
void emirx(rf_mode_e rf_mode, rf_power_level_e pwr, signed char rf_chn)
{
    rf_emi_rx_setup(rf_mode, rf_chn);
    while (!emi_has_change())
    {
        rf_emi_rx_loop();
#if 0
        if (rf_emi_get_rxpkt_cnt() != read_sram32(RX_PACKET_NUM_ADDR)) {
            write_sram8(RSSI_ADDR, rf_emi_get_rssi_avg());
            write_sram32(RX_PACKET_NUM_ADDR, rf_emi_get_rxpkt_cnt());
        }
#endif
    }
    rf_emi_stop();//stop rf emi
}


/**
 * @brief	EMI test loop
 * @param	none
 * @return	none
 */
void emi_serviceloop(void)
{
	u8 tbl_chn[3] = {05, 30, 70};
    int rf_mode = RF_MODE_PRIVATE_2M;

	tlkapi_printf(APP_LOG_EN, "---emi_serviceloop\n");

#if 0
	if (fun_mode == RF_1M_BLE_MODE)
	{	
		u16 retry_cnt = 500;

		bls_ll_setAdvEnable(0);
		
		while ((BLS_LINK_STATE_CONN == blc_ll_getCurrentState()) &&  ((--retry_cnt) > 0))
		{
			bls_ll_terminateConnection(HCI_ERR_REMOTE_USER_TERM_CONN);
			
			sleep_ms(20);
		}
	}
#endif
    /* RF initial, IQR disable */
#if USE_EXTERNAL_CAP
		rf_turn_off_internal_cap();
#endif
	
		blc_app_loadCustomizedParameters();

	emi_init();
   // rf_mode_init();
	//rf_set_pri_2M_mode();
	run_flag = 1;
	irq_disable();
    for (int i = 0; i < TOTAL_ROW; i++) {
        gpio_set_up_down_res(row_pins[i],PM_PIN_PULLUP_10K);
    }

#if(BLT_APP_LED_ENABLE)
#if HAS_NUM_LED
	gpio_write(GPIO_LED_NUM,LED_OFF);
#endif

#if HAS_CAPS_LED
	gpio_write(GPIO_LED_CAP,LED_OFF);
#endif

#if HAS_SCROLL_LED
	gpio_write(GPIO_LED_SCR,LED_OFF);
#endif

#if HAS_PAIR_LED
	gpio_write(GPIO_LED_PAIR,LED_OFF);
#endif
	gpio_set_output_en(PIN_24G_LED,1);

#endif
	/* EMI test loop */
	while(1)
	{
		if (run_flag)
		{
			tlkapi_printf(APP_LOG_EN, "---mode=%d,channel=%d.\n", mode, channel);
			
			run_flag=0;

		#if BLT_APP_LED_ENABLE
			for (u8 i=0; i<(mode+1); i++)
			{
				sleep_us(150000*(channel+1));
				gpio_write(PIN_24G_LED, LED_ON);
				sleep_us(150000*(channel+1));
				gpio_write(PIN_24G_LED, LED_OFF);
			}
		#endif

			if (mode == 0) //carri
			{
				emicarrieronly(rf_mode, DEFAULT_EMI_TX_POWER,tbl_chn[channel]);
			}
			else if (mode == 1) //cd
			{
				emi_carrier_data(rf_mode, DEFAULT_EMI_TX_POWER,tbl_chn[channel], 0);
			}
			else if (mode == 2) //rx
			{
				emirx(rf_mode, DEFAULT_EMI_TX_POWER,tbl_chn[channel]);
			}
			else if (mode == 3) //tx
			{
				emi_tx_mode(RF_MODE_BLE_1M_NO_PN, DEFAULT_EMI_TX_POWER,tbl_chn[channel], 0);
			}
		}		
	}
}

/**
 * @brief	EMI key check
 * @param	check_ms
 * @return	none
 */
void emi_key_check(u16 check_ms)
{
	static u32 key_press_hold_tick = 0;

	if (key_buf.special_key_press_f == COMB_BTN_EMI)
	{
		if (clock_time_exceed(key_press_hold_tick,check_ms*1000))
		{
			power_on_tick = 0;
			
			enter_emi_flag = 1; //set enter_emi_flag

		#if (APP_WATCHDOG_ENABLE)
			wd_stop();
		#endif

			emi_serviceloop();  //EMI test loop
		}
	}
	else
	{
		key_press_hold_tick = clock_time();
	}
}


#endif

