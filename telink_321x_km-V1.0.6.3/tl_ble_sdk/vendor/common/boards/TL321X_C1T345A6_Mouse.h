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

#ifndef VENDOR_COMMON_BOARDS_TL321X_C1T345A6_Mouse_H_
#define VENDOR_COMMON_BOARDS_TL321X_C1T345A6_Mouse_H_


#define LED_ON_HW               0
#define LED_OFF_HW              1

#define LED_R                   GPIO_PC3
#define PC3_OUTPUT_ENABLE   	1
#define PC3_INPUT_ENABLE   		0
#define PC3_DATA_OUT	   		LED_OFF_HW
#define PC3_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PC3   	GPIO_PIN_UP_DOWN_FLOAT

#define LED_G                   GPIO_PC2
#define PC2_OUTPUT_ENABLE   	1
#define PC2_INPUT_ENABLE   		0
#define PC2_DATA_OUT	   		LED_OFF_HW
#define PC2_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PC2   	GPIO_PIN_UP_DOWN_FLOAT


#define LED_B                   GPIO_PC1
#define PC1_OUTPUT_ENABLE   	1
#define PC1_INPUT_ENABLE   		0
#define PC1_DATA_OUT	   		LED_OFF_HW
#define PC1_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PC1   	GPIO_PIN_UP_DOWN_FLOAT

#define BLE_LED                 LED_B
#define D24G_LED                LED_R
#define USB_LED                 LED_G

/////////////////////////////////////////////////////////////////////////////////////

#define LED_W                   GPIO_PC0
#define PC0_OUTPUT_ENABLE   	1
#define PC0_INPUT_ENABLE   		0
#define PC0_DATA_OUT	   		LED_OFF_HW
#define PC0_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PC0   	GPIO_PIN_UP_DOWN_FLOAT


#define LEFT_BTN_PIN    GPIO_PE7
#define PE7_OUTPUT_ENABLE   	0
#define PE7_INPUT_ENABLE   		1
#define PE7_DATA_OUT	   		1
#define PE7_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE7   	GPIO_PIN_PULLUP_1M

#define RIGHT_BTN_PIN    GPIO_PE2
#define PE2_OUTPUT_ENABLE   	0
#define PE2_INPUT_ENABLE   		1
#define PE2_DATA_OUT	   		1
#define PE2_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE2   	GPIO_PIN_PULLUP_1M

#define MIDDLE_BTN_PIN    GPIO_PE3
#define PE3_OUTPUT_ENABLE   	0
#define PE3_INPUT_ENABLE   		1
#define PE3_DATA_OUT	   		1
#define PE3_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE3   	GPIO_PIN_PULLUP_1M

#define DPI_BTN_PIN    GPIO_PE4
#define PE4_OUTPUT_ENABLE   	0
#define PE4_INPUT_ENABLE   		1
#define PE4_DATA_OUT	   		1
#define PE4_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE4   	GPIO_PIN_PULLUP_1M

#define FB_BTN_PIN    GPIO_PE5
#define PE5_OUTPUT_ENABLE   	0
#define PE5_INPUT_ENABLE   		1
#define PE5_DATA_OUT	   		1
#define PE5_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE5   	GPIO_PIN_PULLUP_1M

#define BB_BTN_PIN    GPIO_PE0
#define PE0_OUTPUT_ENABLE   	0
#define PE0_INPUT_ENABLE   		1
#define PE0_DATA_OUT	   		1
#define PE0_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE0  	GPIO_PIN_PULLUP_1M

#define RP_BTN_PIN    GPIO_PE1
#define PE1_OUTPUT_ENABLE   	0
#define PE1_INPUT_ENABLE   		1
#define PE1_DATA_OUT	   		1
#define PE1_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PE1  	GPIO_PIN_PULLUP_1M

#define BTN_NUM  7
#define BTN_MATRIX {LEFT_BTN_PIN, RIGHT_BTN_PIN, MIDDLE_BTN_PIN, DPI_BTN_PIN, BB_BTN_PIN, RP_BTN_PIN, FB_BTN_PIN}

////////////////////////////////////////////////////////////////////////////////

#define   WHEEL_FUN_ENABLE     1

#if WHEEL_FUN_ENABLE
#if 1
#define PIN_WHEEL_1             GPIO_PB6
#define PB6_OUTPUT_ENABLE   	0
#define PB6_INPUT_ENABLE   		1
#define PB6_DATA_OUT	   		1
#define PB6_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PB6  	GPIO_PIN_PULLUP_1M

