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
#ifndef APP_UI_H_
#define APP_UI_H_

#include "tl_common.h"
#include "drivers.h"
#include "stack/ble/ble.h"
#include "application/usbstd/usb.h"


#include "app.h"
#include "app_att.h"
#include "app_2p4.h"
#include "app_2p4_rf.h"
#include "application/usbstd/usb.h"
#include "app_led.h"
#include "app_usb.h"
#include "app_emi.h"


#define TEST_SENSOR_PRINT_ENABLE   0

//////////////////////////////////////////////////////////////////////
#define MS_BTN_LEFT 	0X01
#define MS_BTN_RIGHT 	0X02
#define MS_BTN_MIDDLE 	0X04
#define MS_BTN_K4 		0X08
#define MS_BTN_K5 		0X10

#define MS_BTN_DPI     0X20
#define MS_BTN_BLE_SWITCH     0X40
#define MS_BTN_CPI 		0X80
#define MS_BTN_DOUBLE_LEFT 		0X100
#define MS_BTN_DEVICE_1 0x200
#define MS_BTN_DEVICE_2 0x400
#define MS_BTN_DEVICE_3 0x800
#define MS_BTN_DEVICE_4 0x1000
#define MS_BTN_REPORT_RATE 	0X2000
#define MS_BTN_AUTO_DRAW 0x8000


extern u8 mac_public[];
extern u8 mac_random_static[];

extern u8 fun_mode;
extern u32 loop_cnt;
extern u8 suspend_wake_up_enable;
extern u16 conn_interval;
extern unsigned char time_flag;
typedef enum
{
    RF_1M_BLE_MODE = 0,
    RF_2M_2P4G_MODE = 1,
    WIRED_USB_MODE = 2,
}APP_FUN_MODE;



typedef enum
{
	POWER_ON_ANA = 0,
    LOW_POWER_OFF_SLEEP = 1,
    D24G_PAIR_TIMEOUT_SLEEP=2,
    D24G_RECONNECT_TIMEOUT_SLEEP=3 ,
    D24G_CONNECT_NO_ACTIVE_TIMEOUT_SLEEP=4,
    BLE_PAIR_TIMEOUT_SLEEP=5,
    BLE_RECONNECT_TIMEOUT_SLEEP=6,
    BLE_CONNECT_NO_ACTIVE_TIMEOUT_SLEEP=7,
    BLE_HOST_POWER_OFF_SLEEP=8,
    MUTI_DEVICE_REBOOT_ANA = 9,
}SLEEP_REASON_ENUM;


typedef struct{
    u8 report_id;//no use
	u8 btn;
	s16 x;
	s16 y;
	s8 z_wheel;
	s8 t_wheel;
} mouse_data_t;

typedef struct
{
    u32 dongle_id; //4
    u8 key[12];//12
    u8 slave_mac_addr[4];//4
    u8 mode;
    u8 mast_id;
    u16 temp1; //24
    u8  temp2[8]; //32
} ST_FLASH_DEV_INFO;

extern ST_FLASH_DEV_INFO flash_dev_info;
extern int dev_info_idx;
#define SAVE_MAX_IN_FLASH       32

#define MAX_REPORT_RATE_INDEX    4
typedef struct{
	u8 cpi_index;
	u8 report_rate_index;
	u8 rsv[2];
} mouse_param_t;
extern mouse_param_t ms_param_save;
extern int idx_mouse_param;
extern u32 flash_sector_mouse_param;

extern unsigned char usb_mouse_report_proto;
extern u8 device_status;
extern u8 active_disconnect_reason;
void pp_timer0_init(void);
void pp_timer0_irq_handler(void);

#if 1
/**
 * @brief   read flash information
 * @param[in]   s_addr    - the access address of flash.
 * @param[in]   len     - the length(in byte, must be above 0) of content needs to read out from the page.
 * @param[out]  d_addr     - the start address of the buffer(ram address). 
 * @return  The offset address of the last data
 */

extern 	int flash_info_load(u32 s_addr, u8 *d_addr,  int len);
/**
 * @brief   save data to flash
 * @param[in]   addr    - the base address of flash.
 * @param[in]   len     - the length(in byte, must be above 0) of content needs to read out from the page.
 * @param[in]   buf     - data  buffer(ram address)
 * @param[in,out]  offset     - The offset address of the last data
 * @return  1: success  ,other: fail
 */

extern  int save_data_to_flash(unsigned long addr, int len, unsigned char * buf, int * offset);
#endif
/**
 * @brief	   Common UI initialization functions for BLE .2.4G ,USB
 * @param[in]	0: power on   1:wake up  from deep retention 
 * @return		one
 */

