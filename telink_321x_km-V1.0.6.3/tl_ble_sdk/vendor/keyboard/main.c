/********************************************************************************************************
 * @file    main.c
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
#include "tl_common.h"
#include "drivers.h"
#include "stack/ble/ble.h"

#include "app_public.h"

#if(FREERTOS_ENABLE)
#include "tlk_riscv.h"
#include <FreeRTOS.h>
#include <task.h>
#include "app_freertos.h"
#endif

/**
 * @brief       BLE RF interrupt handler.
 * @param[in]   none
 * @return      none
 */
_attribute_ram_code_ void rf_irq_handler(void)
{
    DBG_CHN14_HIGH;

    if (fun_mode == RF_2M_2P4G_MODE) {
        pp_rf_irq_handler();
    } else {
        blc_sdk_irq_handler ();
    }

    DBG_CHN14_LOW;
}
#if (FREERTOS_ENABLE)
PLIC_ISR_REGISTER_OS(rf_irq_handler, IRQ_ZB_RT)
#else
PLIC_ISR_REGISTER(rf_irq_handler, IRQ_ZB_RT)
#endif
/**
 * @brief       System timer interrupt handler.
 * @param[in]   none
 * @return      none
 */
_attribute_ram_code_ void stimer_irq_handler(void)
{
    DBG_CHN15_HIGH;
    blc_sdk_irq_handler ();
    DBG_CHN15_LOW;
}
#if (FREERTOS_ENABLE)
PLIC_ISR_REGISTER_OS(stimer_irq_handler, IRQ_SYSTIMER)
#else
PLIC_ISR_REGISTER(stimer_irq_handler, IRQ_SYSTIMER)
#endif

/**
 * @brief      application system initialization
 * @param[in]  none.
 * @return     none.
 */
__INLINE void blc_app_system_init(void)
{
#if (MCU_CORE_TYPE == MCU_CORE_B91)
    sys_init(DCDC_1P4_LDO_1P8, VBAT_MAX_VALUE_GREATER_THAN_3V6, INTERNAL_CAP_XTAL24M);
    gpio_set_up_down_res(GPIO_SWS, GPIO_PIN_PULLUP_1M);
    wd_stop();
    CCLK_32M_HCLK_32M_PCLK_16M;
#elif (MCU_CORE_TYPE == MCU_CORE_B92)
    sys_init(DCDC_1P4_LDO_2P0, VBAT_MAX_VALUE_GREATER_THAN_3V6, GPIO_VOLTAGE_3V3, INTERNAL_CAP_XTAL24M);
    pm_update_status_info(1);
    gpio_set_up_down_res(GPIO_SWS, GPIO_PIN_PULLUP_1M);
    wd_32k_stop();
    CCLK_32M_HCLK_32M_PCLK_16M;
#elif (MCU_CORE_TYPE == MCU_CORE_TL721X)
    sys_init(DCDC_0P94_DCDC_1P8, VBAT_MAX_VALUE_GREATER_THAN_3V6, INTERNAL_CAP_XTAL24M);
    pm_update_status_info(1);
    gpio_set_up_down_res(GPIO_SWS, GPIO_PIN_PULLUP_1M);
    wd_32k_stop();
    wd_stop();
    PLL_240M_CCLK_48M_HCLK_48M_PCLK_48M_MSPI_48M;
#elif (MCU_CORE_TYPE == MCU_CORE_TL321X)
    sys_init(DCDC_1P25_LDO_1P8, VBAT_MAX_VALUE_GREATER_THAN_3V6, INTERNAL_CAP_XTAL24M);
    pm_update_status_info(1);
    gpio_set_up_down_res(GPIO_SWS, GPIO_PIN_PULLUP_1M);
    wd_32k_stop();
    wd_stop();
    PLL_192M_CCLK_48M_HCLK_24M_PCLK_24M_MSPI_48M;
#endif
}
u32 init_tick =0;
u32 delay_clock =0;
/**
 * @brief       This is main function
 * @param[in]   none
 * @return      none
 */
