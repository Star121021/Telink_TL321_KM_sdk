#include "app.h"
#include "../common/app_321x_emi_drv.h"

#if (EMI_TEST_FUN_ENABLE)
#define RF_MODE RF_MODE_PRIVATE_2M
u8 pwr;
u8 chn_idx = 0;
u8 test_mode_sel = 0;
u8 emi_flag = 0;

typedef enum 
{
	CARRIER_MODE=0,
	CARRIER_DATA_MODE=1,
	RX_MODE=2,
	TX_MODE=3,
}EMI_MODE;

#define DATA_TYPE 0 //0:pbrs9 	1:0xf0	 2:0x55


/**
 * @brief	emi_init
 * @param	none
 * @return	none
 */
void emi_init()
{
    rf_access_code_comm(EMI_ACCESS_CODE); 

    /*diasble fast settle*/
    rf_tx_fast_settle_dis();
    rf_rx_fast_settle_dis();
}


/**
 * @brief	EMI test loop
 * @param	none
 * @return	none
 */
void usb_host_cmd_proc(void)
{
	extern u8 host_cmd[8];
	u8 tbl_chn[4] = {05, 30, 70, 80};
	u8 rf_chn;
	u8 dongle_host_cmd1;

	if ((host_cmd[0] == 0x5) && (host_cmd[2] == 0x3))
	{
		host_cmd[0] = 0; //clear CMD

		dongle_host_cmd1 = host_cmd[1];

		if ((dongle_host_cmd1 > 12) && (dongle_host_cmd1 < 16)) //soft paring
		{

		}
		else if ((dongle_host_cmd1 > 0) && (dongle_host_cmd1 < 13)) //1-12:
		{
			irq_disable();

		#if (APP_WATCHDOG_ENABLE)
			wd_stop(); //stop normal watch dog
		#endif
			emi_init();

            rf_emi_stop();
			rf_set_tx_rx_off();

			emi_flag = 1;

			chn_idx = (dongle_host_cmd1 - 1) / 4; //get channel
			test_mode_sel = (dongle_host_cmd1 - 1) % 4; //get mode
			rf_chn = tbl_chn[chn_idx]; //get frequency point
			pwr = user_config.tx_power_emi; //get EMI TX power

            tlkapi_printf(APP_LOG_EN, "chn_idx %d, test_mode_sel %d\n", chn_idx, test_mode_sel);

			if (test_mode_sel == CARRIER_MODE) //carri
			{
                tlkapi_printf(APP_LOG_EN, "rf_emi_tx_single_tone\n");
                rf_emi_tx_single_tone(pwr, rf_chn);
			}
			else if (test_mode_sel == CARRIER_DATA_MODE) //cd
			{
                tlkapi_printf(APP_LOG_EN, "rf_emi_tx_continue_update_data\n");
				app_rf_emi_tx_continue_update_data(RF_MODE, pwr, rf_chn, DATA_TYPE);
        	}
			else if (test_mode_sel == RX_MODE) //rx
			{
                tlkapi_printf(APP_LOG_EN, "rf_emi_rx_setup\n");
                rf_emi_rx_setup(RF_MODE, rf_chn);
			}
			else if (test_mode_sel == TX_MODE) //tx
			{
                tlkapi_printf(APP_LOG_EN, "rf_emi_tx_burst_setup\n");
                rf_emi_tx_burst_setup(RF_MODE, pwr, rf_chn, DATA_TYPE);
			}
		}
	}

	if (emi_flag)
	{
		if (test_mode_sel == CARRIER_DATA_MODE) //cd
		{
			while(!host_cmd[0])
			{
				app_rf_continue_mode_run_for_dongle();

				while(reg_rf_txfifo & FLD_RF_TX_FIFO_FULL)
				{
                    usb_handle_irq();

					if(host_cmd[0])
					{
						write_reg32(EMI_TX_FIFO_ADDR, 0);
						break;
					}
				}
			}
		}
		else if (test_mode_sel == RX_MODE) //rx
		{
			rf_emi_rx_loop();
		}
		else if (test_mode_sel == TX_MODE) //rx
		{
			rf_emi_tx_burst_loop(RF_MODE, DATA_TYPE);
		}
	}
}
#endif