void public_ui_init(int deepRetWakeUp);
/**
 * @brief   Simulate mouse data
 * @param[in,out]  x     - x data(ram address).

 * @param[in,out]  y     - y data(ram address)
 * @return  1: success 
 */

u8  Draw_a_square_test(signed short *x,signed short *y);

#define SENSOR_OP_READ_DATA		BIT(0)

#define SENSOR_OP_SET_CPI		BIT(1)

	

extern int auto_draw_flag;
extern  int send_method;
extern  int sim_data_count;
extern  int  reportRate;
extern mouse_data_t  ms_data;
extern volatile int has_new_mouse_data;
//extern volatile int t_interval;
extern volatile int sensor_cnt;
extern volatile u8 sensor_is_ok;
extern volatile int has_sensor_other_op;

extern  u32 idle_count;
extern  u8 mode_pin_last_level;
extern  u32 tick_status;
extern u8 need_save_ms_para_flag;
extern  u8 last_vbus_status;
extern u8 vbus_status;
extern u32 lowBattDet_tick;
extern u8 need_enter_sleep;
extern u16 connected_handle;

_attribute_ram_code_ int key_scan(void);

/**
* @brief	   Mouse button processing function 
* @param[in]	none 
* @return		one
*/

void m_key_handle(void);
/**
* @brief	   get sensor  data 
* @param[in]	none 
* @return		one
*/

void app_pp_get_sensor_data(void);

void app_ble_get_sensor_data(void);

/**
* @brief       user initialization when MCU power on or wake_up from deepSleep mode
and process the data in the loop
* @param[in]    none
* @return      none
*/

void app_pp_normal_init(void);
/**
* @brief       in 2.4g mode， main loop
* @param[in]    none
* @return      none
*/

void app_pp_main_loop(void);
/**
* @brief        when mouse report rate change ，corresponding indicator light processing function
* @param[in]    none
* @return      none
*/

void app_pp_rp_led_display(int t);
/**
* @brief	    sensor initialization
* @param[in]	none
* @return		none   
*/

u8 OPTSensor_Init(void);
/**
* @brief	    get sensor data report
* @param[in]	x  - x buf ram address
* @param[in]	y  - y buf ram address
* @return		none   
*/

void  OPTSensor_motion_report(s16 *x,s16 *y);
/**
* @brief	    cpi/dpi set
* @param[in]	cpi    - cpi value
* @return		1 :susccess  
*/

int sensor_cpi_set(u16 cpi);
/**
* @brief	    sensor shut down 
* @param[in]	none
* @return		none   
*/

void sensor_Shutdown(void);
/**
* @brief	    sensor  main loop
* @param[in]	none
* @return		none   
*/

void sensor_loop(void);
/**
* @brief	   USB vbus check and  related processing
* @param[in]	none 
* @return		one
*/

void vbus_check(void);

/**
* @brief      sensor spi initialization
* @param[in]   none
* @return      none
*/


void sensor_hw_gspi_init(void);
/**
* @brief      get data from the scrolling wheel
* @param[in]   none
* @return      wheel count
*/

s8 wheel_get_value(void);
/**
* @brief       wheel module starts working
* @param[in]   none
* @return      none
*/

void wheel_start(void);
/**
* @brief	   device enter deep sleep
* @param[in]	reason - Reason for entering sleep
* @return		one
*/

void app_enter_sleep(u8 reason);
/**
* @brief       When there is a mouse action, this function is called to reset the idle count 
* @param[in]   none
* @return      none
*/

void reset_idle_status(void);
/**
* @brief       Calculate the time when the mouse is inactive
* @param[in]   none
* @return      none
*/

void idle_status_poll(void);

/**
 * @brief        battery check handle
 * @param[in]    none
 * @return      none
 */

void app_bat_check_handle(void);
/**
* @brief      Three modes of common UI
* @param[in]  none  

* @return     none
*/

void app_public_main_loop(void);
/**
* @brief      This function is usb init
* @param[in]  buf - mouse  data  

* @return     none
*/

void app_usb_init(void);
/**
* @brief      app ble main loop 
* @param[in]  none  

* @return     none
*/

void app_ble_loop(void);

void save_dev_info_flash(void);

void wheel_set_wakeup_level_suspend(u8 enable);

void btn_set_wakeup_level_suspend(u8 enable);

void sensor_set_wakeup_level_suspend(u8 enable);
_attribute_ram_code_sec_ void app_usb_mode_get_sensor(void);
extern void user_reboot(u8 reason);
extern void clear_pair_flag(void);
extern void set_pair_flag(void);

#endif /* APP_UI_H_ */
