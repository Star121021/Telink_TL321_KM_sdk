/********************************************************************************************************
 * @file    app.h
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
#ifndef VENDOR_APP_H_
#define VENDOR_APP_H_

#include "tl_common.h"
#include "drivers.h"
#include "stack/ble/ble.h"

#include "app_2p4_rf.h"
#include "app_usb.h"
#include "application/usbstd/usb.h"

typedef struct{ //The length has to be a multiple of 4!!!
	u32  mac_addr;			//00~03 device id
	
	u32  manufacturer_addr;	//04~07

	u16  vendor_id;			//08-09
	u16  prodct_id;			//0A-0B

	u8	 rssi_threshold;	//0C
	u8   paring_limit_t;	//0D manual_paring_time_set
	u8	 internal_cap;		//0E
	u8	 support_type;		//0F
	
	u8   tx_power_emi;		//10
	u8   access_code_type;	//11  0xff: MAC is converted to access code, 1: MAC is used directly as access code
	u16  rf_id;    			//12-13

#if (AES_METHOD==1)
	u8  encKey[16];     	//14-23 AES_128 public key, 16 bytes
#endif
} custom_cfg_t;
extern custom_cfg_t user_config;

extern u8 emi_flag;
extern s16 x_smoother;
extern s16 y_smoother;

extern volatile int rx_fail;
extern volatile u8 host_channel;
extern u32 pair_accesscode;
extern volatile int rf_pair_enable;
extern u8 * raw_pkt;

typedef enum
{
    POWER_ON_ANA = 0,
    DEEP_SLEEP_ANA = 1,
    MODE_CHANGE_REBOOT_ANA = 2,
    BLE_PAIR_REBOOT_ANA_AAA = 3,
    CONN_PARAM_FAIL_REBOOT_ANA = 4,
    CLEAR_FLAG_ANA = 5,
    MUTI_DEVICE_REBOOT_ANA = 6,
    MODE_CHANGE_TO_CHARGING_REBOOT_ANA = 7,
    MODE_CHANGE_TO_USB_REBOOT_ANA = 8,
    EMI_TEST_OVER = 9,
    OTA_STOP = 10,
} ANA_STATUS;

typedef enum
{
   NORMAL_KB_DATA_TYPE = 1,
   MOUSE_DATA_TYPE = 2,
   CONSUME_DATA_TYPE = 3,
   SYSTEM_DATA_TYPE = 4,
}USB_DATA_TYPE_ENUM;


#define USB_FIFO_NUM      8
#undef  USB_FIFO_MAX_LEN
#define USB_FIFO_MAX_LEN  9
typedef struct
{
	u8 fifo[USB_FIFO_NUM][USB_FIFO_MAX_LEN];
	u8 wptr;
	u8 rptr;
}USB_FIFO_DATA_S;
extern USB_FIFO_DATA_S  usb_fifo_aaa;

typedef struct
{
	u8 type;
	u8 buf[USB_FIFO_MAX_LEN-1];
}USB_DATA_S;

#define RF_RX_FIFO_NUM		32
#define RF_RX_FIFO_MAX_LEN	64
typedef struct
{
	u8 fifo[RF_RX_FIFO_NUM][RF_RX_FIFO_MAX_LEN];
	u8 wptr;
	u8 rptr;
}RF_RX_FIFO_DATA_S;

extern my_fifo_t  tx_rf_fifo;

/**
 * @brief        user initialization when MCU power on or wake_up from deepSleep mode
 * @param[in]    none
 * @return      none
 */

void user_init_normal(void);

/**
 * @brief        user initialization when MCU wake_up from deepSleep_retention mode
 * @param[in]    none
 * @return      none
 */
void user_init_deepRetn(void);


/**
 * @brief     BLE main idle loop
 * @param[in]  none.
 * @return     none.
 */
int main_idle_loop (void);


/**
 * @brief     BLE main loop
 * @param[in]  none.
 * @return     none.
 */
void main_loop (void);


/**
 * @brief      BLE controller event handler call-back.
 * @param[in]  h       event type
 * @param[in]  p       Pointer point to event parameter buffer.
 * @param[in]  n       the length of event parameter.
 * @return
 */
int app_controller_event_callback (u32 h, u8 *p, int n);


/**
 * @brief      BLE host event handler call-back.
 * @param[in]  h       event type
 * @param[in]  para    Pointer point to event parameter buffer.
 * @param[in]  n       the length of event parameter.
 * @return
 */
int app_host_event_callback (u32 h, u8 *para, int n);


/**
 * @brief      BLE GATT data handler call-back.
 * @param[in]  connHandle     connection handle.
 * @param[in]  pkt             Pointer point to data packet buffer.
 * @return
 */
int app_gatt_data_handler (u16 connHandle, u8 *pkt);


/**
 * @brief      flash protection operation, including all locking & unlocking for application
 *                handle all flash write & erase action for this demo code. use should add more more if they have more flash operation.
 * @param[in]  flash_op_evt - flash operation event, including application layer action and stack layer action event(OTA write & erase)
 *                attention 1: if you have more flash write or erase action, you should should add more type and process them
 *                attention 2: for "end" event, no need to pay attention on op_addr_begin & op_addr_end, we set them to 0 for
 *                                stack event, such as stack OTA write new firmware end event
 * @param[in]  op_addr_begin - operating flash address range begin value
 * @param[in]  op_addr_end - operating flash address range end value
 *                attention that, we use: [op_addr_begin, op_addr_end)
 *                e.g. if we write flash sector from 0x10000 to 0x20000, actual operating flash address is 0x10000 ~ 0x1FFFF
 *                        but we use [0x10000, 0x20000):  op_addr_begin = 0x10000, op_addr_end = 0x20000
 * @return     none
 */
void app_flash_protection_operation(u8 flash_op_evt, u32 op_addr_begin, u32 op_addr_end);

/**
 * @brief      This function is the battery power check
 * @param[in]  alarm_vol_mv   : low battery alarm
 * @return
 */
 void user_battery_power_check(u16 alarm_vol_mv);

u8 kb_data_handle(u8 *buf);

extern void usb_host_cmd_proc(void);

void clear_pair_enable_flag(void);

void check_first_normal_data(void);
void custom_init(void);
void public_ui_init(void);
_attribute_ram_code_sec_ u8 rf_pair_response(rf_packet_t *p_rf_rx_data);
_attribute_ram_code_sec_ u8 rf_km_data_repsonse(rf_packet_t *p_rf_rx_data, u8 hw_crc_ok, u8 pipe);
extern void usb_host_cmd_proc(void);

#endif /* VENDOR_APP_H_ */
