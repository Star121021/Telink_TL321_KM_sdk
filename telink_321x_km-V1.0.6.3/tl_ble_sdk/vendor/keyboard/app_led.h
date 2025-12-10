/********************************************************************************************************
 * @file    app_ui.h
 *
 * @brief   This is the header file for BLE SDK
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
#ifndef APP_LED_H_
#define APP_LED_H_



/**
 * @brief       This function set  dpi led
 * @param[in]   idx	- dpi value
 * @return      
 * @note        
 */
void dpi_led_set(u8 idx);

/**
 * @brief       This function set ota ready led 
 * @return      
 * @note        
 */
void led_ota_ready_set();


/**
 * @brief       This function  poll ble adv led
 * @return      
 * @note        
 */
void led_ble_Adv_poll(void);


/**
 * @brief       This function poll 24g adv led
 * @return      
 * @note        
 */
void led_2p4_Adv_poll(void);


/**
 * @brief       This function set led_bat_lvd mode
 * @return      
 * @note        
 */
void led_bat_lvd(void);

/**
 * @brief       This function init led hardware
 * @return      
 * @note        
 */
void led_hw_init(void);


#endif /* APP_UI_H_ */
