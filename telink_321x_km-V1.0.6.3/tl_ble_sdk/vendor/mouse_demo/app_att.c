/********************************************************************************************************
 * @file    app_att.c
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
#include "tl_common.h"
#include "drivers.h"
#include "stack/ble/ble.h"

#include "app.h"
#include "app_att.h"
#include "app_ui.h"

const u8 device_inf[10]= "4.0.4.3_1";

#define CHAR_2_LEN  5//5
#define CHAR_16_LEN 19//19

#define  ATT_READ_AFTER_ENC   ATT_PERMISSIONS_ENCRYPT   //32

const u16 clientCharacterCfgUUID = GATT_UUID_CLIENT_CHAR_CFG;

const u16 reportRefUUID = GATT_UUID_REPORT_REF;

const u16 my_primaryServiceUUID = GATT_UUID_PRIMARY_SERVICE;

const u16 my_characterUUID = GATT_UUID_CHARACTER;

u8 publicInCCC[2] = {0, 0};

//GenericAccess Service ......................................................................
const u16 my_gapServiceUUID = SERVICE_UUID_GENERIC_ACCESS;

const u8 devNameChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_WRITE,
    GenericAccess_DeviceName_DP_H, 0,
    0x00, 0x2a,
};


const u16 my_appearance = DEVICE_APPEARANCE;
const u8 appearanceChar[5] =
{
    CHAR_PROP_READ,
    GenericAccess_Appearance_DP_H, 0x00,
    0x01, 0x2a,
};

gap_periConnectParams_t my_periConnParameters = {6, 6, 0x3c, 600};
const u8 ConnParametersChar[5] =
{
    CHAR_PROP_READ,
    CONN_PARAM_DP_H, 0x00,
    0x04, 0x2a,
};

//gatt Service ......................................................................

const u16 my_gattServiceUUID = SERVICE_UUID_GENERIC_ATTRIBUTE;

//device information Service ......................................................................
const u16 my_devServiceUUID = SERVICE_UUID_DEVICE_INFORMATION;


const u8	  my_PnPtrs [7] = {0x02, 0x8a, 0x24, 0x81, 0x56, 0x01, 0x00};//telink
//const u8   my_PnPtrs [] = {0x02, 0xac, 0x05, 0x20, 0x02, 0x01, 0x00};//nordic keyboard
//const u8  my_PnPtrs [] = {0x02, 0xac, 0x05, 0x2c, 0x02, 0x01, 0x00};//apple
//const u8  my_PnPtrs [] = {0x02, 0xac, 0x05, 0x4f, 0x02, 0x01, 0x00};//apple

const u8 PnPtrsChar[5] =
{
    CHAR_PROP_READ,
    DeviceInformation_pnpID_DP_H, 0x00,
    0x50, 0x2a,
};


//HID Service ......................................................................

const u16 my_hidServiceUUID	  = SERVICE_UUID_HUMAN_INTERFACE_DEVICE;
//const u16 hidIncludeUUID			= GATT_UUID_INCLUDE;

// Include attribute (Battery service)
//static u16 include[3] = {BATT_PS_H, BATT_LEVEL_INPUT_CCB_H, SERVICE_UUID_BATTERY};

u8 protocolMode = DFLT_HID_PROTOCOL_MODE;
const u8 protocolModeChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_WRITE_WITHOUT_RSP,
    HID_PROTOCOL_MODE_DP_H, 0x00,
    0x4E, 0x2a,
};



#if HID_MOUSE_ATT_ENABLE
static u8 reportMouseIn[6];
//static u8 reportMouseInCCC[2] = {0, 0};
static u8 reportRefMouseIn[2] = {REPORT_ID_MOUSE_INPUT_AAA, HID_REPORT_TYPE_INPUT };
const u8 reportMouseInChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_NOTIFY,
    HID_MOUSE_REPORT_INPUT_DP_H, 0x00,
    0x4D, 0x2a,
};


static u8 bootMouseInReport;
//static u8 bootMouseInReportCCC[2] = {0, 0};
const u8 bootMouseInChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_NOTIFY,
    HID_BOOT_MOUSE_REPORT_INPUT_DP_H, 0x00,
    0x33, 0x2a,
};

#endif




const u8 hidReportMapChar[5] =
{
    CHAR_PROP_READ,
    HID_REPORT_MAP_DP_H, 0x00,
    0x4B, 0x2a,
};


const u8 hidInformation[] =
{
    0x11, 0x01,			   // bcdHID (USB HID version)
    0x00,									   // bCountryCode
    0x01 									   // Flags
};

const u8 hidinformationChar[5] =
{
    CHAR_PROP_READ,
    HID_INFORMATION_DP_H, 0x00,
    0x4A, 0x2a,
};

static u8 controlPoint;
const u8 hidCtrlPointChar[5] =
{
    CHAR_PROP_WRITE_WITHOUT_RSP,
    HID_CONTROL_POINT_DP_H, 0x00,
    0x4C, 0x2a,
};


static const u8 reportMap[] =
{
#if HID_KEYBOARD_ATT_ENABLE
        //keyboard report in
        0x05, 0x01,  // Usage Pg (Generic Desktop)
        0x09, 0x06,  // Usage (Keyboard)
        0xA1, 0x01,  // Collection: (Application)
        0x85, HID_REPORT_ID_KEYBOARD_INPUT,  // Report Id (keyboard)
        //
        0x05, 0x07,  // Usage Pg (Key Codes)
        0x19, 0xE0,  // Usage Min (224)  VK_CTRL:0xe0
        0x29, 0xE7,  // Usage Max (231)  VK_RWIN:0xe7
        0x15, 0x00,  // Log Min (0)
        0x25, 0x01,  // Log Max (1)
        //
        // Modifier byte
        0x75, 0x01,  // Report Size (1)   1 bit * 8
        0x95, 0x08,  // Report Count (8)
        0x81, 0x02,  // Input: (Data, Variable, Absolute)
        //
        // Reserved byte
        0x95, 0x01,  // Report Count (1)
        0x75, 0x08,  // Report Size (8)
        0x81, 0x01,  // Input: (Constant)
    
        //keyboard output
        //5 bit led ctrl: NumLock CapsLock ScrollLock Compose kana
        0x95, 0x05, //Report Count (5)
        0x75, 0x01, //Report Size (1)
        0x05, 0x08, //Usage Pg (LEDs )
        0x19, 0x01, //Usage Min
        0x29, 0x05, //Usage Max
        0x91, 0x02, //Output (Data, Variable, Absolute)
        //3 bit reserved
        0x95, 0x01, //Report Count (1)
        0x75, 0x03, //Report Size (3)
        0x91, 0x01, //Output (Constant)
    
        // Key arrays (6 bytes)
        0x95, 0x06,  // Report Count (6)
        0x75, 0x08,  // Report Size (8)
        0x15, 0x00,  // Log Min (0)
        0x25, 0xF1,  // Log Max (241)
        0x05, 0x07,  // Usage Pg (Key Codes)
        0x19, 0x00,  // Usage Min (0)
        0x29, 0xf1,  // Usage Max (241)
        0x81, 0x00,  // Input: (Data, Array)
    
        0xC0,             // End Collection
    
        //consumer report in
        0x05, 0x0C,   // Usage Page (Consumer)
        0x09, 0x01,   // Usage (Consumer Control)
        0xA1, 0x01,   // Collection (Application)
        0x85, HID_REPORT_ID_CONSUME_CONTROL_INPUT,   //  Report Id
        0x75, 0x10,     //global, report size 16 bits
        0x95, 0x01,     //global, report count 1
        0x15, 0x01,     //global, min  0x01
        0x26, 0x8c, 0x02, //global, max  0x28c
        0x19, 0x01,     //local, min   0x01
        0x2a, 0x8c, 0x02, //local, max    0x28c
        0x81, 0x00,     //main,  input data varible, absolute
        0xc0,         //main, end collection
    
#endif

#if HID_MOUSE_ATT_ENABLE
	
	/*******************mouse report=66************************/
		0x05, 0x01,  // Usage Page (Generic Desktop)
		0x09, 0x02,  // Usage (Mouse)
		0xA1, 0x01,  // Collection (Application)
		0x85, REPORT_ID_MOUSE_INPUT_AAA,  // Report Id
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
		0x05, 0x0c,
		0x0a, 0x38,02,	 //ac pan
		0x75, 0x08, 	//	Report Size
		0x95, 0x01, 	//	Report Count
		0x81, 0x06,
