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
///#include "tl_common.h"
//#include "drivers.h"
//#include "stack/ble/ble.h"
#include "app_ui.h"

#if(FREERTOS_ENABLE)
#include "tlk_riscv.h"
#include <FreeRTOS.h>
#include <task.h>
#include "app_freertos.h"
#endif


/**
 * @brief         RF interrupt handler.
 * @param[in]    none
 * @return      none
 */
_attribute_ram_code_ void rf_irq_handler(void)
{
    DBG_CHN14_HIGH;
    if(fun_mode == RF_2M_2P4G_MODE)
    {
		pp_rf_irq_handler();
    }
	else
	{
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
 * @brief        System timer interrupt handler.
 * @param[in]    none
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

void test(void)
{
	
}
/**
 * @brief      application system initialization
 * @param[in]  none.
 * @return     none.
 */
__INLINE void blc_app_system_init(void)
{
    #if (MCU_CORE_TYPE == MCU_CORE_B91)
        sys_init(DCDC_1P4_LDO_1P8, VBAT_MAX_VALUE_GREATER_THAN_3V6,INTERNAL_CAP_XTAL24M);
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
        sys_init(DCDC_0P94_DCDC_1P8,VBAT_MAX_VALUE_GREATER_THAN_3V6,INTERNAL_CAP_XTAL24M);
    pm_update_status_info(1);
        gpio_set_up_down_res(GPIO_SWS, GPIO_PIN_PULLUP_1M);
        wd_32k_stop();
        wd_stop();
        PLL_240M_CCLK_48M_HCLK_48M_PCLK_48M_MSPI_48M;
    #elif(MCU_CORE_TYPE == MCU_CORE_TL321X)
    sys_init(DCDC_1P25_LDO_1P8, VBAT_MAX_VALUE_GREATER_THAN_3V6, INTERNAL_CAP_XTAL24M);
    pm_update_status_info(1);
        gpio_set_up_down_res(GPIO_SWS, GPIO_PIN_PULLUP_1M);
        wd_32k_stop();
        wd_stop();
        PLL_192M_CCLK_48M_HCLK_24M_PCLK_24M_MSPI_48M;
        //PLL_192M_CCLK_24M_HCLK_24M_PCLK_24M_MSPI_48M;
    #endif
}
u32 usb_loop_tick = 0;
/**
 * @brief        This is main function
 * @param[in]    none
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
	usb_set_pin(0);

#if APP_WATCHDOG_ENABLE
    wd_set_interval_ms(WATCHDOG_INIT_TIMEOUT);
    wd_start();
#endif

    deep_flag = analog_read(USED_DEEP_ANA_REG);

    public_ui_init(deepRetWakeUp);
#if EMI_TEST_FUN_ENABLE 
    emi_process();
#endif

    dev_info_idx = flash_info_load(flash_sector_2p4_inf, (u8 *)&flash_dev_info.dongle_id, sizeof(ST_FLASH_DEV_INFO));
    if (dev_info_idx < 0) {
        flash_dev_info.dongle_id = 0; //dongle 0
        //fun_mode =RF_2M_2P4G_MODE;
    }
	#if(NOT_SUPPORT_CHARGE_USE)
	if(gpio_read(PIN_5V_DET))
	{
		fun_mode =WIRED_USB_MODE;
		last_vbus_status=1;
		vbus_status = 1;
	}
	else
	{
		last_vbus_status=0;
		vbus_status = 0;
	}
	#endif
    if(fun_mode == RF_2M_2P4G_MODE)
    {
        pp_rf_init(1);
    }
	#if(NOT_SUPPORT_CHARGE_USE)
	else if(fun_mode ==WIRED_USB_MODE)
	{
		app_usb_init();
	}
	#endif
    else
    {
        rf_drv_ble_init();
    }

    if( deepRetWakeUp ){ //MCU wake_up from deepSleep retention mode
        #if (FREERTOS_ENABLE)
        extern void vPortRestoreTick(void);
        vPortRestoreTick();
        #endif
        user_init_deepRetn ();
    }
    else
	{ //MCU power_on or wake_up from deepSleep mode
        if(fun_mode==RF_2M_2P4G_MODE)
        {
           d24_user_init();
           tlkapi_send_string_data(APP_LOG_EN, "2.4g_mode", 0, 0);
        }
        else if(fun_mode==RF_1M_BLE_MODE)
        {
            tlkapi_send_string_data(APP_LOG_EN, "ble_mode", 0, 0);
            user_init_normal();
        }
    }
    //RF_POWER_INDEX_P0p25dBm  RF_POWER_INDEX_P2p99dBm 
    //RF_POWER_INDEX_P5p79dBm RF_POWER_INDEX_P8p95dBm  
    rf_set_power_level_index(RF_POWER_NORMAL);

#if (BATT_CHECK_ENABLE)
    //user_battery_power_check(0);
#endif
#if(NOT_SUPPORT_CHARGE_USE==0)
vbus_check();
#endif
    irq_enable();

#if(FREERTOS_ENABLE)
    app_TaskCreate();

    vTaskStartScheduler();
    while(1);
#else

    while(1)
    {
#if (APP_WATCHDOG_ENABLE)
        wd_clear();
#endif

        //app_public_main_loop();
        ////////////////////////////////////// Debug entry /////////////////////////////////
#if (TLKAPI_DEBUG_ENABLE)
        tlkapi_debug_handler();
#endif
	#if(NOT_SUPPORT_CHARGE_USE)

        if(fun_mode == RF_2M_2P4G_MODE)
        {
            if((g_usb_config == 0))
            {
                d24_main_loop();
                #if D24G_OTA_ENABLE
                d24g_ota_loop();
                #endif
            }
        } else if(fun_mode == RF_1M_BLE_MODE) {
            if((g_usb_config == 0))
            {
                main_loop ();
            }
        }
		else{
			if(clock_time_exceed(usb_loop_tick, 12*1000))
			{
				app_public_main_loop();
				usb_loop_tick =clock_time();
			}
			app_usb_loop();
			usb_main_loop();
			vbus_check();
    	}
    #else
		if(fun_mode == RF_2M_2P4G_MODE)
        {
           d24_main_loop();
        } else if(fun_mode == RF_1M_BLE_MODE) {
           app_public_main_loop();
		   if((g_usb_config == 0)&&(g_usb_device_status!=USB_DEVICE_SUSPEND))
           main_loop ();
        }
	#endif
        static u32 loop_tick = 0;
        if(clock_time_exceed(loop_tick, 2 * 1000 * 1000))
        {
            loop_tick = clock_time();
            tlkapi_send_string_data(APP_LOG_EN, "fun_mode:", &fun_mode, 1);
            tlkapi_send_string_data(APP_LOG_EN, "interval:", &conn_interval, 1);
            tlkapi_send_string_data(APP_LOG_EN, "usb_status:", &g_usb_device_status, 1);
        }
    }
#endif
    return 0;
}
PLIC_ISR_REGISTER(pp_timer0_irq_handler, IRQ_TIMER0)

/**
 * @brief   time0 interrupt  for 2.4g   stack
 * @param[in]   none
 * @return  none
 */

//PLIC_ISR_REGISTER(pp_timer0_irq_handler, IRQ_TIMER0)

