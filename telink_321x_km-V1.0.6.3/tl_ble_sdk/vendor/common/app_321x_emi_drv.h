/********************************************************************************************************
 * @file    emi.h
 *
 * @brief   This is the header file for TL321X
 *
 * @author  Driver Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#ifndef APP_321X_EMI_DRV_H_
#define APP_321X_EMI_DRV_H_

#include "lib/include/rf/rf_common.h"

/**********************************************************************************************************************
 *                                           global macro                                                             *
 *********************************************************************************************************************/
#define EMI_ACCESS_ADDR    0x140808
#define EMI_ACCESS_CODE    0x29417671
#define EMI_TX_PKT_PAYLOAD 37

#define EMI_TX_FIFO_ADDR REG_BASEBAND_BASE_ADDR + 0x1c //0x17001c

/**********************************************************************************************************************
 *                                         function declaration                                                    *
 *********************************************************************************************************************/

/**
 * @brief      This function serves to update the CD mode data.
 * @param[in]  rf_mode     - mode of RF.
 * @param[in]  power_level - power level of RF.
 * @param[in]  rf_chn      - channel of RF.
 * @param[in]  pkt_type    - The type of data sent.
 *    -#0:random
 *    -#1:0x0f
 *    -#2:0x55
 *    -#3:0xaa
 *    -#4:0xf0
 *    -#5:0x00
 *    -#6:0xff
 * @return     none
 */
void app_rf_emi_tx_continue_update_data(rf_mode_e rf_mode, rf_power_level_e power_level, signed char rf_chn, unsigned char pkt_type);

/**
 * @brief      This function serves to continue to run the CD mode
 * @return     none
 */
void app_rf_continue_mode_run(void);


/**
 * @brief      This function serves to continue to run the CD mode
 * @return     none
 */
void app_rf_continue_mode_run_for_dongle(void);


#endif
