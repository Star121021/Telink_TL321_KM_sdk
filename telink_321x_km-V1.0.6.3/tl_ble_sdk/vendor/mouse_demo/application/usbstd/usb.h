/********************************************************************************************************
 * @file    usb.h
 *
 * @brief   This is the header file for Telink RISC-V MCU
 *
 * @author  Driver Group
 * @date    2019
 *
 * @par     Copyright (c) 2019, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#pragma once
/* Enable C linkage for C++ Compilers: */
#if defined(__cplusplus)
extern "C" {
#endif

#include "usbdesc.h"


enum {
    //  3000 ms
    USB_TIME_BEFORE_ALLOW_SUSPEND = (3000*1000),
};

enum {
    USB_IRQ_SETUP_REQ = 0,
    USB_IRQ_DATA_REQ,
};


// telink usb report ctrl command. used mixed with USB_AUD_PLAY_PAUSE...
enum{
    USB_REPORT_NO_EVENT     = 0xf0,
    USB_REPORT_RELEASE      = 0xff,
};

typedef enum {
    USB_DEVICE_IDLE,
    USB_DEVICE_CONFIGURED,
    USB_DEVICE_SUSPEND,
    USB_DEVICE_DISCONNECT,
    USB_DEVICE_UNPLUG,
} usb_device_status_e;

extern unsigned char g_usb_config;
#if (USB_MIC_ENABLE)
extern unsigned char usb_alt_intf[USB_INTF_MAX];
static inline int usb_mic_is_enable(void){
    return usb_alt_intf[USB_INTF_MIC];
}
#endif

extern unsigned char usb_just_wakeup_from_suspend;
extern unsigned char usb_has_suspend_irq;
extern unsigned char edp_toggle[8];
extern volatile unsigned char g_usb_device_status;
extern volatile unsigned char g_usb_pc_status;
extern volatile unsigned char g_usb_sleep_flag;

/**
 * @brief   This function servers to enable USB manual interrupt(in auto interrupt mode, USB device would be USB printer device).
 * @return  none
 */
void usb_init(void);

#ifndef     USB_SOFTWARE_CRC_CHECK
#define     USB_SOFTWARE_CRC_CHECK      0
#endif

#define MS_VENDORCODE            'T'    //This must match the char after the "MSFT100"
#define STRING_MSFT              "MSFT100T"

#define MS_OS_DESCRIPTOR_ENABLE        0//1.1or 2.0


u8 usb_device_status_update(void);
void usb_init_interrupt(void);
void usb_handle_irq(void);

void usb_cdc_irq_data_process(void);

void usb_get_vendor_out_data(void);
void usb_get_ota_out_data(void);

/* Disable C linkage for C++ Compilers: */
#if defined(__cplusplus)
}
#endif

