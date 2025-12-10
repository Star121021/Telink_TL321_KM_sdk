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


#define ACL_CENTRAL_MAX_NUM                         0 // ACL central maximum number
#define ACL_PERIPHR_MAX_NUM                         1 // ACL peripheral maximum number

///////////////////////// Feature Configuration////////////////////////////////////////////////
#define ACL_PERIPHR_SMP_ENABLE                      1  //1 for smp,  0 no security
#define BLE_OTA_SERVER_ENABLE                       1

#define BLE_APP_PM_ENABLE                           1
#define PM_DEEPSLEEP_RETENTION_ENABLE               0

#define BLT_SOFTWARE_TIMER_ENABLE                   1

#define APP_WATCHDOG_ENABLE                         0
#define WATCHDOG_INIT_TIMEOUT                       2000 //unit 1ms

#define RF_POWER_NORMAL                             RF_POWER_INDEX_P5p00dBm//RF_POWER_INDEX_P0p08dBm//RF_POWER_INDEX_P5p93dBm

/* Flash Protection:
 * 1. Flash protection is enabled by default in SDK. User must enable this function on their final mass production application.
 * 2. User should use "Unlock" command in Telink BDT tool for Flash access during development and debugging phase.
 * 3. Flash protection demonstration in SDK is a reference design based on sample code. Considering that user's final application may
 *    different from sample code, for example, user's final firmware size is bigger, or user have a different OTA design, or user need
 *    store more data in some other area of Flash, all these differences imply that Flash protection reference design in SDK can not
 *    be directly used on user's mass production application without any change. User should refer to sample code, understand the
 *    principles and methods, then change and implement a more appropriate mechanism according to their application if needed.
 */
#define APP_FLASH_PROTECTION_ENABLE                 1


///////////////////////// OS settings /////////////////////////////////////////////////////////
#define FREERTOS_ENABLE                             0
#define OS_SEPARATE_STACK_SPACE                     1   //Separate the task stack and interrupt stack space
#define configTOTAL_HEAP_SIZE                       (16*1024)
#define configISR_PLIC_STACK_SIZE                   640


/////////////////////// Board Select Configuration ///////////////////////////////
#if (MCU_CORE_TYPE == MCU_CORE_B91)
    #define BOARD_SELECT                                BOARD_951X_EVK_C1T213A20
#elif (MCU_CORE_TYPE == MCU_CORE_B92)
    #define BOARD_SELECT                                BOARD_952X_EVK_C1T266A20
#elif (MCU_CORE_TYPE == MCU_CORE_TL721X)
    #define BOARD_SELECT                                BOARD_721X_EVK_C1T315A20
#elif (MCU_CORE_TYPE == MCU_CORE_TL321X)
    #define BOARD_SELECT                                BOARD_321X_KEYBOARD
#endif

#define USB_MOUSE_ENABLE                                1
#define USB_KEYBOARD_ENABLE                             1
#define USB_OTA_HID_REPORT                              1
#define USB_VENDOR_HID_REPORT                           1

///////////////////////// UI Configuration ////////////////////////////////////////////////////
#define UI_LED_ENABLE                               0
#define UI_KEYBOARD_ENABLE                          0


///////////////////////// DEBUG  Configuration ////////////////////////////////////////////////
#define DEBUG_GPIO_ENABLE                           0

#define TLKAPI_DEBUG_ENABLE                         0
//#define TLKAPI_DEBUG_CHANNEL                        TLKAPI_DEBUG_CHANNEL_GSUART

#if TLKAPI_DEBUG_ENABLE
#define TLKAPI_DEBUG_CHANNEL                        TLKAPI_DEBUG_CHANNEL_GSUART

#define TLKAPI_DEBUG_GPIO_PIN                       GPIO_PA7
#define TLKAPI_DEBUG_GSUART_BAUDRATE                1000000
#define APP_REAL_TIME_PRINTF                        1
#define UI_GPIO_DEBUG_SET(x)

#define APP_LOG_EN                                  1
#define APP_CONTR_EVT_LOG_EN                        1   //controller event
#define APP_HOST_EVT_LOG_EN                         1
#define APP_KEY_LOG_EN                              1
#define APP_FLASH_PROT_LOG_EN                       1

