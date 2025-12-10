/********************************************************************************************************
 * @file	usbmouse_i.h
 *
 * @brief	This is the header file for BLE SDK
 *
 * @author	BLE GROUP
 * @date	2020.06
 *
 * @par     Copyright (c) 2020, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *          All rights reserved.
 *
 *          Redistribution and use in source and binary forms, with or without
 *          modification, are permitted provided that the following conditions are met:
 *
 *              1. Redistributions of source code must retain the above copyright
 *              notice, this list of conditions and the following disclaimer.
 *
 *              2. Unless for usage inside a TELINK integrated circuit, redistributions
 *              in binary form must reproduce the above copyright notice, this list of
 *              conditions and the following disclaimer in the documentation and/or other
 *              materials provided with the distribution.
 *
 *              3. Neither the name of TELINK, nor the names of its contributors may be
 *              used to endorse or promote products derived from this software without
 *              specific prior written permission.
 *
 *              4. This software, with or without modification, must only be used with a
 *              TELINK integrated circuit. All other usages are subject to written permission
 *              from TELINK and different commercial license may apply.
 *
 *              5. Licensee shall be solely responsible for any claim to the extent arising out of or
 *              relating to such deletion(s), modification(s) or alteration(s).
 *
 *          THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 *          ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 *          WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 *          DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDER BE LIABLE FOR ANY
 *          DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 *          (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 *          LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 *          ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *          (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 *          SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 *******************************************************************************************************/
#pragma once

#include "../usbstd/usb.h"
#include "../../app_usb.h"


/** HID class report descriptor. This is a special descriptor constructed with values from the
 *  USBIF HID class specification to describe the reports and capabilities of the HID device. This
 *  descriptor is parsed by the host and its contents used to determine what data (and in what encoding)
 *  the device will send, and what it may be sent back from the host. Refer to the HID specification for
 *  more details on HID report descriptors.
 */
/* debug note: */
/*
 0x85, 0x01, //Report ID (1) keyboard
 0x85, 0x02, //report ID 02 mouse
 */
static const USB_Descriptor_HIDReport_Datatype_t usb_ota_report_desc[] = {

#if USB_OTA_ENABLE
    /******************* usb ota ************************/
    0x06, 0xEF, 0xff,  //global usage page
    0x09, 0x00,  //usage undefined
    0xa1, 0x01,  //main collection
    0x85, USB_OTA_REPORT_ID, //global report ID 0x6
    0x15, 0x00,  //LOGICAL_MINIMUM (0)
    0x26, 0xff, 0x00, //LOGICAL_MAXIMUM (255)
    0x95, (USB_OTA_LENGTH-1),   //Report Count (32) //MTU_SIZE=23
    0x75, 0x08,  //Report Size (8)
    0x09, 0x01,
    0x81, 0x02,  //INPUT (Data,Var,Abs)
    0x09, 0x02,
    0x91, 0x02,  //Output (Data, Variable, Absolute)
    0x09, 0x03,
    0xB1, 0x02,  //feature (Data, Variable, Absolute)
    0xc0,    //main, end collection
#endif

#if 0//D24G_OTA_ENABLE
    /*******************user define input************************/
    0x06, 0x02, 0xff, // Usage Page (Vendor-defined),
    0x09, 0x00, // USAGE ()
    0xa1, 0x01, // Collection (Application),
    0x85, D24G_OTA_REPORT_ID,   // Report ID (7)
    0x09, 0x00, // Usage,
    0x15, 0x00, // Logical Minimum (0),
    0x26, 0xff, 0x00,   // Logical Maximum (1),
    0x75, 0x08, // Report Size (8),
    0x95, (D24G_OTA_LENGTH-1), // Report Count (7),
    0x81, 0x02, // Input
    0x09, 0x01,
    0x91, 0x02, // Output (Data, Variable, Absolute)
    0x09, 0x02,
    0xB1, 0x02, // feature (Data, Variable, Absolute)
    0xc0,   // END_COLLECTION
#endif
};

static inline unsigned char* usb_ota_get_report_desc(void)
{
	return (unsigned char*) (usb_ota_report_desc);
}

static inline unsigned short usb_ota_get_report_desc_size(void)
{
	return sizeof(usb_ota_report_desc);
}

