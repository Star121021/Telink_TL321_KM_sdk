/********************************************************************************************************
 * @file    usbmouse_i.h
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


#include "../usbstd/usb.h"
/*
#include "../../usbhw.h"
*/
//#include "../../vendor/common/default_config.h"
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
static const USB_Descriptor_HIDReport_Datatype_t mouse_report_desc[] = 
{
	//mouse report in
	0x05, 0x01,  // Usage Page (Generic Desktop)
	0x09, 0x02,  // Usage (Mouse)
	0xA1, 0x01,  // Collection (Application)
	0x85, 0x01,  // Report Id
	0x09, 0x01,  //   Usage (Pointer)
	0xA1, 0x00,  //   Collection (Physical)
	0x05, 0x09,  //  Usage Page (Buttons)
	0x19, 0x01,  //  Usage Minimum (01) - Button 1
	0x29, 0x05,  //  Usage Maximum (03) - Button 3
	0x15, 0x00,  //  Logical Minimum (0)
	0x25, 0x01,  //  Logical Maximum (1)
	0x75, 0x01,  //  Report Size (1)
	0x95, 0x05,  //  Report Count (3)
	0x81, 0x02,  //  Input (Data, Variable, Absolute) - Button states
	0x75, 0x03,  //  Report Size (5)
	0x95, 0x01,  //  Report Count (1)
	0x81, 0x01,  //  Input (Constant) - Padding or Reserved bits

	0x05, 0x01, 	 //  Usage Page (Generic Desktop Control)
	0x09, 0x30,  // Usage (X)
	0x09, 0x31,  // Usage (Y)


	0x16, 0x01, 0x80, //  LOGICAL_MINIMUM(0)
	0x26, 0xff, 0x7f,
	0x75, 0x10, //	Report Size (16)
	0x95, 0x02, //	Report Count (2)
	0x81, 0x06, //	Input (Data, Variable, Relative)


	//0x05,0x01,			 //  Usage Page (Generic Desktop Control)
	0x09, 0x38, 		 //  Usage (Wheel)
	0x15, 0x81, 		 //  Logical Minimum (-4)
	0x25, 0x7F, 		 //  Logical Maximum (3)
	0x75, 0x08, 		 //  Report Size (3)
	0x95, 0x01, 		 //  Report Count (1)
	0x81, 0x06, 		 //  Input (Data, Variable, Relative)

#if 0
	0x05,0x0c,			// Usage Page(Consumer)
	0x0a,0x38,0x02, 	// Usage (AC Pan) tilt
	0x15,0x81,			//	Logical Minimum (-128)
	0x25,0x7F,			//	Logical Maximum (127)
	0x75,0x08,			//	Report Size (8)
	0x95,0x01,			//	Report Count (3)
	0x81,0x06,			// Input (Data, Variable, Relative)
#endif

	0xC0,		  //   End Collection
	0xC0,		  // End Collection

    /*******************consume report=25************************/
    0x05, 0x0C, // Usage Page (Consumer)
    0x09, 0x01, // Usage (Consumer Control)
    0xA1, 0x01, // Collection (Application)
    0x85, 0x02, // Report Id
    0x75, 0x10, //global, report size 16 bits
    0x95, 0x01, //global, report count 1
    0x15, 0x01, //global, min  0x01
    0x26, 0x8c, 0x02, //global, max  0x28c
    0x19, 0x01, //local, min   0x01
    0x2a, 0x8c, 0x02, //local, max    0x28c
    0x81, 0x00, //main, input data varible, absolute
    0xc0,       //main, end collection

    /*******************system power report=33************************/
    0x05, 0x01, //gobal,  USAGE_PAGE 1 (Generic Desktop)
    0x09, 0x80, //local, usage ID 0x80 system control
    0xa1, 0x01, //main conllection
    0x85, 0x03, //global report ID 0x4

    0x09, 0x82, //local usage ID 0x82 system sleep
    0x09, 0x81, //local usage ID 0x81 system power down
    0x09, 0x83, //local usage ID 0x83 system wakeup

    0x15, 0x00, //global min 01
    0x25, 0x01, //gobal, max 3
    0x19, 0x01, //Usage Minimum (01) - Button 1
    0x29, 0x03, //Usage Maximum (03) - Button 3

    0x75, 0x01, //global, report size 2
    0x95, 0x03, //report count  1
    0x81, 0x02, //main, input data, var, abs, No Prefer, NULL state
    //0x75, 0x03,  //Report Size (5)
    0x95, 0x05, //Report Count (1)
    0x81, 0x01, //Input (Constant) - Padding or Reserved bits

    0xc0,       //end of collection

    /*******************user define input************************/
    0x06, 0x00, 0xff,   // Usage Page (Vendor-defined),
    0x09, 0x00, // USAGE ()
    0xa1, 0x01, // Collection (Application),
    0x85, CUSTOM_OUTPUT_REPORT_ID,  // Report ID (5)
    0x09, 0x00, // Usage,
    0x15, 0x00, // Logical Minimum (0),
    0x26, 0xff, 0x00,       // Logical Maximum (1),
    0x75, 0x08, // Report Size (8),
    0x95, 0x07, // Report Count (7),
    0x81, 0x02, // Input
    0x09, 0x01,
    0x91, 0x02, // Output (Data, Variable, Absolute)
    0x09, 0x02,
    0xB1, 0x02, // feature (Data, Variable, Absolute)
    0xc0,   // END_COLLECTION
    
    /*******************user define output************************/
    0x06, 0x01, 0xff, // Usage Page (Vendor-defined),
    0x09, 0x00, // USAGE ()
    0xa1, 0x01, // Collection (Application),
    0x85, CUSTOM_INPUT_REPORT_ID,   // Report ID (4)
    0x09, 0x01, // Usage,
    0x15, 0x00, // Logical Minimum (0),
    0x26, 0xff, 0x00,   // Logical Maximum (255),
    0x75, 0x08, // Report Size (8),
    0x95, 0x07, // Report Count (7),
    0x81, 0x02, // Input
    0x09, 0x01,
    0x91, 0x02, // Output (Data, Variable, Absolute)
    0x09, 0x02,
    0xB1, 0x02, // feature (Data, Variable, Absolute)
    0xc0,   // END_COLLECTION
};

static inline unsigned char* usbmouse_get_report_desc(void) {
    return (unsigned char*)(unsigned int)(mouse_report_desc);
}

static inline unsigned short usbmouse_get_report_desc_size(void) {
    return sizeof(mouse_report_desc);
}