#endif		
		0xC0,		  //   End Collection
		0xC0,		  // End Collection
	   
#endif
};

#if HID_KEYBOARD_ATT_ENABLE
const u16 hidbootKeyInReportUUID = CHARACTERISTIC_UUID_HID_BOOT_KEY_INPUT;
static u8 bootKeyInReport[8] = {0, 0};
static u8 bootKeyInReportCCC[2] = {0, 0};
const u8 bootKeyInChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_NOTIFY | CHAR_PROP_WRITE,
    HID_BOOT_KB_REPORT_INPUT_DP_H, 0x00,
    0x22, 0x2a,
};

const u16 hidbootKeyOutReportUUID = CHARACTERISTIC_UUID_HID_BOOT_KEY_OUTPUT;
static u8 bootKeyOutReport;
const u8 bootKeyOutChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_WRITE_WITHOUT_RSP | CHAR_PROP_WRITE,
    HID_BOOT_KB_REPORT_OUTPUT_DP_H, 0x00,
    0x32, 0x2a,
};

static u8 reportConsumerControlIn[2];
static u8 reportConsumerControlInCCC[2] = {0, 0};
static u8 reportRefConsumerControlIn[2] = { HID_REPORT_ID_CONSUME_CONTROL_INPUT, HID_REPORT_TYPE_INPUT };
const u8 reportConsumerChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_NOTIFY | CHAR_PROP_WRITE,
    HID_CONSUME_REPORT_INPUT_DP_H, 0x00,
    0x4D, 0x2a,
};