#else
#define APP_LOG_EN                                 0
#define APP_CONTR_EVT_LOG_EN                       0  //controller event
#define APP_HOST_EVT_LOG_EN                        0
#define APP_KEY_LOG_EN                             0

    #define UI_DEBUG_PIN                                GPIO_PA7
    #define PA7_OUTPUT_ENABLE                           1
    #define PA7_INPUT_ENABLE                            0
    #define PA7_DATA_OUT                                0
    #define PA7_FUNC                                    AS_GPIO
    #define PULL_WAKEUP_SRC_PA7                         GPIO_PIN_UP_DOWN_FLOAT
    #define UI_GPIO_DEBUG_SET(x)                        gpio_set_level(UI_DEBUG_PIN,x)
    #define UI_GPIO_TOGGLE()                            gpio_toggle(UI_DEBUG_PIN)
#endif

#define  CHARGE_CAN_USE_EN                           1



#define JTAG_DEBUG_DISABLE                          1  //if use JTAG, change this



/////////////////// DEEP SAVE FLG //////////////////////////////////
#define USED_DEEP_ANA_REG                           PM_ANA_REG_POWER_ON_CLR_BUF1 //u8,can save 8 bit info when deep
#define LOW_BATT_FLG                                BIT(0) //if 1: low battery
#define CONN_DEEP_FLG                               BIT(1) //if 1: conn deep, 0: adv deep
#define USED_PAIR_ANA_REG                           PM_ANA_REG_POWER_ON_CLR_BUF2



#define DEVICE_TYPE_INDEX                           2 //1:mouse, 2:keyboard

#define HID_KEYBOARD_ATT_ENABLE                     1
#define HID_MOUSE_ATT_ENABLE                        0

#define D24G_OTA_ENABLE                                         1
#define D24G_OTA_LENGTH		                                    24

#define USB_OTA_ENABLE                                          1
#define USB_OTA_LENGTH                                          64

#define EMI_TEST_FUN_ENABLE                                     1 //1:Enable EMI test function
#define DEVICE_NAME_INCLUDE_MAC_DEBUG                           1 //1:Add MAC to the BLE name
#define MUTI_DEVICE_SWITCH_DEBUG                                1 //1:Enable BLE multi-channel switch

#define REBOOT_WHEN_SWITCH_MODE_AND_CHANNEL_ENABLE				1 //1:Reboot when switching modes and channels

#define AUTO_CHECK_OS_TYPE                                      0 //Identify the host os when ble connect, this method is not reliable, so use caution and test it carefully
#define	Microsoft_Swift_Pairing_ENABLE                          1 //if enable then device_name_len<=12
#define DEVICE_NAME_LENGTH_MAX									22//max length of BLE name

#define TEST_MCU_CURRENT_DEBUG									0 //test mcu current ,in the mode,sensor shut down
#define SHOW_MAST_REAL_MAC_DEBUG								0 //for test get master real addr

#define FLASH_LOCK_ENABLE										1 //1:lock fireware block, 0:unlock
#define BATTERT_STORAGE_ENABLE									0 //1:storage battery value to flash

#define BLE_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE           1 //1:BLE ADV overtime enter deep sleep
#define BLE_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE       1 //1:BLE connect overtime enter deep sleep

#define D24G_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE          1 //1:2.4G ADV overtime enter deep sleep
#define D24G_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE      1 //1:2.4G connect overtime enter deep sleep

#define USB_MODE_ENABLE                                          0

#define BLE_ADV_TIMER_OUT                                       60 //unit 1s
#define D24G_ADV_TIMER_OUT                                      60 //unit 1s

#define BLE_CONNECT_TIME_OUT                                    600 //unit 1s
#define D24G_CONNECT_TIME_OUT                                   600 //unit 1s

#define AES_METHOD                          0
#if (AES_METHOD==1)
	#define D24G_PAIR_TIMER_OUT 			410 //unit 1us
	#define D24G_COMMUNICATION_TIMER_OUT	300 //unit 1us
