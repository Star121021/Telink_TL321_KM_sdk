/********************************************************************************************************
 * @file    app_config.h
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
#pragma once

#include "config.h"


/* Flash Protection:
 * 1. Flash protection is enabled by default in SDK. User must enable this function on their final mass production application.
 * 2. User should use "Unlock" command in Telink BDT tool for Flash access during development and debugging phase.
 * 3. Flash protection demonstration in SDK is a reference design based on sample code. Considering that user's final application may
 *    different from sample code, for example, user's final firmware size is bigger, or user have a different OTA design, or user need
 *    store more data in some other area of Flash, all these differences imply that Flash protection reference design in SDK can not
 *    be directly used on user's mass production application without any change. User should refer to sample code, understand the
 *    principles and methods, then change and implement a more appropriate mechanism according to their application if needed.
 */
#define APP_FLASH_PROTECTION_ENABLE                    1
#define APP_FLASH_PROT_LOG_EN                          1

#define USB_MOUSE_ENABLE                               1
#define USB_KEYBOARD_ENABLE                            1
#define USB_VENDOR_HID_REPORT                          1
#define USB_OTA_HID_REPORT                             1

#define USB_CUSTOM_HID_REPORT                          1
#define USB_CUSTOM_HID_REPORT_REG_ACCESS               0

#define DONGLE_FW_VERSION                              "V0.0.1"

#define APP_WATCHDOG_ENABLE                             1
#define WATCHDOG_INIT_TIMEOUT			                1500 //unit 1ms


#define AES_METHOD                                      0 //1:Enable the AES-128 encryption and decryption function

/////////////////////// Board Select Configuration ///////////////////////////////
#if (MCU_CORE_TYPE == MCU_CORE_B91)
    #define BOARD_SELECT                                BOARD_951X_EVK_C1T213A20

#elif (MCU_CORE_TYPE == MCU_CORE_TL721X)
    #define BOARD_SELECT                                BOARD_721X_EVK_C1T315A20
#elif (MCU_CORE_TYPE == MCU_CORE_TL321X)
    #define BOARD_SELECT                                BOARD_321X_EVK_C1T331A20
#endif

///////////////////////// UI Configuration ////////////////////////////////////////////////////
#define UI_LED_ENABLE                                  0
#define    UI_KEYBOARD_ENABLE                          0


///////////////////////// DEBUG  Configuration ////////////////////////////////////////////////
#define   APP_PRINT_RF_CHANNEL_EN					0

#define DEBUG_GPIO_ENABLE                              0

#define TLKAPI_DEBUG_ENABLE                            0
#define TLKAPI_DEBUG_CHANNEL                           TLKAPI_DEBUG_CHANNEL_GSUART

#define APP_LOG_EN                                     1
#define APP_CONTR_EVT_LOG_EN                           0    //controller event
#define APP_HOST_EVT_LOG_EN                            0
#define APP_KEY_LOG_EN                                 0

#define JTAG_DEBUG_DISABLE                             1  //if use JTAG, change this

#if TLKAPI_DEBUG_ENABLE

#define APP_REAL_TIME_PRINTF                           1
#define TLKAPI_DEBUG_GPIO_PIN                          GPIO_PA0
#define TLKAPI_DEBUG_GSUART_BAUDRATE                   1000000

//#define app_printf tlk_printf
#endif


/////////////////// DEEP SAVE FLG //////////////////////////////////
#define USED_DEEP_ANA_REG                             PM_ANA_REG_POWER_ON_CLR_BUF1 //u8,can save 8 bit info when deep
#define LOW_BATT_FLG                                  BIT(0) //if 1: low battery
#define CONN_DEEP_FLG                                 BIT(1) //if 1: conn deep, 0: adv deep



#if FREERTOS_ENABLE
/////////////////////////////////////// PRINT DEBUG INFO ///////////////////////////////////////
    #undef UI_KEYBOARD_ENABLE
    #define UI_KEYBOARD_ENABLE                        0

    #define traceAPP_LED_Task_Toggle()  //gpio_toggle(GPIO_CH01);
    #define traceAPP_BLE_Task_BEGIN()    //gpio_write(GPIO_CH02,1);
    #define traceAPP_BLE_Task_END()        //gpio_write(GPIO_CH02,0);
    #define traceAPP_KEY_Task_BEGIN()    //gpio_write(GPIO_CH03,1);
    #define traceAPP_KEY_Task_END()        //gpio_write(GPIO_CH03,0);
    #define traceAPP_BAT_Task_BEGIN()    //gpio_write(GPIO_CH04,1);
    #define traceAPP_BAT_Task_END()        //gpio_write(GPIO_CH04,0);

    #define traceAPP_MUTEX_Task_BEGIN()    //gpio_write(GPIO_CH05,1);
    #define traceAPP_MUTEX_Task_END()    //gpio_write(GPIO_CH05,0);

    #define tracePort_IrqHandler_BEGIN() //gpio_write(GPIO_CH06,1);
    #define tracePort_IrqHandler_END()      //gpio_write(GPIO_CH06,0);

#endif

#define EMI_TEST_FUN_ENABLE                             1 //Enable
#define USB_OTA_ENABLE                                  1 //Enable
#define D24G_OTA_ENABLE                                 1 //2.4G-OTA Enable

#define PARING_MAX_NUM              (4096/ID_LEN) //the max num of paired device_id
#define MORE_PIPE_ENABLE            0

#define CHECK_DEVICE_ID_ENABLE			1 //Check whether the ID of the packet is the same as that bound locally
#define KM_DATA_HANDLE_CALL_BACK_ENABLE	1 //0:Processing in interrupt, 1:Processing in main loop
#define GOLD_TEST_DONGLE				0 //0:normal_dongle, 1:gold_dongle(can connect keyboard/mouse without pair)

#define AES_METHOD						0 //1:Enable the AES-128 encryption and decryption function

#define DEFAULT_NORMAL_TX_POWER   		RF_POWER_INDEX_P5p93dBm //normal communication TX power
#define DEFAULT_EMI_TX_POWER			RF_POWER_P0p08dBm       //EMI test TX power

#define U32_MAX	((u32)0xffffffff)
#define U16_MAX	((u16)0xffff)
#define U8_MAX	((u8)0xff)
#define U31_MAX ((u32)0x7fffffff)
#define U15_MAX ((u16)0x7fff)
#define U7_MAX	((u8)0x7f)

#define	 PKT_BUFF_SIZE		80




#include "../common/default_config.h"