u8 reportKeyIn[8];
u8 reportKeyInCCC[2] = {0, 0};
static u8 reportRefKeyIn[2] = {HID_REPORT_ID_KEYBOARD_INPUT, HID_REPORT_TYPE_INPUT };
const u8 reportKeyInChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_NOTIFY | CHAR_PROP_WRITE,
    HID_NORMAL_KB_REPORT_INPUT_DP_H, 0x00,
    0x4D, 0x2a,
};

u8 reportKeyOut[1];
static u8 reportRefKeyOut[2] =
{ HID_REPORT_ID_KEYBOARD_INPUT, HID_REPORT_TYPE_OUTPUT };
const u8 reportKeyOutChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_WRITE_WITHOUT_RSP | CHAR_PROP_WRITE,
    HID_NORMAL_KB_REPORT_OUTPUT_DP_H, 0x00,
    0x4D, 0x2a,
};
#endif


//Battery Service ......................................................................

const u16 my_batServiceUUID				 = SERVICE_UUID_BATTERY;

const u16 my_batCharUUID					 = CHARACTERISTIC_UUID_BATTERY_LEVEL;
static u8 batteryValueInCCC[2] = {0, 0};
u8 	   my_batVal[1] 					 = {100};
const u8 batteryChar[5] =
{
    CHAR_PROP_READ | CHAR_PROP_NOTIFY,
    BATT_LEVEL_INPUT_DP_H, 0x00,
    0x19, 0x2a,
};

static const u16 userdesc_UUID = GATT_UUID_CHAR_USER_DESC;

//ota Service ......................................................................
static const u8                          my_OtaServiceUUID[16] = WRAPPING_BRACES(TELINK_OTA_UUID_SERVICE);
static const u8                          my_OtaUUID[16]        = WRAPPING_BRACES(TELINK_SPP_DATA_OTA);
_attribute_ble_data_retention_ static u8 my_OtaData            = 0x00;
_attribute_ble_data_retention_ static u8 my_OtaDataCCC[2]      = {0, 0};
static const u8                          my_OtaName[]          = {'O', 'T', 'A'};


//// OTA attribute values
static const u8 my_OtaCharVal[19] = {
    CHAR_PROP_READ | CHAR_PROP_WRITE_WITHOUT_RSP | CHAR_PROP_NOTIFY,
    U16_LO(OTA_CMD_OUT_DP_H),
    U16_HI(OTA_CMD_OUT_DP_H),
    TELINK_SPP_DATA_OTA,
};


int  dev_info_write(u16 connHandle, void *p)
{
	return 0;
}

