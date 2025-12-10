/********************************************************************************************************
 * @file    TL321X_C1T331A20.h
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

#ifndef VENDOR_COMMON_BOARDS_TL321X_KEYBOARD_H_
#define VENDOR_COMMON_BOARDS_TL321X_KEYBOARD_H_


/**
 *  @brief  Battery_check Configuration
 */
#if (BATT_CHECK_ENABLE)
    #define VBAT_CHANNEL_EN                     0

    #if VBAT_CHANNEL_EN
        /**     The battery voltage sample range is 1.8~3.5V    **/
    #else
        /**     if the battery voltage > 3.6V, should take some external voltage divider    **/
        #define ADC_INPUT_PIN_CHN               ADC_GPIO_PB0
    #endif
#endif




    #if(BLT_APP_LED_ENABLE)
    #define HAS_NUM_LED                                         1
    #define HAS_SCROLL_LED                                      1
    #define HAS_CAPS_LED                                        1
    #define HAS_PAIR_LED                                        0
	#else 
	#define HAS_NUM_LED                                         0
    #define HAS_SCROLL_LED                                      0
    #define HAS_CAPS_LED                                        0
    #define HAS_PAIR_LED                                        1
	#endif
/*--------------------------- set gpio initial config ---------------------------*/
//-------------- GPIO - LED -------------------
#if BLT_APP_LED_ENABLE
#if HAS_NUM_LED
	#define GPIO_LED_NUM 			GPIO_PA2
	#define PA2_FUNC  				AS_GPIO
	#define PA2_INPUT_ENABLE		0
	#define PA2_OUTPUT_ENABLE		1
	#define PA2_DATA_OUT			LED_OFF
	#define PULL_WAKEUP_SRC_PA2 	PM_PIN_UP_DOWN_FLOAT
#endif

#if HAS_CAPS_LED
	#define GPIO_LED_CAP			GPIO_PA3
	#define PA3_FUNC  				AS_GPIO
	#define PA3_INPUT_ENABLE		0
	#define PA3_OUTPUT_ENABLE		1
	#define PA3_FUNC				AS_GPIO
	#define PA3_DATA_OUT			LED_OFF
	#define PULL_WAKEUP_SRC_PA3 	PM_PIN_UP_DOWN_FLOAT
#endif

#if HAS_SCROLL_LED
	#define GPIO_LED_SCR 			GPIO_PA0
	#define PA0_FUNC  				AS_GPIO
	#define PA0_INPUT_ENABLE		0
	#define PA0_OUTPUT_ENABLE		1
	#define PA0_DATA_OUT			LED_OFF
	#define PULL_WAKEUP_SRC_PA0 	PM_PIN_UP_DOWN_FLOAT
#endif

#if HAS_PAIR_LED
	#define GPIO_LED_PAIR			GPIO_PE7
	#define PE7_FUNC  				AS_GPIO
	#define PE7_INPUT_ENABLE		0
	#define PE7_OUTPUT_ENABLE		1
	#define PE7_DATA_OUT			LED_OFF
	#define PULL_WAKEUP_SRC_PE7 	PM_PIN_UP_DOWN_FLOAT
#endif
#endif
#define PIN_24G_LED                 GPIO_LED_NUM
#define PIN_BLE_LED                 GPIO_LED_CAP
#define LED_ON_HW                   1
#define LED_OFF_HW                  0

#define PIN_USB_INSERT         GPIO_PD6
#define PD6_INPUT_ENABLE		1 //input en
#define PD6_OUTPUT_ENABLE		0 //output en
#define PD6_DATA_OUT			0
#define PE2_FUNC  				AS_GPIO
#define PIN_MODE_SWITCH 		GPIO_PE2  //PA1
#define PE2_INPUT_ENABLE		1 //input en
#define PE2_OUTPUT_ENABLE		0 //output en
#define PE2_DATA_OUT			1 //data out 0
#define PULL_WAKEUP_SRC_PE2 	PM_PIN_PULLUP_10K//PM_PIN_PULLUP_1M
#define PIN_MOS_DET_EN          GPIO_PE0
#define PE0_INPUT_ENABLE	   0
#define PE0_OUTPUT_ENABLE	   1
#define PE0_DATA_OUT 		   0
#define PULL_WAKEUP_SRC_PE0	   PM_PIN_PULLUP_1M
#if(0)
#define GPIO_LED_FN             GPIO_PE5
#define PE5_FUNC                AS_GPIO
#define PE5_INPUT_ENABLE        0
#define PE5_OUTPUT_ENABLE       1
#define PE5_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PE5     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_BAT            GPIO_PB1
#define PB1_FUNC                AS_GPIO
#define PB1_INPUT_ENABLE        0
#define PB1_OUTPUT_ENABLE       1
#define PB1_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PB1     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_POWER          GPIO_PD5
#define PD5_FUNC                AS_GPIO
#define PD5_INPUT_ENABLE        0
#define PD5_OUTPUT_ENABLE       1
#define PD5_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PD5     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_POWER          GPIO_PD5
#define PD5_FUNC                AS_GPIO
#define PD5_INPUT_ENABLE        0
#define PD5_OUTPUT_ENABLE       1
#define PD5_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PD5     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_24G            GPIO_PE6
#define PE6_FUNC                AS_GPIO
#define PE6_INPUT_ENABLE        0
#define PE6_OUTPUT_ENABLE       1
#define PE6_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PE6     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_BT1            GPIO_PE7
#define PE7_FUNC                AS_GPIO
#define PE7_INPUT_ENABLE        0
#define PE7_OUTPUT_ENABLE       1
#define PE7_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PE7     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_BT2            GPIO_PE2
#define PE2_FUNC                AS_GPIO
#define PE2_INPUT_ENABLE        0
#define PE2_OUTPUT_ENABLE       1
#define PE2_DATA_OUT            LED_OFF
#define PULL_WAKEUP_SRC_PE2     PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_NUM 			GPIO_PE4
#define PE4_FUNC  				AS_GPIO
#define PE4_INPUT_ENABLE		0
#define PE4_OUTPUT_ENABLE		1
#define PE4_DATA_OUT			LED_OFF
#define PULL_WAKEUP_SRC_PE4 	PM_PIN_UP_DOWN_FLOAT

