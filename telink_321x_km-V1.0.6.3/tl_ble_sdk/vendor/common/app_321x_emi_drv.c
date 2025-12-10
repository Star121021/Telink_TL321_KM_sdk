/********************************************************************************************************
 * @file    emi.c
 *
 * @brief   This is the source file for TL321X
 *
 * @author  Driver Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd.
 *          All rights reserved.
 *
 *          The information contained herein is confidential property of Telink
 *          Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *          of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *          Co., Ltd. and the licensee or the terms described here-in. This heading
 *          MUST NOT be removed from this file.
 *
 *          Licensee shall not delete, modify or alter (or permit any third party to delete, modify, or
 *          alter) any information contained herein in whole or in part except as expressly authorized
 *          by Telink semiconductor (shanghai) Co., Ltd. Otherwise, licensee shall be solely responsible
 *          for any claim to the extent arising out of or relating to such deletion(s), modification(s)
 *          or alteration(s).
 *
 *          Licensees are granted free, non-transferable use of the information in this
 *          file under Mutual Non-Disclosure Agreement. NO WARRANTY of ANY KIND is provided.
 *
 *******************************************************************************************************/
#include "lib/include/emi.h"
#include "app_321x_emi_drv.h"

//#include "lib/include/stimer.h"
/**********************************************************************************************************************
 *                                           local macro                                                             *
 *********************************************************************************************************************/
#define EMI_STATE0       0x1234                        //Initial value of random number0
#define EMI_STATE1       0x5678                        //Initial value of random number1

static unsigned int  s_state0, s_state1;


/**
 * @brief      This function serves to set the CD mode correlation register
 * @return     none
 */
void app_rf_emi_tx_continue_setup(void)
{
    reg_rf_tx_mode1    = 0x0e;
    reg_rf_access_code = 0x00; // access code
    reg_rf_tx_mode2    = 0x80; // kick tx controller to wait data

    s_state0 = EMI_STATE0;
    s_state1 = EMI_STATE1;
}

/**
 * @brief      This function serves to update the CD mode data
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
void app_rf_emi_tx_continue_update_data(rf_mode_e rf_mode, rf_power_level_e power_level, signed char rf_chn, unsigned char pkt_type)
{
    rf_mode_init();
    switch (rf_mode) {
    case RF_MODE_BLE_1M_NO_PN:
        rf_set_ble_1M_NO_PN_mode();
        break;
    case RF_MODE_BLE_2M_NO_PN:
        rf_set_ble_2M_NO_PN_mode();
        break;
    case RF_MODE_LR_S2_500K:
        rf_set_ble_500K_mode();
        break;
    case RF_MODE_LR_S8_125K:
        rf_set_ble_125K_mode();
        break;
    case RF_MODE_ZIGBEE_250K:
        rf_set_zigbee_250K_mode();
        break;
    case RF_MODE_PRIVATE_1M:
        rf_set_pri_1M_mode();
        break;
    case RF_MODE_PRIVATE_2M:
        rf_set_pri_2M_mode();
        break;

    default:
        break;
    }
    rf_pn_disable();
    rf_set_chn(rf_chn);
    reg_rf_ll_ctrl0 = 0x45; // reset tx/rx state machine
    rf_set_power_level(power_level);
    rf_set_txmode();
    delay_us(150);
    app_rf_emi_tx_continue_setup();
    reg_rf_access_code = pkt_type; // 0:pbrs9  1:0x0f  2:0x55  3:0xaa  4:0xf0  5:0x00  6:0xff
}

/**
 * @brief      This function serves to generate random number.
 * @param[in]  state - the old random number.
 * @return     the new random number
 */
unsigned int app_emi_pn_gen(unsigned int state)
{
    unsigned int feed = 0;
    feed              = (state & 0x4000) >> 1;
    state ^= feed;
    state <<= 1;
    state = (state & 0xfffe) + ((state & 0x8000) >> 15);
    return state;
}


/**
 * @brief      This function serves to continue to run the CD mode.The missing three in the program is because 
 *             the original writing is problematic and will not be used.
 * @return     none
 */
void app_rf_continue_mode_run_for_dongle(void)
{
    if (1 == reg_rf_access_code) {
        write_reg32(EMI_TX_FIFO_ADDR, 0x0f0f0f0f);
    } else if (2 == reg_rf_access_code) {
        write_reg32(EMI_TX_FIFO_ADDR, 0x55555555);
    } else if (3 == reg_rf_access_code) {
        write_reg32(EMI_TX_FIFO_ADDR, 0xaaaaaaaa);
    } else if (4 == reg_rf_access_code) {
        write_reg32(EMI_TX_FIFO_ADDR, 0xf0f0f0f0);
    } else if (5 == reg_rf_access_code) {
        write_reg32(EMI_TX_FIFO_ADDR, 0);
    } else if (6 == reg_rf_access_code) {
        write_reg32(EMI_TX_FIFO_ADDR, 0xffffffff);
    } else {
        write_reg32(EMI_TX_FIFO_ADDR, (s_state0 << 16) + s_state1);
        s_state0 = app_emi_pn_gen(s_state0);
        s_state1 = app_emi_pn_gen(s_state1);
    }
}