int pc_suspend_out_write(u16 connHandle, void *p)
{
    ble_rf_packet_att_write_t *pkt_cmd = (ble_rf_packet_att_write_t *)p;
    //pc_status_through_ble = pkt_cmd->value;
    if(pkt_cmd->value ==0)
    {
    	blc_ll_disconnect(connected_handle, HCI_ERR_REMOTE_USER_TERM_CONN);
		tlkapi_printf(APP_LOG_EN, "mac sleep \n");
		need_enter_sleep=BLE_HOST_POWER_OFF_SLEEP;
    }
    return 0;
}

int cccWrite(u16 connHandle, void *p)
{
    ble_rf_packet_att_write_t *src = (ble_rf_packet_att_write_t *)p;
    u8 *buf = &src->value;

    u16 attHandle = src->handle;
    ble_status=CON_WRITE_CCC_BLE_STATUS;
    connect_complete = 1;
    tlkapi_printf(APP_LOG_EN, "ccc=%0d\r\n",attHandle);

    return 0;
}

#if SPP_SERVICE_ATT_ENABLE
//-----------------------------------------------------------------------------------
////////////////////// SPP ////////////////////////////////////
static const u8 TelinkSppServiceUUID[16]           = WRAPPING_BRACES(TELINK_SPP_UUID_SERVICE);
static const u8 TelinkSppDataServer2ClientUUID[16] = WRAPPING_BRACES(TELINK_SPP_DATA_SERVER2CLIENT);
static const u8 TelinkSppDataClient2ServerUUID[16] = WRAPPING_BRACES(TELINK_SPP_DATA_CLIENT2SERVER);


// Spp data from Server to Client characteristic variables
_attribute_ble_data_retention_ static u8 SppDataServer2ClientDataCCC[2] = {0};
//this array will not used for sending data(directly calling HandleValueNotify API), so cut array length from 20 to 1, saving some SRAM
_attribute_ble_data_retention_ static u8 SppDataServer2ClientData[1] = {0}; //SppDataServer2ClientData[20]
// Spp data from Client to Server characteristic variables
//this array will not used for receiving data(data processed by Attribute Write CallBack function), so cut array length from 20 to 1, saving some SRAM
_attribute_ble_data_retention_ static u8 SppDataClient2ServerData[10] = {1,2,3,4,5,6,7,8,9,10}; //SppDataClient2ServerData[20]


//SPP data descriptor
static const u8 TelinkSPPS2CDescriptor[] = "Telink SPP: Module->Phone";
static const u8 TelinkSPPC2SDescriptor[] = "Telink SPP: Phone->Module";


//// Telink spp  attribute values
static const u8 TelinkSppDataServer2ClientCharVal[19] = {
    CHAR_PROP_READ | CHAR_PROP_NOTIFY,
    U16_LO(SPP_SERVER_TO_CLIENT_DP_H),
    U16_HI(SPP_SERVER_TO_CLIENT_DP_H),
    TELINK_SPP_DATA_SERVER2CLIENT};
static const u8 TelinkSppDataClient2ServerCharVal[19] = {
    CHAR_PROP_READ | CHAR_PROP_WRITE_WITHOUT_RSP,
    U16_LO(SPP_CLIENT_TO_SERVER_DP_H),
    U16_HI(SPP_CLIENT_TO_SERVER_DP_H),
    TELINK_SPP_DATA_CLIENT2SERVER};

int spp_onReceiveData(u16 connHandle, ble_rf_packet_att_write_t *p)
{
    (void)connHandle;
    u8 len = p->l2capLen - 3;
    if (len > 0) {
        printf("spp len %d\r\n", len);
        tlkapi_send_string_data(APP_LOG_EN, "fun_mode:", &p->value, len);
        memcpy(SppDataClient2ServerData, &p->value, len);
    }

    return 0;
}

int spp_onReadData(u16 connHandle, ble_rf_packet_att_write_t *p)
{
    (void)connHandle;

    tlkapi_send_string_data(APP_LOG_EN, "spp_onReadData:", 0, 0);


    return 0;
}
#endif