_attribute_ram_code_ int main(void)
{
    DBG_CHN0_LOW;

    /* this function must called before "sys_init()" when:
     * (1). For all IC: using 32K RC for power management,
       (2). For B91 only: even no power management */
    blc_pm_select_internal_32k_crystal();

    blc_app_system_init();

    /* detect if MCU is wake_up from deep retention mode */
    int deepRetWakeUp = pm_is_MCU_deepRetentionWakeup();  //MCU deep retention wakeUp
    gpio_init(!deepRetWakeUp);

    public_ui_init(deepRetWakeUp);
	
    dev_info_idx = flash_info_load(flash_sector_2p4_inf, (u8 *)&flash_dev_info.dongle_id, SAVE_MAX_IN_FLASH);
    if (dev_info_idx < 0)
    {
        /* if dev_info_idx < 0, indicates that the device has not been paired. The default value is set */
        flash_dev_info.mode = RF_1M_BLE_MODE;//RF_2M_2P4G_MODE;//RF_1M_BLE_MODE;//Enter BLE mode
        flash_dev_info.mast_id = 0;
        flash_dev_info.slave_mac_addr[0] = 0;
        flash_dev_info.slave_mac_addr[1] = 0;
        flash_dev_info.slave_mac_addr[2] = 0;
        flash_dev_info.slave_mac_addr[3] = 0;
        flash_dev_info.dongle_id = 0;
    }
    /* Initialize user configuration parameters */
    user_config();
	#if (BATT_CHECK_ENABLE)
    //user_battery_power_check();
	#endif
	fun_mode = flash_dev_info.mode;
    hw_init();
	//gpio_write(GPIO_LED_SCR,1);
    pair_flag = analog_read(USED_PAIR_ANA_REG);
    if(pair_flag == U8_MAX) {
        pair_flag = 0;
    }
    deep_flag = analog_read(USED_DEEP_ANA_REG);

    //flash_dev_info.mode = RF_1M_BLE_MODE;//only debug
    //fun_mode = flash_dev_info.mode;

    if (!deepRetWakeUp) {
        if (deep_flag == POWER_ON_ANA) //power on
        {
            power_on_tick = clock_time() | 1; //power on tick now
        }
#if D24G_OTA_ENABLE  //ota en
        else if (deep_flag == D24G_OTA_ENABLE_REBOOT_ANA)//ota reboot
		{
			d24g_ota_status = 1;	//Enter 2.4g ota mode
		}
#endif
        else if((deep_flag == MODE_CHANGE_REBOOT_ANA)||(deep_flag ==MODE_CHANGE_TO_BLE)||(deep_flag ==MODE_CHANGE_TO_2P4G))//mode change reboot
        {
			mode_change_flag =1;
        }
    }
#if (CHARGE_CAN_USE_EN)
		delay_clock = clock_time();
		do
		{
			vbus_check();
		}
		while ((vbus_status == 0) && (!clock_time_exceed(delay_clock, 50000)));
#endif

    //usb_set_pin(0);

#if APP_WATCHDOG_ENABLE
    wd_set_interval_ms(WATCHDOG_INIT_TIMEOUT);
    wd_start();
#endif
#if(CHARGE_CAN_USE_EN==0)
	mode_change_check_in_loop();
#endif
    if(fun_mode == RF_1M_BLE_MODE)//ble mode
    {
        rf_drv_ble_init();

        if(deepRetWakeUp)//MCU wake_up from deepSleep retention mode
        {
#if (FREERTOS_ENABLE)
            extern void vPortRestoreTick(void);
            vPortRestoreTick();
#endif
            user_init_deepRetn();//deep ret init
        }
        else
        {
            user_init_normal();//normal init
        }
        rf_set_power_level_index(RF_POWER_NORMAL);
        tlkapi_send_string_data(APP_LOG_EN, "ble_mode", 0, 0);
    }
    else if(fun_mode == RF_2M_2P4G_MODE)//24g mode
    {
        pp_rf_init(1); //2m init
        if(!deepRetWakeUp)
        {
            d24_user_init(); //normal init
        }
        rf_set_power_level_index(RF_POWER_NORMAL);
        tlkapi_send_string_data(APP_LOG_EN, "2.4g_mode", 0, 0);
    }
#if(CHARGE_CAN_USE_EN==0)
    else if(fun_mode == USB_MODE)//usb mode
    {
		app_usb_init();
    }
#endif
	init_tick = clock_time();

#if (BATT_CHECK_ENABLE)
	if(gpio_read(PIN_USB_INSERT)==0)
	{
   		 user_battery_power_check();
		 //user_battery_power_check();
	}
#endif

    irq_enable();
#if CHARGE_CAN_USE_EN
		if (vbus_status == 1)
		{
			app_usb_init();
	
			if (usb_connect_ok == 0)
			{
				usb_init_tick = clock_time()|1;
	
				do
				{
					usb_mode_loop();
				}
				while ((usb_connect_ok == 0) && (!clock_time_exceed(usb_init_tick, 500000)));
	
				usb_init_tick = 0;
			}
		}
#endif

    tlkapi_send_string_data(APP_LOG_EN, "[APP][INI] 321x keyboard init", 0, 0);
    tlkapi_send_string_data(APP_LOG_EN, "[APP]pair_flag", &pair_flag, 1);
    tlkapi_send_string_data(APP_LOG_EN, "[APP]deep_flag", &deep_flag, 1);

#if(FREERTOS_ENABLE)
    app_TaskCreate();

    vTaskStartScheduler();
    while(1);
#else

    while(1)
    {
        /* button detection and processing */
        //user_button_check_proc();

        ////////////////////////////////////// Debug entry /////////////////////////////////
#if (TLKAPI_DEBUG_ENABLE)
        tlkapi_debug_handler();
#endif

#if 1
        if(fun_mode == RF_2M_2P4G_MODE)
        {
                d24_main_loop();
        #if D24G_OTA_ENABLE
                d24g_ota_loop();
        #endif
        } else if(fun_mode == RF_1M_BLE_MODE) {
				user_button_check_proc();
                main_loop ();
        }
#if(CHARGE_CAN_USE_EN==0)
		else if(fun_mode == USB_MODE)
		{
			user_button_check_proc();
			usb_mode_loop(); //usb loop
		}
#endif
#if(CHARGE_CAN_USE_EN)
  #if(CHARGE_CAN_USE_EN)
	vbus_check();
  #endif
  usb_check_loop();
#endif

#endif
 #if (BATT_CHECK_ENABLE)
			/*The frequency of low battery detect is controlled by the variable lowBattDet_tick, which is executed every
			 500ms in the demo. Users can modify this time according to their needs.*/
		if(gpio_read(PIN_USB_INSERT)==0)
		{
			if(battery_get_detect_enable() && clock_time_exceed(lowBattDet_tick, 5000000) ){
				lowBattDet_tick = clock_time();
				user_battery_power_check();
			}
			if(low_battery_flag)
			{
				#if (BLT_APP_LED_ENABLE)
			        if (connect_ok)
			        { //when connected
			            led_bat_lvd(); //led indicate
			        }
				#endif
			}
		}
#endif
        static u32 loop_tick = 0;
        if(clock_time_exceed(loop_tick, 2 * 1000 * 1000))
        {
            loop_tick = clock_time();
            tlkapi_send_string_data(APP_LOG_EN, "fun_mode:", &fun_mode, 1);
        }
    }
#endif
    return 0;
}