#define PIN_WHEEL_2             GPIO_PB7
#define PB7_OUTPUT_ENABLE   	0
#define PB7_INPUT_ENABLE   		1
#define PB7_DATA_OUT	   		1
#define PB7_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PB7  	GPIO_PIN_PULLUP_1M
#else

#define PA2_OUTPUT_ENABLE   	0
#define PA2_INPUT_ENABLE   		1
#define PA2_DATA_OUT	   		1
#define PA2_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PA2  	GPIO_PIN_PULLUP_1M

#define PA3_OUTPUT_ENABLE   	0
#define PA3_INPUT_ENABLE   		1
#define PA3_DATA_OUT	   		1
#define PA3_FUNC     			AS_GPIO
#define PULL_WAKEUP_SRC_PA3  	GPIO_PIN_PULLUP_1M
#endif
#endif
//////////////////////////////////////////////////////////////////////////////////////////////////

#define PIN_SIF_MOTION			GPIO_PD2
#define PD2_INPUT_ENABLE		1
#define PD2_OUTPUT_ENABLE		0
#define PD2_DATA_OUT			1
#define PULL_WAKEUP_SRC_PD2		PM_PIN_PULLUP_1M

#define PIN_SENSOR_RST 			GPIO_PD1	
#define PD1_INPUT_ENABLE		0
#define PD1_OUTPUT_ENABLE		1
#define PD1_DATA_OUT			1
#define PULL_WAKEUP_SRC_PD1		PM_PIN_PULLUP_10K

#define PIN_SENSOR_MISO    		GPIO_PB0
#define PB0_FUNC    			AS_GPIO
#define PB0_INPUT_ENABLE		1
#define PB0_OUTPUT_ENABLE		0
#define PB0_DATA_OUT			1
#define PULL_WAKEUP_SRC_PB0 	PM_PIN_PULLUP_10K

#define PIN_SENSOR_MOSI    		GPIO_PB1
#define PB1_FUNC    			AS_GPIO
#define PB1_INPUT_ENABLE		0
#define PB1_OUTPUT_ENABLE		1
#define PB1_DATA_OUT			1
#define PULL_WAKEUP_SRC_PB1 	PM_PIN_PULLUP_10K

#define PIN_SENSOR_CS	        GPIO_PB3
#define PB3_INPUT_ENABLE	0
#define PB3_OUTPUT_ENABLE	1
#define PB3_DATA_OUT		1
#define PULL_WAKEUP_SRC_PB3     PM_PIN_PULLUP_10K

#define PIN_SENSOR_CLK          GPIO_PA0
#define PA0_FUNC                AS_GPIO
#define PA0_INPUT_ENABLE		0
#define PA0_OUTPUT_ENABLE		1
#define PA0_DATA_OUT			1
#define PULL_WAKEUP_SRC_PA0 	PM_PIN_PULLUP_10K

//////////////////////////////////////////////////////////////////////////////////////////////////
#define PIN_5V_DET              GPIO_PD6
#define PD6_FUNC                AS_GPIO
#define PD6_INPUT_ENABLE		1
#define PD6_OUTPUT_ENABLE		0
#define PD6_DATA_OUT			0
#define PULL_WAKEUP_SRC_PD6 	PM_PIN_UP_DOWN_FLOAT

//////////////////////////////////////////////////////////////////////////////////////////////////
#define PIN_MODE_DET            GPIO_PD7
#define PD7_FUNC                AS_GPIO
#define PD7_INPUT_ENABLE		1
#define PD7_OUTPUT_ENABLE		0
#define PD7_DATA_OUT			1
#define PULL_WAKEUP_SRC_PD7 	PM_PIN_UP_DOWN_FLOAT
//////////////////////////////////////////////////////////////////////////////////////////////////

#define PIN_ADC_CTRL            GPIO_PB5
#define PB5_FUNC                AS_GPIO
#define PB5_INPUT_ENABLE		0
#define PB5_OUTPUT_ENABLE		1
#define PB5_DATA_OUT			1
#define PULL_WAKEUP_SRC_PB5 	PM_PIN_UP_DOWN_FLOAT

/**
 *  @brief  Battery_check Configuration
 */
#if (BATT_CHECK_ENABLE)
    #define VBAT_CHANNEL_EN                     0

    #if VBAT_CHANNEL_EN
        /**     The battery voltage sample range is 1.8~3.5V    **/
    #else
        /**     if the battery voltage > 3.6V, should take some external voltage divider    **/
        #define ADC_INPUT_PIN_CHN               ADC_GPIO_PB4
    #endif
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