//-----------------------------------------------------------------------------------
const attribute_t my_Attributes[] =
{

    {ATT_END_H - 1, 0, 0, 0, 0, 0}, // total num of attribute


    //..................................gap Service.........................................................................................................
    {7, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&my_primaryServiceUUID),	(u8 *)(&my_gapServiceUUID), 0},

    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&devNameChar[0]), 0},
    {0, ATT_PERMISSIONS_RDWR, 2, sizeof(DEVICE_NAME_STRING)-1, (u8 *)(&devNameChar[3]), (u8 *)(my_devName), 0},

    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&appearanceChar[0]), 0},
    {0, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&appearanceChar[3]), (u8 *)(&my_appearance), 0},

    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&ConnParametersChar[0]), 0},
    {0, ATT_PERMISSIONS_READ, 2, 8, (u8 *)(&ConnParametersChar[3]), (u8 *)(&my_periConnParameters), 0},


    //..................................gatt Service...................................................................................................................................
    {1, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&my_primaryServiceUUID), (u8 *)(&my_gattServiceUUID), 0},

    // {0,ATT_PERMISSIONS_READ,2,CHAR_2_LEN,(u8*)(&my_characterUUID), 	 (u8*)(&serviceChangeChar[0]), 0},
    // {0,ATT_PERMISSIONS_READ,2,sizeof (serviceChangeVal), (u8*)(&serviceChangeChar[3]),  (u8*)(&serviceChangeVal), 0},
    // {0,ATT_PERMISSIONS_RDWR,2,sizeof (serviceChangeCCC),(u8*)(&clientCharacterCfgUUID), (u8*)(serviceChangeCCC), 0},


    //..................................device Information Service.........................................................................................................
    {3, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&my_primaryServiceUUID), (u8 *)(&my_devServiceUUID), 0},

    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&PnPtrsChar[0]), 0},
    {0, ATT_PERMISSIONS_READ, 2, 7, (u8 *)(&PnPtrsChar[3]),	(u8 *)(my_PnPtrs), 0},

    //.............................. Battery Service..................................................................................................
    {4, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&my_primaryServiceUUID), (u8 *)(&my_batServiceUUID), 0},

    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&batteryChar[0]), 0},			 //prop
    {0, ATT_PERMISSIONS_READ, 2, 1, (u8 *)(&batteryChar[3]), (u8 *)(my_batVal), 0},	    //value
    {0, ATT_PERMISSIONS_RDWR, 2, 2, (u8 *)(&clientCharacterCfgUUID), (u8 *)(batteryValueInCCC), 0},	   //value

#if SPP_SERVICE_ATT_ENABLE
    // 002e - 0035 SPP for data test
    {8,                                     ATT_PERMISSIONS_READ,  2,  16,                                        (u8 *)(size_t)(&my_primaryServiceUUID),          (u8 *)(size_t)(&TelinkSppServiceUUID),             0,                                            0   },
    {0,                                     ATT_PERMISSIONS_READ,  2,  sizeof(TelinkSppDataServer2ClientCharVal), (u8 *)(size_t)(&my_characterUUID),               (u8 *)(size_t)(TelinkSppDataServer2ClientCharVal), 0,                                            0   }, //prop
    {0,                                     ATT_PERMISSIONS_READ,  16, sizeof(SppDataServer2ClientData),          (u8 *)(size_t)(&TelinkSppDataServer2ClientUUID), (u8 *)(SppDataServer2ClientData),                  0,                                            0   }, //value
    {0,                                     ATT_PERMISSIONS_RDWR,  2,  2,                                         (u8 *)(size_t)&clientCharacterCfgUUID,           (u8 *)(&SppDataServer2ClientDataCCC),              0,                                            0   },
    {0,                                     ATT_PERMISSIONS_READ,  2,  sizeof(TelinkSPPS2CDescriptor),            (u8 *)(size_t)&userdesc_UUID,                    (u8 *)(size_t)(&TelinkSPPS2CDescriptor),           0,                                            0   },
    {0,                                     ATT_PERMISSIONS_READ,  2,  sizeof(TelinkSppDataClient2ServerCharVal), (u8 *)(size_t)(&my_characterUUID),               (u8 *)(size_t)(TelinkSppDataClient2ServerCharVal), 0,                                            0   }, //prop
    {0,                                     ATT_PERMISSIONS_RDWR,  16, sizeof(SppDataClient2ServerData),          (u8 *)(size_t)(&TelinkSppDataClient2ServerUUID), (u8 *)(SppDataClient2ServerData),                  (att_readwrite_callback_t)&spp_onReceiveData, (att_readwrite_callback_t)&spp_onReadData   }, //value
    {0,                                     ATT_PERMISSIONS_READ,  2,  sizeof(TelinkSPPC2SDescriptor),            (u8 *)(size_t)&userdesc_UUID,                    (u8 *)(size_t)(&TelinkSPPC2SDescriptor),           0,                                            0   },
