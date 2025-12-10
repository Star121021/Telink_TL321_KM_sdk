/********************************************************************************************************
 * @file    app_usb.h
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
#ifndef APP_USB_H_
#define APP_USB_H_


#define USB_VENDOR_REPORT_ID                           6
#define USB_OTA_LENGTH                                 64
#define D24G_OTA_REPORT_ID                             7
#define D24G_OTA_LENGTH		                           24

#define FW_SECTOR_LENGTH		0X40000	//256k
#define USER_FW_ADDR			(FW_SECTOR_LENGTH - ota_program_offset)
#define START_UP_FLAG			(0x544c4e4b)

extern volatile unsigned char g_usb_device_status;
extern unsigned char usb_mouse_report_proto;

extern u8 need_enter_suspend_flag;
extern u8  usb_device_status;

typedef struct
{
    u32 bin_crc;
    u32 fw_version;
} OUTPUT_DEV_INFO;
extern OUTPUT_DEV_INFO output_dev_info;


typedef enum
{
	APP_DATA = 0,
	APP_DATA_TYPE_GET_VERSION,
	APP_DATA_TYPE_USB_OTA,
}APP_DATA_TYPE;


typedef struct{
	u8	report_id;
	u8 	opcode;
	u16	length;
	u8	dat[60];
}usb_data_t;

typedef struct{
	u16 adr_index;
	u8	data[16];
	u16 crc_16;
} ota_pdu16_t;

void app_usb_init(void);
void usb_ota_init(void);

void usb_main_loop(void);
void hid_ota_out_report_handle(u8 *data, u16 length);
void hid_vendor_out_report_handle(u8 *data, u16 length);

u8 adaptive_smoother(void);
u8 usb_data_handle(usb_data_t *p,u16 length);

int usb_mouse_hid_report(u8 report_id, unsigned char * p, u8 len);
int usb_keyboard_hid_report(unsigned char *data);
void usb_update_loop(void);

#endif /* APP_USB_H_ */
