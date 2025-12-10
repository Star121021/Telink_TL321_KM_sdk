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

#define SENSOR_FUN_ENABLE                              1

#define SENSOR_WAKE_UP_MCU_ENABLE                      1

#define APP_WATCHDOG_ENABLE                            1
#define WATCHDOG_INIT_TIMEOUT                          1500 //unit 1ms

#define RF_POWER_NORMAL                                RF_POWER_INDEX_P5p00dBm//RF_POWER_INDEX_P0p08dBm//RF_POWER_INDEX_P5p93dBm

#define ACL_CENTRAL_MAX_NUM                            0 // ACL central maximum number
#define ACL_PERIPHR_MAX_NUM                            1 // ACL peripheral maximum number

///////////////////////// Feature Configuration////////////////////////////////////////////////
#define ACL_PERIPHR_SMP_ENABLE                         1  //1 for smp,  0 no security
#define BLE_OTA_SERVER_ENABLE                          1

#define BLE_APP_PM_ENABLE                              1
#define PM_DEEPSLEEP_RETENTION_ENABLE                  0
#define LONG_SUSPEND_TIMER                             200

#define BATT_CHECK_ENABLE                              1

#define D24G_OTA_ENABLE                                1
#define USB_OTA_ENABLE                                 1

#define WHEEL_FUN_ENABLE                               1
#define BUTTON_FUN_ENABLE                              1
//#define WHEEL_FUN_ENABLE                               0//1
#define BLT_APP_LED_ENABLE                             1

#define EMI_TEST_FUN_ENABLE                            1

#define NOT_SUPPORT_CHARGE_USE                         0

#define AES_METHOD                                     0
#if (AES_METHOD == 1)
	#define D24G_PAIR_TIMER_OUT 			400 //unit 1us
	#define D24G_COMMUNICATION_TIMER_OUT	300 //unit 1us
#else
	#define D24G_PAIR_TIMER_OUT 			350 //unit 1us
	#define D24G_COMMUNICATION_TIMER_OUT	140//unit 1us
#endif
	#define D24G_OTA_TIMER_OUT 				500 //unit 1us

#define D24G_ADV_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE     1
#define D24G_CONNECT_ENTER_DEEPSLEEP_AFTER_TIME_OUT_ENABLE  1

#define BLE_ADV_TIMER_OUT                   60 //unit 1s
#define D24G_ADV_TIMER_OUT                  60 //unit 1s

#define BLE_CONNECT_TIME_OUT                600 //unit 1s
#define D24G_CONNECT_TIME_OUT               600 //unit 1s


/* Flash Protection:
 * 1. Flash protection is enabled by default in SDK. User must enable this function on their final mass production application.
 * 2. User should use "Unlock" command in Telink BDT tool for Flash access during development and debugging phase.
 * 3. Flash protection demonstration in SDK is a reference design based on sample code. Considering that user's final application may
 *    different from sample code, for example, user's final firmware size is bigger, or user have a different OTA design, or user need
 *    store more data in some other area of Flash, all these differences imply that Flash protection reference design in SDK can not
 *    be directly used on user's mass production application without any change. User should refer to sample code, understand the
 *    principles and methods, then change and implement a more appropriate mechanism according to their application if needed.
 */
#define APP_FLASH_PROTECTION_ENABLE                   1

#if APP_FLASH_PROTECTION_ENABLE
#define APP_FLASH_PROT_LOG_EN                         0
#endif

#define APP_EMI_TEST_ENABLE         0
///////////////////////// OS settings /////////////////////////////////////////////////////////
#define FREERTOS_ENABLE                                0
#define OS_SEPARATE_STACK_SPACE                        1   //Separate the task stack and interrupt stack space
#define configTOTAL_HEAP_SIZE                          (16*1024)
#define configISR_PLIC_STACK_SIZE                      640



/////////////////////// Board Select Configuration ///////////////////////////////
#if (MCU_CORE_TYPE == MCU_CORE_B91)
    #define BOARD_SELECT                                BOARD_951X_EVK_C1T213A20

#elif (MCU_CORE_TYPE == MCU_CORE_TL721X)
    #define BOARD_SELECT                                BOARD_721X_EVK_C1T315A20
#elif (MCU_CORE_TYPE == MCU_CORE_TL321X)
    #define BOARD_SELECT                                BOARD_321X_EVK_C1T331A20
#endif

#define USB_MOUSE_ENABLE                                1
#define USB_KEYBOARD_ENABLE                             1
#define USB_OTA_HID_REPORT                              1
#define USB_VENDOR_HID_REPORT                           1


///////////////////////// UI Configuration ////////////////////////////////////////////////////
#define UI_LED_ENABLE                                  0
#define    UI_KEYBOARD_ENABLE                          0


///////////////////////// DEBUG  Configuration ////////////////////////////////////////////////
#define APP_PRINT_RF_CHANNEL_EN                        0
#define DEBUG_GPIO_ENABLE                              0

#define TLKAPI_DEBUG_ENABLE                            0//APP_PRINT_RF_CHANNEL_EN

#if TLKAPI_DEBUG_ENABLE
    #define TLKAPI_DEBUG_CHANNEL                       TLKAPI_DEBUG_CHANNEL_GSUART
    #define TLKAPI_DEBUG_GPIO_PIN                      GPIO_PA7
    #define TLKAPI_DEBUG_GSUART_BAUDRATE               1000000
    #define APP_REAL_TIME_PRINTF                       1

    #define APP_LOG_EN                                 1
    #define APP_CONTR_EVT_LOG_EN                       1    //controller event
    #define APP_HOST_EVT_LOG_EN                        1
    #define APP_KEY_LOG_EN                             0
#else
    #define APP_LOG_EN                                 0
    #define APP_CONTR_EVT_LOG_EN                       0  //controller event
    #define APP_HOST_EVT_LOG_EN                        0
    #define APP_KEY_LOG_EN                             0
#endif

#define PIN_MCU_STALL     GPIO_PA7


#define JTAG_DEBUG_DISABLE                             1  //if use JTAG, change this



/////////////////// DEEP SAVE FLG //////////////////////////////////
#define USED_DEEP_ANA_REG                             PM_ANA_REG_POWER_ON_CLR_BUF1 //u8,can save 8 bit info when deep
#define LOW_BATT_FLG                                  BIT(0) //if 1: low battery
#define CONN_DEEP_FLG                                 BIT(1) //if 1: conn deep, 0: adv deep
#define USED_PAIR_ANA_REG                             PM_ANA_REG_POWER_ON_CLR_BUF2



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

#define    PAIR_TIMEOUT_US    			60000000
#define    RECONN_TIMEOUT_US    		10000000
#define    CON_NO_ACTIVE_TIMEOUT_S    	600



#include "../common/default_config.h"
