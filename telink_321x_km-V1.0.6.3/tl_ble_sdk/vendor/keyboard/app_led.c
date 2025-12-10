/********************************************************************************************************
 * @file     AAA_LED.c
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


#if BLT_APP_LED_ENABLE

typedef enum
{
    BAT_LVD_LED_PRIORITY,
    MULT_DEV_LED_PRIORITY,
    RECONN_LED_PRIORITY,
    ADV_LED_PRIORITY,
    MODE_LED_PRIORITY,
    CONNECTED_LED_PRIORITY,
    POWER_OFF_LED_PRIORITY,
    OTA_LED_PRIORITY,
} LED_CFG_ENUM_AAA;


led_cfg_t mult_dev_led    = {250,  250,   1,      MULT_DEV_LED_PRIORITY};
const led_cfg_t adv_24g_led     = {200,	 200,	1,	    ADV_LED_PRIORITY};
const led_cfg_t adv_ble_led     = {200,	 200,	1,	    ADV_LED_PRIORITY};

const led_cfg_t bat_lvd_led     = {125,	 875,   1,	    BAT_LVD_LED_PRIORITY};

const led_cfg_t reconn_24g_led  = {1000, 1000,	1,	    RECONN_LED_PRIORITY};
const led_cfg_t reconn_ble_led  = {1000, 1000,	1,	    RECONN_LED_PRIORITY};

const led_cfg_t connected_led = {3000, 500,	1,	CONNECTED_LED_PRIORITY};
const led_cfg_t ota_ready_24g_led = {250, 250,	1,	OTA_LED_PRIORITY};

/**
 * @brief	switch BLE channel indicate
 * @param	idx: channel
 * @return	none
 */
void mult_dev_led_set(u8 idx)
{
    mult_dev_led.repeatCount = idx;
    device_led_setup(mult_dev_led);
}

/**
 * @brief	BLE ADV LED indicate
 * @param	none
 * @return	none
 */
void led_ble_Adv_poll()
{
    if (pair_flag && (connect_ok == 0))
    {
        device_led_setup(adv_ble_led);
    }
    else
    {
        device_led_setup(reconn_ble_led);
    }
}

/**
 * @brief	2.4G ADV LED indicate
 * @param	none
 * @return	none
 */
void led_2p4_Adv_poll()
{
    if (pair_flag)
    {
        device_led_setup(adv_24g_led);
    }
    else
    {
        device_led_setup(reconn_24g_led);
    }
}


/**
 * @brief       This function set ota ready led 
 * @return      
 * @note        
 */
void led_ota_ready_set(void)
{
    device_led_setup(ota_ready_24g_led);
}

/**
 * @brief	Low battery alarm LED indicate
 * @param	none
 * @return	none
 */
void led_bat_lvd()
{
    device_led_setup(bat_lvd_led);
}

/**
 * @brief	BLE connected LED indicate
 * @param	none
 * @return	none
 */
void led_ble_ConnectedStatus()
{
    device_led_setup(connected_led);
}

/**
 * @brief	2.4G connected LED indicate
 * @param	none
 * @return	none
 */
void led_24g_ConnectedStatus()
{
    device_led_setup(connected_led);
}

/**
 * @brief	LED initial
 * @param	none
 * @return	none
 */
void led_hw_init()
{
	if(fun_mode == RF_1M_BLE_MODE)
	{
		device_led_init(PIN_BLE_LED, LED_ON);
	}
	else if(fun_mode == RF_2M_2P4G_MODE)
	{
    device_led_init(PIN_24G_LED, LED_ON);
	}
}

u8 kb_led_status;

/**
 * @brief	NumLock LED display
 * @param	status  0:OFF, 1:ON
 * @return	none
 */
void led_num_set(u8 status)
{
#if HAS_NUM_LED
	gpio_set_output_en(GPIO_LED_NUM, status);
	gpio_write(GPIO_LED_NUM,status);
#endif
}

/**
 * @brief	CapsLock LED display
 * @param	status  0:OFF, 1:ON
 * @return	none
 */
void led_caps_set(u8 status)
{
#if HAS_CAPS_LED
	gpio_set_output_en(GPIO_LED_CAP, status);
	gpio_write(GPIO_LED_CAP,status);
#endif
}

/**
 * @brief	ScrollLock LED display
 * @param	status  0:OFF, 1:ON
 * @return	none
 */
void led_scroll_set(u8 status)
{
#if HAS_SCROLL_LED
	gpio_write(GPIO_LED_SCR,status);
#endif
}

#endif

