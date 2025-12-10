#include "app_ui.h"


#if BLT_APP_LED_ENABLE

typedef enum
{
	BAT_LVD_LED_PRIORITY,
	CONN_LED_PRIORITY,
	DPI_LED_PRIORITY,
	RECONN_LED_PRIORITY,
	MODE_LED_PRIORITY,
	OTA_LED_PRIORITY,
	ADV_LED_PRIORITY,
} LED_CFG_ENUM_AAA;//led priority enum 

_attribute_data_retention_ led_cfg_t dpi_led = {250, 250, 1, DPI_LED_PRIORITY};
const led_cfg_t adv_24g_led = {150,	150,	1,	ADV_LED_PRIORITY};
const led_cfg_t adv_ble_led = {150,	150,	1,	ADV_LED_PRIORITY};

const led_cfg_t bat_lvd_led = {125,	875,   1,	BAT_LVD_LED_PRIORITY};

const led_cfg_t mod_24_led =	{500,	500,	1,	MODE_LED_PRIORITY};
const led_cfg_t mod_ble_led = {500,	500,	2,	MODE_LED_PRIORITY};

const led_cfg_t reconn_24g_led = {1000, 1000,	1,	RECONN_LED_PRIORITY};
const led_cfg_t reconn_ble_led = {1000, 1000,	1,	RECONN_LED_PRIORITY};

const led_cfg_t ota_ready_24g_led = {250, 250,	1,	OTA_LED_PRIORITY};


/**
 * @brief       This function set  dpi led
 * @param[in]   idx	- dpi value
 * @return      
 * @note        
 */
void dpi_led_set(u8 idx)
{
    dpi_led.repeatCount = idx;//repeat count
    device_led_setup(dpi_led); //dpi led cfg
}


/**
 * @brief       This function set ota ready led 
 * @return      
 * @note        
 */
void led_ota_ready_set()
{
    device_led_setup(ota_ready_24g_led);
}


/**
 * @brief       This function  poll ble adv led
 * @return      
 * @note        
 */
void led_ble_Adv_poll(void)
{
    if (pair_flag)
    {
        device_led_setup(adv_ble_led);
    }
    else
    {
        device_led_setup(reconn_ble_led);
    }
}


/**
 * @brief       This function poll 24g adv led
 * @return      
 * @note        
 */
void led_2p4_Adv_poll(void)
{
    if (pair_flag)//if pair flag is 1
    {
        device_led_setup(adv_24g_led);//set adv led
    }
    else
    {
        device_led_setup(reconn_24g_led);//set reconn led
    }
}


/**
 * @brief       This function set led_bat_lvd mode
 * @return      
 * @note        
 */
void led_bat_lvd(void)
{
    device_led_setup(bat_lvd_led);
}


/**
 * @brief       This function init led hardware
 * @return      
 * @note        
 */
void led_hw_init(void)
{
    if (fun_mode == RF_1M_BLE_MODE)
    {
        printf("ble led init");
        device_led_init(BLE_LED, LED_ON_HW);
    }
    else if(fun_mode == RF_2M_2P4G_MODE)
    {
        printf("2.4g led init");
        device_led_init(D24G_LED, LED_ON_HW);
    }
}

#endif



