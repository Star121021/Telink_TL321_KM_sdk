#include "app_ui.h"

#if EMI_TEST_FUN_ENABLE

u8 mode = 0;
u8 channel = 0;
u8 run_flag = 0;
u8 last_btn_value = 0;

u16 btn_scan()
{
    u16 now_value = 0;

    if (!gpio_read(LEFT_BTN_PIN))
    {
        now_value |= MS_BTN_LEFT;
    }

    if (!gpio_read(RIGHT_BTN_PIN))
    {
        now_value |= MS_BTN_RIGHT;
    }

    if (!gpio_read(MIDDLE_BTN_PIN))
    {
        now_value |= MS_BTN_MIDDLE;
    }

    return  now_value;
}


/**
 * @brief       This function check emi key and change emi mode and channel
 * @return      
 * @note        
 */
u8 emi_has_change(void)
{
    static u32 tick;
    u16 now_value = 0;

    if (clock_time_exceed(tick, 10000))
    {
        tick = clock_time();
#if BUTTON_FUN_ENABLE
        now_value = btn_scan();
#endif
        if (last_btn_value != now_value)
        {
            if (last_btn_value == MS_BTN_LEFT)
            {
                channel = (channel + 1) % 0x03;
                run_flag = 1;
            }
            else if (last_btn_value == MS_BTN_MIDDLE)
            {
                mode = (mode + 1) % 0x04;
                run_flag = 1;
            }

        }
        last_btn_value = now_value;
    }
    return run_flag;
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

void emi_init()
{
    rf_access_code_comm(EMI_ACCESS_CODE); 

    /*diasble fast settle*/
    rf_tx_fast_settle_dis();
    rf_rx_fast_settle_dis();
}

#define EMI_BTN  (MS_BTN_LEFT | MS_BTN_RIGHT | MS_BTN_MIDDLE)

void emi_process(void)
{
    u8 tbl_chn[3] = {05, 30, 70};
    u16 now_value = 0;

    for (u8 i = 0; i < 2; i++)
    {
        now_value = btn_scan();
        if (now_value != EMI_BTN)
        {
            return;
        }
        sleep_us(100000);//debounce
    }
	
    while (1) //waite for btn release		
    {
        now_value = btn_scan();
        if (now_value == 0)
        {
            break;
        }
    }


#if USE_EXTERNAL_CAP
    rf_turn_off_internal_cap();
#endif

	blc_app_loadCustomizedParameters();

    u32 led_pin = D24G_LED;
    int rf_mode = RF_MODE_PRIVATE_2M;
    if (fun_mode == RF_1M_BLE_MODE)
    {
        led_pin = BLE_LED;
    }
    gpio_set_output_en(led_pin, 1);
    gpio_write(led_pin, LED_ON_HW);

    #if APP_WATCHDOG_ENABLE
    wd_stop();
    #endif
    tlkapi_printf(APP_LOG_EN, "Enter emi mode\r\n");

    emi_init();
    run_flag = 1;

    while (1)
    {

        if(run_flag)
        {
            run_flag = 0;
            irq_disable();

	#if  BLT_APP_LED_ENABLE
            for (u8 i = 0; i < (mode + 1); i++)
            {
                sleep_us(250000 * (channel + 1));
                gpio_write(led_pin, LED_OFF_HW);
                sleep_us(250000 * (channel + 1));
                gpio_write(led_pin, LED_ON_HW);
            }
	#endif

            tlkapi_send_string_data(APP_LOG_EN, "mode %d", &mode, 1);
            tlkapi_send_string_data(APP_LOG_EN, "channel %d", &channel, 1);

            if (mode == 0) //carri
            {
                tlkapi_printf(APP_LOG_EN, "emicarrieronly\r\n");
                emicarrieronly(rf_mode, DEFAULT_EMI_POWER, tbl_chn[channel]);
            }
            else if (mode == 1) //cd   emi
            {
                tlkapi_printf(APP_LOG_EN, "emi_carrier_data\r\n");
                emi_carrier_data(rf_mode, DEFAULT_EMI_POWER, tbl_chn[channel],0);
            }
            else if (mode == 2) //rx
            {
                tlkapi_printf(APP_LOG_EN, "emirx\r\n");
                emirx(rf_mode, DEFAULT_EMI_POWER, tbl_chn[channel]);
            }
            else if (mode == 3) //tx
            {
                tlkapi_printf(APP_LOG_EN, "emi_tx_mode\r\n");
                emi_tx_mode(RF_MODE_BLE_1M_NO_PN, DEFAULT_EMI_POWER, tbl_chn[channel],0);
            }
        }
    }
	
}

#endif

