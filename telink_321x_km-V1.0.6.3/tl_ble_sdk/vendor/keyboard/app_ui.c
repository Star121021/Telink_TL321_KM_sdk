/********************************************************************************************************
 * @file    app_ui.c
 *
 * @brief   This is the source file for BLE SDK
 *
 * @author  BLE GROUP
 * @date    06,2022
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
 *
 *******************************************************************************************************/
#include "app_public.h"

u32 flash_sector_kb_param;
kb_param_t kb_param_save;
u8 first_check_battery_flag =1;

#if (BATT_CHECK_ENABLE)  //battery check must do before OTA relative operation
u32 battery_tick = 0;
u8 low_battery_cnt = 0;
u8 low_battery_flag = 0;
u8 battery_power_off_cnt = 0;

_attribute_data_retention_    u32    lowBattDet_tick   = 0;

/**
 * @brief        this function is used to process battery power.
 *                 The low voltage protection threshold 2.0V is an example and reference value. Customers should
 *                 evaluate and modify these thresholds according to the actual situation. If users have unreasonable designs
 *                 in the hardware circuit, which leads to a decrease in the stability of the power supply network, the
 *                 safety thresholds must be increased as appropriate.
 * @param[in]    none
 * @return      none
 */
_attribute_ram_code_ void user_battery_power_check()
{
    /*For battery-powered products, as the battery power will gradually drop, when the voltage is low to a certain
      value, it will cause many problems.
        a) When the voltage is lower than operating voltage range of chip, chip can no longer guarantee stable operation.
        b) When the battery voltage is low, due to the unstable power supply, the write and erase operations
            of Flash may have the risk of error, causing the program firmware and user data to be modified abnormally,
            and eventually causing the product to fail. */
	gpio_set_output_en(PIN_MOS_DET_EN , 1);
	gpio_write(PIN_MOS_DET_EN ,1);

    app_battery_power_check(2500);

    tlkapi_printf(APP_LOG_EN, "batt_vol_mv=%0d\r\n",batt_vol_mv);

    get_battery_levle(batt_vol_mv);
	if(first_check_battery_flag==1)
	{
		first_check_battery_flag =0;
		my_batVal[0]= 99;
	}
	gpio_write(PIN_MOS_DET_EN,0);
	gpio_set_output_en(PIN_MOS_DET_EN, 0);

	if(batt_vol_mv < 2200) // power off  battery:3000mv  3000*3/4
	{
		battery_power_off_cnt++;
		if(battery_power_off_cnt>2)
		{
            u32 led_pin = 0; //led pin
            if (fun_mode == RF_1M_BLE_MODE)//ble mode
            {
                led_pin = GPIO_LED_SCR;//ble led
            }
            else
            {
                led_pin = GPIO_LED_SCR;//24g led
            }
            gpio_set_output_en(led_pin, 1);     //output enable
            for(int k=0;k<10;k++)
            {
#if (APP_WATCHDOG_ENABLE)  //wd en
                wd_clear(); //clear watch dog
#endif
                gpio_write(led_pin, 1);//on
                sleep_us(150000);//150ms

                gpio_write(led_pin, 0);//off
                sleep_us(150000);//150ms
            }
            gpio_set_output_en(led_pin, 0);//output dis
			analog_write_reg8(USED_DEEP_ANA_REG, analog_read_reg8(USED_DEEP_ANA_REG) | LOW_BATT_FLG);
			#if(TLKAPI_DEBUG_ENABLE==0)
			enter_deep();
			#endif
		}
	}
	else
	{
		battery_power_off_cnt=0;
	}

	if(batt_vol_mv<2475) //battery=3200 mv  3200*3/4
	{
		low_battery_cnt++;
	}
	else
	{
		low_battery_cnt=0;
	}
	if(low_battery_cnt>2)
	{
		low_battery_flag=1;
	}
    
}

#endif





