#endif

	//..................... OTA ......................................................................................................................................
#if OTA_SERVICE_ATT_EN
    {5,                                     ATT_PERMISSIONS_READ,  2,  16,                                        (u8 *)(size_t)(&my_primaryServiceUUID),          (u8 *)(size_t)(&my_OtaServiceUUID),                0,                                            0   },
    {0,                                     ATT_PERMISSIONS_READ,  2,  sizeof(my_OtaCharVal),                     (u8 *)(size_t)(&my_characterUUID),               (u8 *)(size_t)(my_OtaCharVal),                     0,                                            0   }, //prop
    {0,                                     ATT_PERMISSIONS_RDWR,  16, sizeof(my_OtaData),                        (u8 *)(size_t)(&my_OtaUUID),                     (&my_OtaData),                                     &otaWrite,                                    NULL}, //value
    {0,                                     ATT_PERMISSIONS_RDWR,  2,  sizeof(my_OtaDataCCC),                     (u8 *)(size_t)(&clientCharacterCfgUUID),         (u8 *)(my_OtaDataCCC),                             0,                                            0   }, //value
    {0,                                     ATT_PERMISSIONS_READ,  2,  sizeof(my_OtaName),                        (u8 *)(size_t)(&userdesc_UUID),                  (u8 *)(size_t)(my_OtaName),                        0,                                            0   },
#endif

    // 4. HID Service ...................................................................................

    {HID_CONTROL_POINT_DP_H - HID_PS_H + 1, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&my_primaryServiceUUID), (u8 *)(&my_hidServiceUUID), 0},

    // 0010  include battery service
    //{0,ATT_PERMISSIONS_READ,2,sizeof(include),(u8*)(&hidIncludeUUID),	 (u8*)(include), 0},

    // 0011 - 0012  protocol mode
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&protocolModeChar[0]), 0},				 //prop
    {0, ATT_PERMISSIONS_RDWR, 2, 1, (u8 *)(&protocolModeChar[3]), (u8 *)(&protocolMode), 0},	 //value

#if HID_KEYBOARD_ATT_ENABLE
    // 0013 - 0015  boot keyboard input report (char-val-client)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&bootKeyInChar[0]), 0},               //prop
    {0, ATT_PERMISSIONS_RDWR|ATT_READ_AFTER_ENC, 2, sizeof(bootKeyInReport), (u8 *)(&bootKeyInChar[3]), (u8 *)(&bootKeyInReport), 0},    //value
    {0, ATT_PERMISSIONS_RDWR, 2, 2, (u8 *)(&clientCharacterCfgUUID), (u8 *)(bootKeyInReportCCC), &cccWrite}, //value

    // 0016 - 0017   boot keyboard output report (char-val)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&bootKeyOutChar[0]), 0},              //prop
    {0, ATT_PERMISSIONS_RDWR|ATT_READ_AFTER_ENC, 2, sizeof(bootKeyOutReport), (u8 *)(&bootKeyOutChar[3]), (u8 *)(&bootKeyOutReport), 0},     //value


    // 0018 - 001b. consume report in: 4 (char-val-client-ref)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&reportConsumerChar[0]), 0},              //prop
    {0, ATT_PERMISSIONS_RDWR|ATT_READ_AFTER_ENC, 2, sizeof(reportConsumerControlIn), (u8 *)(&reportConsumerChar[3]), (u8 *)(reportConsumerControlIn), 0}, //value
    {0, ATT_PERMISSIONS_RDWR, 2, 2, (u8 *)(&clientCharacterCfgUUID), (u8 *)(reportConsumerControlInCCC), &cccWrite}, //value
    {0, ATT_PERMISSIONS_READ|ATT_READ_AFTER_ENC, 2, 2, (u8 *)(&reportRefUUID), (u8 *)(reportRefConsumerControlIn), 0}, //value

    // 001c - 001f . keyboard report in : 4 (char-val-client-ref)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&reportKeyInChar[0]), 0},             //prop
    {0, ATT_PERMISSIONS_RDWR|ATT_READ_AFTER_ENC, 2, sizeof(reportKeyIn), (u8 *)(&reportKeyInChar[3]), (u8 *)(reportKeyIn), 0}, //value
    {0, ATT_PERMISSIONS_RDWR, 2, sizeof(reportKeyInCCC), (u8 *)(&clientCharacterCfgUUID), (u8 *)(reportKeyInCCC), &cccWrite}, //value
    {0, ATT_PERMISSIONS_READ|ATT_READ_AFTER_ENC, 2, sizeof(reportRefKeyIn), (u8 *)(&reportRefUUID), (u8 *)(reportRefKeyIn), 0}, //value

    // 0020 - 0022 . keyboard report out: 3 (char-val-ref)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&reportKeyOutChar[0]), 0},                //prop
    {0, ATT_PERMISSIONS_RDWR|ATT_READ_AFTER_ENC, 2, 1, (u8 *)(&reportKeyOutChar[3]), (u8 *)(reportKeyOut), 0},     //value
    {0, ATT_PERMISSIONS_READ|ATT_READ_AFTER_ENC, 2, 2, (u8 *)(&reportRefUUID), (u8 *)(reportRefKeyOut), 0},      //value