#define GPIO_LED_CAP			GPIO_PE3
#define PE3_FUNC  				AS_GPIO
#define PE3_INPUT_ENABLE		0
#define PE3_OUTPUT_ENABLE		1
#define PE3_FUNC				AS_GPIO
#define PE3_DATA_OUT			LED_OFF
#define PULL_WAKEUP_SRC_PE3 	PM_PIN_UP_DOWN_FLOAT

#endif







#define RF_GPIO_DEBUG_ENABLE  APP_PRINT_RF_CHANNEL_EN

#if RF_GPIO_DEBUG_ENABLE

	
	#define RF_MTX_PIN    				GPIO_PC4
	#define RF_MRX_PIN    				GPIO_PC5
	#define RF_MRX_CRC_ERROR_PIN    	GPIO_PC6
	#define RF_MRX_TIMEOUT_PIN    		GPIO_PC7
	#define RF_M_CHANNEL_CHANGE_PIN    	GPIO_PB2
	#define MOUSE_IN_TIME_DEBUG_PIN    	GPIO_PA1	


	#define RF_TX_GPIO_DEBUG_SET(x)			gpio_set_level(RF_MTX_PIN,x)

	#define RF_RX_GPIO_DEBUG_SET(x)		gpio_set_level(RF_MRX_PIN,x)
	#define RF_RX_GPIO_DEBUG_TOGGLE		gpio_toggle(RF_MRX_PIN)


	#define RF_RX_CRC_GPIO_DEBUG_SET(x)			gpio_set_level(RF_MRX_CRC_ERROR_PIN,x)
	#define RF_RX_CRC_GPIO_DEBUG_TOGGLE			gpio_toggle(RF_MRX_CRC_ERROR_PIN)


	#define RF_RX_TIMEOUT_GPIO_DEBUG_SET(x)		gpio_set_level(RF_MRX_TIMEOUT_PIN,x)
	#define RF_RX_TIMEOUT_GPIO_DEBUG_TOGGLE		gpio_toggle(RF_MRX_TIMEOUT_PIN)

	#define RF_CHANNEL_CHANGE_GPIO_DEBUG_TOGGLE	gpio_toggle(RF_M_CHANNEL_CHANGE_PIN)



	#define MOUSE_DATA_IN_TIME_DEBUG_TOGGLE		gpio_toggle(MOUSE_IN_TIME_DEBUG_PIN)
	#define MOUSE_DATA_IN_TIME_DEBUG_SET(x)		gpio_toggle(MOUSE_IN_TIME_DEBUG_PIN,x)

#else

	#define RF_TX_GPIO_DEBUG_SET(x)	

	#define RF_RX_GPIO_DEBUG_SET(x)		
	#define RF_RX_GPIO_DEBUG_TOGGLE		


	#define RF_RX_CRC_GPIO_DEBUG_SET(x)			
	#define RF_RX_CRC_GPIO_DEBUG_TOGGLE			


	#define RF_RX_TIMEOUT_GPIO_DEBUG_SET(x)		
	#define RF_RX_TIMEOUT_GPIO_DEBUG_TOGGLE	

	#define RF_CHANNEL_CHANGE_GPIO_DEBUG_TOGGLE	

	#define MOUSE_DATA_IN_TIME_DEBUG_TOGGLE		
	#define MOUSE_DATA_IN_TIME_DEBUG_SET(x)	
	
#endif


#endif /* VENDOR_COMMON_BOARDS_TL321X_C1T331A20_H_ */