#else
	#define D24G_PAIR_TIMER_OUT 			350 //unit 1us
	#define D24G_COMMUNICATION_TIMER_OUT	350//240 //unit 1us
#endif
#define D24G_OTA_TIMER_OUT                  500 //unit 1us

#define KEY_PRESS_HOLD_CHECK_TIME1			50	 //unit 1ms
#define KEY_PRESS_HOLD_CHECK_TIME2			1000 //unit 1ms
#define KEY_PRESS_HOLD_CHECK_TIME3			2800 //unit 1ms


#if PM_DEEPSLEEP_RETENTION_ENABLE
	#define _attribute_data_retention_user    _attribute_data_retention_
#else
	#define _attribute_data_retention_user   
#endif

	#define DEVICE_NAME                                          "321X_KB_"  //default BLE name
	
	#define BATT_CHECK_ENABLE                                   1 //enable battery sample function

	#define BLT_APP_LED_ENABLE                                  1  //anable led display
	#define	LED_OFF                                             0
	#define LED_ON                                              1

	#define DO_TASK_WHEN_RF_IN_24G_MODE_ENALBE                  1 //1:normal function, 0:debug function
	#define DIRECT_ADV_TO_UNDIRECT_ENABLE                       0 //1:Auto switching between directed and undirected adv, 0:just directed adv

	#define ENTER_PAIR_WHEN_NEVER_PAIRED_ENABLE                 1 //1:when a unpaired device is powered on, enters pairing mode
    #define IOS_TYPE_CHAECK_FUN_ENABLE                          0 //Identify the host operating system when ble connect

    #define KEYBOARD_FUN_ENABLE                                 1
    #define CONSUMER_FUN_ENABLE                                 1
    #define CONSUMER_REPORT_BYTE                                1
    #define SYSTEM_KEY_FUN_ENABLE                               1




//-------------- GPIO - matrix keyboard -------------------
#define TOTAL_COL		8
#define GPIO_COL_PIN	{ \
						GPIO_PD5, GPIO_PB2, GPIO_PD0, GPIO_PD1, \
						GPIO_PD2, GPIO_PD4, GPIO_PD7, GPIO_PD3\
					}
			
#define TOTAL_ROW		18
#define GPIO_ROW_PIN  { \
						GPIO_PE3, GPIO_PC5, GPIO_PC4, GPIO_PC3,\
						GPIO_PC1, GPIO_PC2, GPIO_PB4, GPIO_PB5,\
						GPIO_PE5, GPIO_PE4, GPIO_PB3, GPIO_PA1, \
						GPIO_PA4, GPIO_PB7, GPIO_PB6, GPIO_PB1, \
						GPIO_PE7, GPIO_PE6 \
					}




#if FREERTOS_ENABLE
/////////////////////////////////////// PRINT DEBUG INFO ///////////////////////////////////////
    #undef UI_KEYBOARD_ENABLE
    #define UI_KEYBOARD_ENABLE                        0

    
    #define traceAPP_LED_Task_Toggle()  //gpio_toggle(GPIO_CH01);
    #define traceAPP_BLE_Task_BEGIN()   //gpio_write(GPIO_CH02,1);
    #define traceAPP_BLE_Task_END()     //gpio_write(GPIO_CH02,0);
    #define traceAPP_KEY_Task_BEGIN()   //gpio_write(GPIO_CH03,1);
    #define traceAPP_KEY_Task_END()     //gpio_write(GPIO_CH03,0);
    #define traceAPP_BAT_Task_BEGIN()   //gpio_write(GPIO_CH04,1);
    #define traceAPP_BAT_Task_END()     //gpio_write(GPIO_CH04,0);

    #define traceAPP_MUTEX_Task_BEGIN() //gpio_write(GPIO_CH05,1);
    #define traceAPP_MUTEX_Task_END()   //gpio_write(GPIO_CH05,0);

    #define tracePort_IrqHandler_BEGIN() //gpio_write(GPIO_CH06,1);
    #define tracePort_IrqHandler_END()   //gpio_write(GPIO_CH06,0);

#endif

#include "../common/default_config.h"