#endif


#if HID_MOUSE_ATT_ENABLE
    // 0013 - 0015  boot keyboard input report (char-val-client)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&bootMouseInChar[0]), 0},			 //prop
    {0, ATT_PERMISSIONS_READ, 2, sizeof(bootMouseInReport), (u8 *)(&bootMouseInChar[3]), (u8 *)(&bootMouseInReport), 0}, //value
    {0, ATT_PERMISSIONS_RDWR, 2, 2, (u8 *)(&clientCharacterCfgUUID), (u8 *)(publicInCCC), 0},	 //value

    // 001c - 001f . keyboard report in : 4 (char-val-client-ref)
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&reportMouseInChar[0]), 0},				 //prop
    {0, ATT_PERMISSIONS_RDWR, 2, sizeof(reportMouseIn), (u8 *)(&reportMouseInChar[3]), (u8 *)(reportMouseIn), 0},	 //value
    {0, ATT_PERMISSIONS_RDWR, 2, 2, (u8 *)(&clientCharacterCfgUUID), (u8 *)(publicInCCC), &cccWrite},	 //value
    {0, ATT_PERMISSIONS_READ, 2, 2, (u8 *)(&reportRefUUID), (u8 *)(reportRefMouseIn), 0},	 //value

#endif

    // 0023 - 0025 . report map: 3
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&hidReportMapChar[0]), 0},				 //prop
    {0, ATT_PERMISSIONS_ENCRYPT_READ, 2, sizeof(reportMap), (u8 *)(&hidReportMapChar[3]), (u8 *)(reportMap), 0},	 //value
    //{0,ATT_PERMISSIONS_READ|ATT_PERMISSIONS_WRITE,2,sizeof(extServiceUUID),(u8*)(&extReportRefUUID),  (u8*)(&extServiceUUID), 0}, //value

    // 0026 - 0027 . hid information: 2
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&hidinformationChar[0]), 0}, 			 //prop
    {0, ATT_PERMISSIONS_READ, 2, 4, (u8 *)(&hidinformationChar[3]), (u8 *)(hidInformation), 0}, //value

    // 0028 - 0029 . control point: 2
    {0, ATT_PERMISSIONS_READ, 2, CHAR_2_LEN, (u8 *)(&my_characterUUID), (u8 *)(&hidCtrlPointChar[0]), 0},				 //prop
	{0, ATT_PERMISSIONS_WRITE, 2, sizeof(controlPoint), (u8 *)(&hidCtrlPointChar[3]), (u8 *)(&controlPoint), &pc_suspend_out_write}

};

/**
 * @brief   GATT initialization.
 *          !!!Note: this function is used to register ATT table to BLE Stack.
 * @param   none.
 * @return  none.
 */

void	 my_gatt_init()
{
    bls_att_setAttributeTable((u8 *)my_Attributes);
}



