/********************************************************************************************************
 * @file    app.c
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
#include "app_buffer.h"
#include "app_att.h"
#include "app_ui.h"
  
typedef u32 (*smp_info_custom_save_callback_t)(u16 connHandle, u32 current_addr, smp_param_save_t* smp_param);
typedef void (*smp_info_custom_load_callback_t)(u16 connHandle);

extern ble_sts_t blc_smp_initCustomBondingInfoEnable(u8 enable,smp_info_custom_save_callback_t custom_save_cb,smp_info_custom_load_callback_t custom_load_cb);
//ble_sts_t blc_smp_setCustomBondingInfoAddress(u16 connHandle, u8 cur_bondNum, u32 bond_flash_start_addr, u16* bond_flash_idx);
ble_sts_t blc_smp_setCustomBondingInfoAddress(u16 connHandle, u16 cur_bondNum, u32 bond_flash_start_addr, u32 *bond_flash_idx);

//void blt_set_adv_addrtype(u8 *pram);
u8 need_save_smp=0;
_attribute_data_retention_ u32 flash_sector_app_smp = 0xf1000;

_attribute_ble_data_retention_ u8 ble_status=0;
u16 conn_interval;
u16 conn_latency;
u8 connect_complete=0;
u8 need_enter_sleep=0;

#define LENGHT_USER_BOND_INF   384
 int binding_master_addr_idx;
_attribute_aligned_(4) smp_param_save_t smp_param_inf[4];//muti device addr

_attribute_ble_data_retention_ u8 ota_is_working = 0;
u16 connected_handle=0;
u32 battery_tick=0;
u8 low_battery_cnt=0;
u8 low_battery_flag=0;
u8 battery_power_off_cnt=0;

#define PARAMS_GROUP_LEN		5 //Connection parameter update check times
#define DEFAULT_INTERVAL		6
#define DEFAULT_LATENCY			0x2C //44
#define DEFAULT_TIMEOUT			300
_attribute_data_retention_ u8  conn_params_cout = 0;
_attribute_data_retention_ u32 conn_params_tick;

u8 my_devName[sizeof(DEVICE_NAME_STRING)] = DEVICE_NAME_STRING;
#define DEVICE_NAME_ADV_POSITION                             20

u8	tbl_advData[31] =
{

    0x02, 0x01, 0x05, 		// BLE limited discoverable mode and BR/EDR not supported
    0x03, 0x19, DEVICE_APPEARANCE & 0XFF, (DEVICE_APPEARANCE >> 8) & 0xff, // 384, Keyboard, Generic category,
    0x03, 0x03, 0x12, 0x18,	// incomplete list of service class UUIDs (0x1812-HID SERVICE, 180F-BATTERY)
    0x06, 0xff, 0x06, 0x00, 0x03, 0x00, 0x80,
    19, 0x09,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/**
 * @brief      set adv data  and scan responese  data
 * @param[in]  none
 * @return     none
 */
void set_adv_scanRsp_data(void)
{
	u8 id = flash_dev_info.mast_id;
	
    printf("---set_adv_type.binding_master_addr_idx:0x%04x, pair_flag:%d.mast_id=%d.\n", binding_master_addr_idx, pair_flag,flash_dev_info.mast_id);
	if(id > 3)
	{
        return;
	}
	blc_ll_setMaxAdvDelay_for_AdvEvent(MAX_DELAY_0MS);
	u8 direct_adv_flag = 0;
	u8 white_list_flag = ADV_FP_NONE;
	u32 *adr = (u32*)&smp_param_inf[id].peer_addr;
    if ((binding_master_addr_idx >= 0) && (pair_flag == 0)) //at least 1 bonding device exist
    {
        if ((adr[0] == 0)||(adr[0]==U32_MAX)) {
            printf("channel %d not bonded\n", flash_dev_info.mast_id);//not bonded
            set_pair_flag();
        } else if(smp_param_inf[id].peer_addr_type == 0) {
            //public addr
			//printf("channel %d bonded a public addr, direct\n", flash_dev_info.mast_id);
			#if 1
			blc_ll_clearWhiteList();     //clear whitelist
    		blc_ll_clearResolvingList(); //clear resolving list
			if(IS_RESOLVABLE_PRIVATE_ADDR(smp_param_inf[id].peer_addr_type, smp_param_inf[id].peer_addr))
			{
                blc_ll_addDeviceToResolvingList(0, smp_param_inf[id].peer_id_addr, smp_param_inf[id].peer_irk, NULL);//no local IRK
                blc_ll_setAddressResolutionEnable(1);
				printf("random addr wL is resolvable priver\n");
        	}
			else
			{
				//if not resolvable random address, add peer address to whitelist
				ll_whiteList_add(smp_param_inf[id].peer_addr_type, smp_param_inf[id].peer_addr);
				printf("random addr wL is not resolvable priver\n");
			}
			#endif
			direct_adv_flag = 1;

		} 
		else if (smp_param_inf[id].peer_addr_type == 1)
		{//random addr
			//printf("channel %d bonded a random addr, undirect\n", id);
			#if 1
			blc_ll_clearWhiteList();     //clear whitelist
    		blc_ll_clearResolvingList(); //clear resolving list

            /* peer IRK valid: not 16 0x00, not 16 0xFF */
            if (blc_app_isIrkValid(smp_param_inf[id].peer_irk)) 
            {
                /* peer device may use resolvable private address, should add peer irk to resolving list */
                blc_ll_addDeviceToResolvingList(smp_param_inf[id].peer_id_adrType, smp_param_inf[id].peer_id_addr, smp_param_inf[id].peer_irk, NULL);
                blc_ll_setAddressResolutionEnable(1);
            }

            if (IS_RESOLVABLE_PRIVATE_ADDR(smp_param_inf[id].peer_addr_type, smp_param_inf[id].peer_addr)) 
            {
                /* if resolvable random address, add peer identity address to WhiteList */
                blc_ll_addDeviceToWhiteList(smp_param_inf[id].peer_id_adrType, smp_param_inf[id].peer_id_addr);
                tlkapi_printf(APP_LOG_EN,"random addr wL is resolvable priver\n");
            }
            else
            {
                /* if not resolvable random address, add peer air packet address to WhiteList */
                blc_ll_addDeviceToWhiteList(smp_param_inf[id].peer_addr_type, smp_param_inf[id].peer_addr);
                tlkapi_printf(APP_LOG_EN,"random addr wL is not resolvable priver\n");
            }
    		white_list_flag = ADV_FP_ALLOW_SCAN_WL_ALLOW_CONN_WL;
	#endif
            tbl_advData[2] = 0x04;
        }
    }
    else
    {
        tbl_advData[2] = 0x05;
    }

    blc_ll_setAdvEnable(BLC_ADV_DISABLE);

	if(direct_adv_flag)
	{
        int ret=blc_ll_setAdvParam(ADV_INTERVAL_3_75MS, ADV_INTERVAL_3_75MS,
                               ADV_TYPE_CONNECTABLE_DIRECTED_HIGH_DUTY, OWN_ADDRESS_RANDOM,
                               BLE_ADDR_PUBLIC, smp_param_inf[id].peer_addr,
                               BLT_ENABLE_ADV_ALL,
                               ADV_FP_NONE);
	}
	else
	{
        blc_ll_setAdvParam(ADV_INTERVAL_20MS, ADV_INTERVAL_25MS,
                               ADV_TYPE_CONNECTABLE_UNDIRECTED, OWN_ADDRESS_RANDOM,
                               0,  NULL,
                               BLT_ENABLE_ADV_ALL,
                               white_list_flag);
    }

    u8 device_name_len = sizeof(DEVICE_NAME_STRING)-1;

    if (pair_flag) {
        my_devName[sizeof(DEVICE_NAME_STRING) - 1 -1] = '1' + flash_dev_info.mast_id;
        memcpy_(&tbl_advData[DEVICE_NAME_ADV_POSITION], my_devName, device_name_len);
        tbl_advData[DEVICE_NAME_ADV_POSITION - 2] = device_name_len+1;

        blc_ll_setAdvData((u8 *)tbl_advData, device_name_len + DEVICE_NAME_ADV_POSITION);
        blc_ll_setScanRspData(&tbl_advData[DEVICE_NAME_ADV_POSITION - 2], device_name_len + 2);
    } else {

        my_devName[sizeof(DEVICE_NAME_STRING) - 1 -1] = '1' + flash_dev_info.mast_id;
        memcpy_(&tbl_advData[DEVICE_NAME_ADV_POSITION], my_devName, device_name_len);
        tbl_advData[DEVICE_NAME_ADV_POSITION - 2] = device_name_len+1;


        u8 adv_scan_data[31];
        memcpy(&adv_scan_data[0], &tbl_advData[0], DEVICE_NAME_ADV_POSITION - 9);
        /* Delete user-defined broadcast content(Microsoft swift pair - 7 bytes)!!! */
        memcpy(&adv_scan_data[DEVICE_NAME_ADV_POSITION - 9], &tbl_advData[DEVICE_NAME_ADV_POSITION - 2], device_name_len + 2);
        blc_ll_setAdvData((u8 *)adv_scan_data, device_name_len + DEVICE_NAME_ADV_POSITION - 7);
        blc_ll_setScanRspData(&tbl_advData[DEVICE_NAME_ADV_POSITION - 2], device_name_len + 2);
    }
}



/**
 * @brief      BLE Connection complete event handler
 * @param[in]  p         Pointer point to event parameter buffer.
 * @return
 */
_attribute_ble_data_retention_ u8 dbg_req_cnt = 0;
int app_le_connection_complete_event_handle(u8 *p)
{
    hci_le_connectionCompleteEvt_t *pConnEvt = (hci_le_connectionCompleteEvt_t*) p;

    if (pConnEvt->status == BLE_SUCCESS) {

        tlkapi_send_string_data(APP_CONTR_EVT_LOG_EN, "[APP][EVT] Connection complete event", &pConnEvt->connHandle, sizeof(hci_le_connectionCompleteEvt_t) - 2);

        conn_interval = pConnEvt->connInterval;
        tlkapi_send_string_data(APP_CONTR_EVT_LOG_EN, "[APP][EVT] Connection interval", &conn_interval, 2);
        tlkapi_send_string_data(APP_CONTR_EVT_LOG_EN, "[APP][EVT] Connection latency", &pConnEvt->peripheralLatency, 2);

        #if (UI_LED_ENABLE)
            //led show connection state
            gpio_write(GPIO_LED_RED,1);
        #endif

        dev_char_info_insert_by_conn_event(pConnEvt);

        if (pConnEvt->role == ACL_ROLE_PERIPHERAL) {
            //bls_l2cap_requestConnParamUpdate(pConnEvt->connHandle, CONN_INTERVAL_20MS, CONN_INTERVAL_20MS, 49, CONN_TIMEOUT_4S);    // 1 second
			ble_status=CON_BEGIN_BLE_STATUS;
            connected_handle=pConnEvt->connHandle;
			tlkapi_printf(APP_LOG_EN, "Connected\r\n");
            blc_ll_setAdvEnable(BLC_ADV_DISABLE);
		}
    }

    return 0;
}


/**
 * @brief      BLE Disconnection event handler
 * @param[in]  p         Pointer point to event parameter buffer.
 * @return
 */
int app_disconnect_event_handle(u8 *p)
{
    hci_disconnectionCompleteEvt_t *pDisConn = (hci_disconnectionCompleteEvt_t*) p;
    ////tlkapi_send_string_data(APP_CONTR_EVT_LOG_EN, "[APP][EVT] disconnect event", &pDisConn->connHandle, 3);
    tlkapi_printf(APP_LOG_EN, "disconnect\r\n");
    ble_status=IDLE_BLE_STATUS;
    connected_handle=0;
    //terminate reason
    if (pDisConn->reason == HCI_ERR_CONN_TIMEOUT) {      //connection timeout

    } else if (pDisConn->reason == HCI_ERR_REMOTE_USER_TERM_CONN) { //peer device send terminate command on link layer

    }
    //central host disconnect( blm_ll_disconnect(current_connHandle, HCI_ERR_REMOTE_USER_TERM_CONN) )
    else if (pDisConn->reason == HCI_ERR_REMOTE_DEVICE_TERM_CONN_POWER_OFF) {
		need_enter_sleep=BLE_HOST_POWER_OFF_SLEEP;

    } else {

    }

    app_smp_info_init();
    dev_char_info_delete_by_connhandle(pDisConn->connHandle);
    blc_ll_setAdvEnable(BLC_ADV_DISABLE);

    if(active_disconnect_reason == MUTI_DEVICE_REBOOT_ANA)
    {
        save_dev_info_flash();
        user_reboot(MUTI_DEVICE_REBOOT_ANA);
    }


    return 0;
}

/**
 * @brief      BLE Connection update complete event handler
 * @param[in]  p         Pointer point to event parameter buffer.
 * @return
 */
int app_le_connection_update_complete_event_handle(u8 *p)
{
    hci_le_connectionUpdateCompleteEvt_t *pUpt = (hci_le_connectionUpdateCompleteEvt_t*) p;
    tlkapi_send_string_data(APP_CONTR_EVT_LOG_EN, "[APP][EVT] Connection Update Event", &pUpt->connHandle, 8);

    if (pUpt->status == BLE_SUCCESS) {
        conn_interval = pUpt->connInterval;
        tlkapi_send_string_data(APP_CONTR_EVT_LOG_EN, "[APP][EVT] Connection Update Event", &pUpt->connHandle, 8);
        tlkapi_printf(APP_CONTR_EVT_LOG_EN, "interval: %d, latency %d, timeout %d", pUpt->connInterval, pUpt->connLatency, pUpt->supervisionTimeout);
    }

    return 0;
}

//////////////////////////////////////////////////////////
// event call back
//////////////////////////////////////////////////////////
/**
 * @brief      BLE controller event handler call-back.
 * @param[in]  h       event type
 * @param[in]  p       Pointer point to event parameter buffer.
 * @param[in]  n       the length of event parameter.
 * @return
 */
int app_controller_event_callback(u32 h, u8 *p, int n)
{
    (void)n;
    if (h & HCI_FLAG_EVENT_BT_STD) { //Controller HCI event
        u8 evtCode = h & 0xff;

        //------------ disconnect -------------------------------------
        if (evtCode == HCI_EVT_DISCONNECTION_COMPLETE) { //connection terminate
            app_disconnect_event_handle(p);
        } else if (evtCode == HCI_EVT_LE_META) {         //LE Event
            u8 subEvt_code = p[0];

            //------hci le event: le connection complete event---------------------------------
            if (subEvt_code == HCI_SUB_EVT_LE_CONNECTION_COMPLETE) { // connection complete
                app_le_connection_complete_event_handle(p);
            }
            //--------hci le event: le adv report event ----------------------------------------
            else if (subEvt_code == HCI_SUB_EVT_LE_ADVERTISING_REPORT) { // ADV packet

            }
            //------hci le event: le connection update complete event-------------------------------
            else if (subEvt_code == HCI_SUB_EVT_LE_CONNECTION_UPDATE_COMPLETE) { // connection update
                app_le_connection_update_complete_event_handle(p);
            }
        }
    }

    return 0;

}

/**
 * @brief      BLE host event handler call-back.
 * @param[in]  h       event type
 * @param[in]  para    Pointer point to event parameter buffer.
 * @param[in]  n       the length of event parameter.
 * @return
 */
int app_host_event_callback(u32 h, u8 *para, int n)
{
    (void)para;
    (void)n;
    u8 event = h & 0xFF;

    tlkapi_send_string_data(APP_HOST_EVT_LOG_EN, "[APP][EVT] host event", &event, 1);

    switch (event) {
        case GAP_EVT_SMP_PAIRING_BEGIN:
        {

    } break;

        case GAP_EVT_SMP_PAIRING_SUCCESS:
        {
			gap_smp_pairingSuccessEvt_t *p = (gap_smp_pairingSuccessEvt_t *)para;

            if (p->bonding_result)
            {
                tlkapi_printf(APP_LOG_EN, "pair success\r\n");
            }
			else
			{
				pair_flag=0;
			}

    } break;

        case GAP_EVT_SMP_PAIRING_FAIL:
        {
            gap_smp_pairingFailEvt_t *p = (gap_smp_pairingFailEvt_t *)para;
            if (p->reason == PAIRING_FAIL_REASON_UNSPECIFIED_REASON)
            {
                blc_ll_disconnect(p->connHandle, HCI_ERR_REMOTE_USER_TERM_CONN); //push terminate cmd into ble TX buffer
            }

        }
        break;

        case GAP_EVT_SMP_CONN_ENCRYPTION_DONE:
        {
			gap_smp_connEncDoneEvt_t *p = (gap_smp_connEncDoneEvt_t *)para;
            
            if (p->re_connect == SMP_STANDARD_PAIR)  //first paring
            {
				ble_status=CON_FIRST_SMP_BLE_STATUS;
                tlkapi_printf(APP_LOG_EN, "SMP_first connected\r\n");
            }
            else if (p->re_connect == SMP_FAST_CONNECT)  //auto connect
            {
           
                ble_status=CON_RECONNECT_SMP_BLE_STATUS;
				connect_complete = 1;
                tlkapi_printf(APP_LOG_EN, "SMP_reconnected\r\n");
            }
            //connect_begin_tick = clock_time() | 1;

    } break;

        case GAP_EVT_SMP_SECURITY_PROCESS_DONE:
        {

    } break;

        case GAP_EVT_SMP_TK_DISPLAY:
        {

    } break;

        case GAP_EVT_SMP_TK_REQUEST_PASSKEY:
        {

    } break;

        case GAP_EVT_SMP_TK_REQUEST_OOB:
        {

    } break;

        case GAP_EVT_SMP_TK_NUMERIC_COMPARE:
        {

    } break;

        case GAP_EVT_ATT_EXCHANGE_MTU:
        {

    } break;

        case GAP_EVT_GATT_HANDLE_VALUE_CONFIRM:
        {

    } break;

        default:
        break;
    }

    return 0;
}

/**
 * @brief      BLE GATT data handler call-back.
 * @param[in]  connHandle     connection handle.
 * @param[in]  pkt             Pointer point to data packet buffer.
 * @return
 */
int app_gatt_data_handler(u16 connHandle, u8 *pkt)
{
    if (dev_char_get_conn_role_by_connhandle(connHandle) == ACL_ROLE_CENTRAL) { //GATT data for Central
        rf_packet_att_t *pAtt = (rf_packet_att_t*) pkt;

        dev_char_info_t *dev_info = dev_char_info_search_by_connhandle(connHandle);
        if (dev_info) {
            //-------    user process ------------------------------------------------
            if (pAtt->opcode == ATT_OP_HANDLE_VALUE_NOTI) {

            } else if (pAtt->opcode == ATT_OP_HANDLE_VALUE_IND) {

            }
        }

        /* The Central does not support GATT Server by default */
        if (!(pAtt->opcode & 0x01)) {
            switch (pAtt->opcode) {
            case ATT_OP_FIND_INFO_REQ:
            case ATT_OP_FIND_BY_TYPE_VALUE_REQ:
            case ATT_OP_READ_BY_TYPE_REQ:
            case ATT_OP_READ_BY_GROUP_TYPE_REQ:
                blc_gatt_pushErrResponse(connHandle, pAtt->opcode, pAtt->handle, ATT_ERR_ATTR_NOT_FOUND);
                break;
            case ATT_OP_READ_REQ:
            case ATT_OP_READ_BLOB_REQ:
            case ATT_OP_READ_MULTI_REQ:
            case ATT_OP_WRITE_REQ:
            case ATT_OP_PREPARE_WRITE_REQ:
                blc_gatt_pushErrResponse(connHandle, pAtt->opcode, pAtt->handle, ATT_ERR_INVALID_HANDLE);
                break;
            case ATT_OP_EXECUTE_WRITE_REQ:
            case ATT_OP_HANDLE_VALUE_CFM:
            case ATT_OP_WRITE_CMD:
            case ATT_OP_SIGNED_WRITE_CMD:
                //ignore
                break;
            default:  //no action
                break;
            }
        }
    } else { //GATT data for Peripheral

    }

    return 0;
}

/**
 * @brief      callBack function of LinkLayer Event "BLT_EV_FLAG_SUSPEND_EXIT"
 * @param[in]  e - LinkLayer Event type
 * @param[in]  p - data pointer of event
 * @param[in]  n - data length of event
 * @return     none
 */
_attribute_ram_code_ void user_set_flag_suspend_exit(u8 e, u8 *p, int n)
{
    (void)e;
    (void)p;
    (void)n;
    rf_set_power_level_index(RF_POWER_NORMAL);//set tx pwr
}


_attribute_ram_code_ void ble_remote_set_sleep_wakeup(u8 e, u8 *p, int n)
{
        if (suspend_wake_up_enable && (blc_ll_getBleCurrentState() == BLE_STATUS_CONNECTED) && (((u32)(blc_pm_getWakeupSystemTick() - clock_time())) > 20 * SYSTEM_TIMER_TICK_1MS)) //suspend time > 30ms.add gpio wakeup
        {
            blc_pm_setWakeupSource(PM_WAKEUP_PAD);  //gpio pad wakeup suspend/deepsleep
#if WHEEL_FUN_ENABLE
            wheel_set_wakeup_level_suspend(1);
#endif
#if BUTTON_FUN_ENABLE
            btn_set_wakeup_level_suspend(1);
#endif
#if SENSOR_FUN_ENABLE
            sensor_set_wakeup_level_suspend(1);
#endif
        }
}


#if (BATT_CHECK_ENABLE)  //battery check must do before OTA relative operation

_attribute_data_retention_    u32    lowBattDet_tick   = 0;

/**
 * @brief        this function is used to process battery power.
 *                 The low voltage protection threshold 2.0V is an example and reference value. Customers should
 *                 evaluate and modify these thresholds according to the actual situation. If users have unreasonable designs
 *                 in the hardware circuit, which leads to a decrease in the stability of the power supply network, the
 *                 safety thresholds must be increased as appropriate.
 * @param[in]    none
 * @return      none
 */
_attribute_ram_code_ void user_battery_power_check(u16 alarm_vol_mv)
{
    /*For battery-powered products, as the battery power will gradually drop, when the voltage is low to a certain
      value, it will cause many problems.
        a) When the voltage is lower than operating voltage range of chip, chip can no longer guarantee stable operation.
        b) When the battery voltage is low, due to the unstable power supply, the write and erase operations
            of Flash may have the risk of error, causing the program firmware and user data to be modified abnormally,
            and eventually causing the product to fail. */
    if(alarm_vol_mv==0)
    {
		if (analog_read(USED_DEEP_ANA_REG) & LOW_BATT_FLG)
		{
			battery_power_off_cnt=1;
			low_battery_cnt=1;
		}
    }

    app_battery_power_check(2500);

    tlkapi_printf(APP_LOG_EN, "vol_mv = %d\r\n",batt_vol_mv);
    tlkapi_printf(APP_LOG_EN, "bat = %d\r\n",batt_vol_mv * 4 / 3);

    get_battery_levle(batt_vol_mv);
    /*
     * BATT --100K -- 300K --GND
     */
	if(batt_vol_mv < 2250) // power off  battery:3000mv  3000*3/4
	{
		battery_power_off_cnt++;
		if(battery_power_off_cnt>2)
		{
            u32 led_pin = 0; //led pin
            if (fun_mode == RF_1M_BLE_MODE)//ble mode
            {
                led_pin = BLE_LED;//ble led
            }
            else
            {
                led_pin = D24G_LED;//24g led
            }
            gpio_set_output_en(led_pin, 1);     //output enable
            for(int k=0;k<10;k++)
            {
#if (APP_WATCHDOG_ENABLE)  //wd en
                wd_clear(); //clear watch dog
#endif
                gpio_write(LED_R, 1);//on
                sleep_us(150000);//150ms

                gpio_write(led_pin, 0);//off
                sleep_us(150000);//150ms
            }
            gpio_set_output_en(led_pin, 0);//output dis
			analog_write_reg8(USED_DEEP_ANA_REG, analog_read_reg8(USED_DEEP_ANA_REG) | LOW_BATT_FLG);
			app_enter_sleep(LOW_POWER_OFF_SLEEP);
		}
	}
	else
	{
		battery_power_off_cnt=0;
	}

	if(batt_vol_mv<2400) //battery=3200 mv  3200*3/4
	{
		low_battery_cnt++;
	}
	else
	{
        low_battery_cnt=0;
        low_battery_flag = 0;
	}
	if(low_battery_cnt>2)
	{
		low_battery_flag=1;
	}
    
}

#endif

#if (APP_FLASH_PROTECTION_ENABLE)

/**
 * @brief      flash protection operation, including all locking & unlocking for application
 *                handle all flash write & erase action for this demo code. use should add more more if they have more flash operation.
 * @param[in]  flash_op_evt - flash operation event, including application layer action and stack layer action event(OTA write & erase)
 *                attention 1: if you have more flash write or erase action, you should should add more type and process them
 *                attention 2: for "end" event, no need to pay attention on op_addr_begin & op_addr_end, we set them to 0 for
 *                                stack event, such as stack OTA write new firmware end event
 * @param[in]  op_addr_begin - operating flash address range begin value
 * @param[in]  op_addr_end - operating flash address range end value
 *                attention that, we use: [op_addr_begin, op_addr_end)
 *                e.g. if we write flash sector from 0x10000 to 0x20000, actual operating flash address is 0x10000 ~ 0x1FFFF
 *                        but we use [0x10000, 0x20000):  op_addr_begin = 0x10000, op_addr_end = 0x20000
 * @return     none
 */
_attribute_data_retention_ u16  flash_lockBlock_cmd;
void app_flash_protection_operation(u8 flash_op_evt, u32 op_addr_begin, u32 op_addr_end)
{
    (void)op_addr_begin;
    (void)op_addr_end;
    if (flash_op_evt == FLASH_OP_EVT_APP_INITIALIZATION) {
        /* ignore "op addr_begin" and "op addr_end" for initialization event
         * must call "flash protection_init" first, will choose correct flash protection relative API according to current internal flash type in MCU */
        flash_protection_init();

        /* just sample code here, protect all flash area for old firmware and OTA new firmware.
         * user can change this design if have other consideration */
        u32  app_lockBlock = 0;
        #if (BLE_OTA_SERVER_ENABLE)
            u32 multiBootAddress = blc_ota_getCurrentUsedMultipleBootAddress();
            if(multiBootAddress == MULTI_BOOT_ADDR_0x20000){
                app_lockBlock = FLASH_LOCK_FW_LOW_256K;
        } else if (multiBootAddress == MULTI_BOOT_ADDR_0x40000) {
                app_lockBlock = FLASH_LOCK_FW_LOW_512K;
        } else if (multiBootAddress == MULTI_BOOT_ADDR_0x80000) {
                /* attention that 1M capacity flash can not lock all 1M area, should leave some upper sector
                 * for system data(SMP storage data & calibration data & MAC address) and user data
                 * will use a approximate value */
                app_lockBlock = FLASH_LOCK_FW_LOW_1M;
            }
        #else
            app_lockBlock = FLASH_LOCK_FW_LOW_512K; //just demo value, user can change this value according to application
        #endif


        flash_lockBlock_cmd = flash_change_app_lock_block_to_flash_lock_block(app_lockBlock);

        if(blc_flashProt.init_err){
            tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] flash protection initialization error!!!\n");
        }

        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] initialization, lock flash\n");
        flash_lock(flash_lockBlock_cmd);
    }
#if (BLE_OTA_SERVER_ENABLE)
    else if (flash_op_evt == FLASH_OP_EVT_STACK_OTA_CLEAR_OLD_FW_BEGIN) {
        /* OTA clear old firmware begin event is triggered by stack, in "blc ota_initOtaServer_module", rebooting from a successful OTA.
         * Software will erase whole old firmware for potential next new OTA, need unlock flash if any part of flash address from
         * "op addr_begin" to "op addr_end" is in locking block area.
         * In this sample code, we protect whole flash area for old and new firmware, so here we do not need judge "op addr_begin" and "op addr_end",
         * must unlock flash */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA clear old FW begin, unlock flash\n");
        flash_unlock();
    } else if (flash_op_evt == FLASH_OP_EVT_STACK_OTA_CLEAR_OLD_FW_END) {
        /* ignore "op addr_begin" and "op addr_end" for END event
         * OTA clear old firmware end event is triggered by stack, in "blc ota_initOtaServer_module", erasing old firmware data finished.
         * In this sample code, we need lock flash again, because we have unlocked it at the begin event of clear old firmware */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA clear old FW end, restore flash locking\n");
        flash_lock(flash_lockBlock_cmd);
    } else if (flash_op_evt == FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_BEGIN) {
        /* OTA write new firmware begin event is triggered by stack, when receive first OTA data PDU.
         * Software will write data to flash on new firmware area,  need unlock flash if any part of flash address from
         * "op addr_begin" to "op addr_end" is in locking block area.
         * In this sample code, we protect whole flash area for old and new firmware, so here we do not need judge "op addr_begin" and "op addr_end",
         * must unlock flash */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA write new FW begin, unlock flash\n");
        flash_unlock();
    } else if (flash_op_evt == FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_END) {
        /* ignore "op addr_begin" and "op addr_end" for END event
         * OTA write new firmware end event is triggered by stack, after OTA end or an OTA error happens, writing new firmware data finished.
         * In this sample code, we need lock flash again, because we have unlocked it at the begin event of write new firmware */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA write new FW end, restore flash locking\n");
        flash_lock(flash_lockBlock_cmd);
    }
#endif
    /* add more flash protection operation for your application if needed */
}


#endif

/**
 * @brief      set deveice  bluetooth address
 * @param[in]  none
 * @return     none
 */

void app_set_mac(void)
{
	mac_public[5] = 0XD0 | (flash_dev_info.mast_id + 1);
	if (pair_flag)
    {
 	   mac_public[4] = flash_dev_info.slave_mac_addr[flash_dev_info.mast_id] + 1;
    }
    else
    {
 	   mac_public[4] = flash_dev_info.slave_mac_addr[flash_dev_info.mast_id];
    }
    tlkapi_send_string_data(APP_LOG_EN, "mac_public", mac_public, 6);
}
/**
 * @brief      load  smp information from flash 
 * @param[in]  none
 * @return     none
 */

void app_smp_info_init(void)
{
	u8 idx = flash_dev_info.mast_id;
	if(idx < 4)
	{
		u8* src= &smp_param_inf[0].flag;
		u32 *adr = (u32*)&smp_param_inf[idx].peer_addr;
        tlkapi_send_string_data(APP_LOG_EN, "flash_sector_app_smp", &flash_sector_app_smp, 4);
		binding_master_addr_idx = flash_info_load(flash_sector_app_smp, src, LENGHT_USER_BOND_INF);
		if((binding_master_addr_idx < 0)) 
		{
            pair_flag = 1;
            tlkapi_send_string_data(APP_LOG_EN, "app_smp_info_init pair_flag = 1", 0, 0);
			return;
		}
	}
}
/**
 * @brief      save smp information to flash  wheen pair success  
 * @param[in]  none
 * @return     none
 */

void app_save_smp_to_flash(void)
{
	u8* src = &smp_param_inf[0].flag;

	save_data_to_flash(flash_sector_app_smp, LENGHT_USER_BOND_INF, &src[0],&binding_master_addr_idx);

	flash_dev_info.slave_mac_addr[flash_dev_info.mast_id] = mac_public[4];
	save_data_to_flash(flash_sector_2p4_inf, sizeof(ST_FLASH_DEV_INFO), (u8 *)&flash_dev_info.dongle_id, &dev_info_idx);
}
/**
 * @brief      Parameters passed by the BLE protocol stack
 * @param[in]  none
 * @return     0
 */

_attribute_ram_code_sec_ u32 app_smp_info_custom_save_callback(u16 connHandle, u32 current_addr, smp_param_save_t* smp_param)
{
	
	//(void)current_addr;
	//smp_write_flash_page(CUSTOM_SMP_INFO_ADDR, sizeof(smp_param_save_t), (u8*)smp_param);
	if(pair_flag==1)
	{
		pair_flag = 0;
		need_save_smp = 1;
		memcpy_((u8*)&smp_param_inf[flash_dev_info.mast_id].flag, &smp_param->flag, sizeof(smp_param_save_t));
		
	}
	return 0;
}

/**
 * @brief      When reconnecting, pass the SMP information to the underlying protocol stack
 * @param[in]  none
 * @return    none
 */

_attribute_ram_code_sec_ void app_smp_info_custom_load_callback(u16 connHandle)
{
    u32 offset = 0;

    u32 start_addr = flash_sector_app_smp + binding_master_addr_idx + flash_dev_info.mast_id * sizeof(smp_param_save_t);
    blc_smp_setCustomBondingInfoAddress(connHandle,1, start_addr,(u32 *)&offset);
}
/**
 * @brief      receive ota start  command and callback this function
 * @param[in]  none
 * @return     none
 */

void app_ota_start(void)
{
	gpio_set_level(BLE_LED,LED_ON_HW);
}

/**
 * @brief      ota is end  and callback this function ,show ota result
 * @param[in]  ota result  0: success ,other: fail
 * @return     none
 */


void app_ota_result(int result)
{
	if(result!=OTA_SUCCESS)
	{
		 for (int i = 0; i < 4; i++)
        {
            gpio_write(BLE_LED, LED_ON_HW);
            sleep_us(250000);
            gpio_write(BLE_LED, LED_OFF_HW);
            sleep_us(250000);
        }
	}
}

/**
 * @brief        user initialization when MCU power on or wake_up from deepSleep mode
 * @param[in]    none
 * @return      none
 */
_attribute_no_inline_ void user_init_normal(void)
{
#if 0
//////////////////////////// basic hardware Initialization  Begin //////////////////////////////////
    /* random number generator must be initiated here( in the beginning of user_init_normal).
     * When deepSleep retention wakeUp, no need initialize again */
    random_generator_init();

    #if (TLKAPI_DEBUG_ENABLE)
        tlkapi_debug_init();
        blc_debug_enableStackLog(STK_LOG_NONE);
    #endif

    #if (BATT_CHECK_ENABLE)
    /*The SDK must do a quick low battery detect during user initialization instead of waiting
      until the main_loop. The reason for this process is to avoid application errors that the device
      has already working at low power.
      Considering the working voltage of MCU and the working voltage of flash, if the Demo is set below 2.0V,
      the chip will alarm and deep sleep (Due to PM does not work in the current version of B92, it does not go
      into deepsleep), and once the chip is detected to be lower than 2.0V, it needs to wait until the voltage rises to 2.2V,
      the chip will resume normal operation. Consider the following points in this design:
        At 2.0V, when other modules are operated, the voltage may be pulled down and the flash will not
        work normally. Therefore, it is necessary to enter deepsleep below 2.0V to ensure that the chip no
        longer runs related modules;
        When there is a low voltage situation, need to restore to 2.2V in order to make other functions normal,
        this is to ensure that the power supply voltage is confirmed in the charge and has a certain amount of
        power, then start to restore the function can be safer.*/


        user_battery_power_check(2000);
    #endif

    blc_readFlashSize_autoConfigCustomFlashSector();

    /* attention that this function must be called after "blc readFlashSize_autoConfigCustomFlashSector" !!!*/
    blc_app_loadCustomizedParameters_normal();

    #if (APP_FLASH_PROTECTION_ENABLE)
        app_flash_protection_operation(FLASH_OP_EVT_APP_INITIALIZATION, 0, 0);
        blc_appRegisterStackFlashOperationCallback(app_flash_protection_operation); //register flash operation callback for stack
    #endif

//////////////////////////// basic hardware Initialization  End /////////////////////////////////
#endif



//////////////////////////// BLE stack Initialization  Begin //////////////////////////////////

    if(deep_flag == POWER_ON_ANA && gpio_get_level(DPI_BTN_PIN)==0)
    {
        pair_flag = 1;
        tlkapi_send_string_data(APP_LOG_EN, "user_init_normal pair_flag = 1", 0, 0);
    }
	app_smp_info_init();

	app_set_mac();

    //////////// LinkLayer Initialization  Begin /////////////////////////
    blc_ll_initBasicMCU();

    blc_ll_initStandby_module(mac_public);
    blc_ll_setRandomAddr(mac_public);

    blc_ll_initLegacyAdvertising_module();

    blc_ll_initAclConnection_module();

    blc_ll_initAclPeriphrRole_module();

    blc_ll_setMaxConnectionNumber(ACL_CENTRAL_MAX_NUM, ACL_PERIPHR_MAX_NUM);

    blc_ll_setAclConnMaxOctetsNumber(ACL_CONN_MAX_RX_OCTETS, ACL_CENTRAL_MAX_TX_OCTETS, ACL_PERIPHR_MAX_TX_OCTETS);

    /* all ACL connection share same RX FIFO */
    blc_ll_initAclConnRxFifo(app_acl_rx_fifo, ACL_RX_FIFO_SIZE, ACL_RX_FIFO_NUM);
    /* ACL Peripheral TX FIFO */
    blc_ll_initAclPeriphrTxFifo(app_acl_per_tx_fifo, ACL_PERIPHR_TX_FIFO_SIZE, ACL_PERIPHR_TX_FIFO_NUM, ACL_PERIPHR_MAX_NUM);
    //////////// LinkLayer Initialization  End /////////////////////////

    //////////// HCI Initialization  Begin /////////////////////////
    blc_hci_registerControllerDataHandler(blc_l2cap_pktHandler);

    blc_hci_registerControllerEventHandler(app_controller_event_callback); //controller hci event to host all processed in this func

    //bluetooth event
    blc_hci_setEventMask_cmd(HCI_EVT_MASK_DISCONNECTION_COMPLETE);

    //bluetooth low energy(LE) event
    blc_hci_le_setEventMask_cmd(HCI_LE_EVT_MASK_CONNECTION_COMPLETE | HCI_LE_EVT_MASK_ADVERTISING_REPORT | HCI_LE_EVT_MASK_CONNECTION_UPDATE_COMPLETE);
    //////////// HCI Initialization  End /////////////////////////

    //////////// Host Initialization  Begin /////////////////////////
    /* Host Initialization */
    /* GAP initialization must be done before any other host feature initialization !!! */
    blc_gap_init();

    /* L2CAP data buffer Initialization */
    blc_l2cap_initAclPeripheralBuffer(app_per_l2cap_rx_buf, PERIPHR_L2CAP_BUFF_SIZE, app_per_l2cap_tx_buf, PERIPHR_L2CAP_BUFF_SIZE);

    blc_att_setPeripheralRxMtuSize(PERIPHR_ATT_RX_MTU);   ///must be placed after "blc_gap_init"

    /* GATT Initialization */
    my_gatt_init();

    blc_gatt_register_data_handler(app_gatt_data_handler);

    /* SMP Initialization */
    #if (ACL_PERIPHR_SMP_ENABLE || ACL_CENTRAL_SMP_ENABLE)

        blc_smp_configPairingSecurityInfoStorageAddressAndSize(flash_sector_smp_storage, FLASH_SMP_PAIRING_MAX_SIZE);
        blc_smp_initCustomBondingInfoEnable(1, app_smp_info_custom_save_callback, app_smp_info_custom_load_callback);

	#if (ACL_CENTRAL_SMP_ENABLE)
    blc_smp_setSecurityLevel_central(Unauthenticated_Pairing_with_Encryption); // Equivalent to LE_Security_Mode_1_Level_2
    #else
    blc_smp_setSecurityLevel_central(No_Security);
    #endif

    #if (ACL_PERIPHR_SMP_ENABLE)  //Peripheral SMP Enable
        blc_smp_setSecurityLevel_periphr(Unauthenticated_Pairing_with_Encryption);  //LE_Security_Mode_1_Level_2
    #else
    blc_smp_setSecurityLevel_periphr(No_Security);
    #endif

    blc_smp_smpParamInit();

	blc_smp_configSecurityRequestSending(SecReq_NOT_SEND, SecReq_NOT_SEND, 1000); //if not set, default is:  send "security request" immediately after link layer connection established(regardless of new connection or reconnection )
#endif //#if (ACL_PERIPHR_SMP_ENABLE || ACL_CENTRAL_SMP_ENABLE)


    //host(GAP/SMP/GATT/ATT) event process: register host event callback and set event mask
    blc_gap_registerHostEventHandler( app_host_event_callback );
    blc_gap_setEventMask( GAP_EVT_MASK_SMP_PAIRING_BEGIN            |  \
                          GAP_EVT_MASK_SMP_PAIRING_SUCCESS          |  \
                          GAP_EVT_MASK_SMP_PAIRING_FAIL             |  \
                          GAP_EVT_MASK_SMP_SECURITY_PROCESS_DONE    |  \
                          GAP_EVT_MASK_SMP_CONN_ENCRYPTION_DONE     |  \
                          GAP_EVT_MASK_ATT_EXCHANGE_MTU);
    blc_att_setServerDataPendingTime_upon_ClientCmd(0);
    blc_att_holdAttributeResponsePayloadDuringPairingPhase(1);
    //////////// Host Initialization  End /////////////////////////

    /* Check if any Stack(Controller & Host) Initialization error after all BLE initialization done.
     * attention: user can not delete !!! */
    u32 error_code1 = blc_contr_checkControllerInitialization();
    u32 error_code2 = blc_host_checkHostInitialization();
    if(error_code1 != INIT_SUCCESS || error_code2 != INIT_SUCCESS){
        /* It's recommended that user set some UI alarm to know the exact error, e.g. LED shine, print log */
        #if (UI_LED_ENABLE)
            gpio_write(GPIO_LED_RED, LED_ON_LEVEL);
        #endif

        #if (TLKAPI_DEBUG_ENABLE)
            tlkapi_printf(APP_LOG_EN, "[APP][INI] Stack INIT ERROR 0x%04x, 0x%04x", error_code1, error_code2);
            while(1){
                tlkapi_debug_handler();
            }
        #else
        while (1)
            ;
        #endif
    }

//////////////////////////// BLE stack Initialization  End //////////////////////////////////

//////////////////////////// User Configuration for BLE application ////////////////////////////

    //blc_ll_setAdvData(tbl_advData, sizeof(tbl_advData));
    //blc_ll_setScanRspData(tbl_scanRsp, sizeof(tbl_scanRsp));
   // set_adv_scanRsp_data();
   // blc_ll_setAdvParam(ADV_INTERVAL_20MS, ADV_INTERVAL_25MS, ADV_TYPE_CONNECTABLE_UNDIRECTED, OWN_ADDRESS_PUBLIC, 0, NULL, BLT_ENABLE_ADV_ALL, ADV_FP_NONE);
    //blc_ll_setAdvEnable(BLC_ADV_DISABLE);  //ADV enable
    //blc_ll_setMaxAdvDelay_for_AdvEvent(MAX_DELAY_0MS);

#if (BLE_APP_PM_ENABLE)
        blc_ll_initPowerManagement_module();
        blc_pm_setSleepMask(PM_SLEEP_LEG_ADV | PM_SLEEP_ACL_PERIPHR);

        #if (PM_DEEPSLEEP_RETENTION_ENABLE)
            blc_app_setDeepsleepRetentionSramSize();
            blc_pm_setDeepsleepRetentionEnable(PM_DeepRetn_Enable);
            blc_pm_setDeepsleepRetentionThreshold(95);

            #if(MCU_CORE_TYPE == MCU_CORE_B91)
                blc_pm_setDeepsleepRetentionEarlyWakeupTiming(580);
            #elif (MCU_CORE_TYPE == MCU_CORE_B92)
                blc_pm_setDeepsleepRetentionEarlyWakeupTiming(580);
            #elif(MCU_CORE_TYPE == MCU_CORE_TL321X)
                blc_pm_setDeepsleepRetentionEarlyWakeupTiming(510);
            #elif(MCU_CORE_TYPE == MCU_CORE_TL721X)
                blc_pm_setDeepsleepRetentionEarlyWakeupTiming(560);
            #endif
        #else
            blc_pm_setDeepsleepRetentionEnable(PM_DeepRetn_Disable);
        #endif

        blc_ll_registerTelinkControllerEventCallback (BLT_EV_FLAG_SUSPEND_EXIT, &user_set_flag_suspend_exit);
        blc_ll_registerTelinkControllerEventCallback (BLT_EV_FLAG_SLEEP_ENTER, &ble_remote_set_sleep_wakeup);
    #endif

    #if (BLE_OTA_SERVER_ENABLE)
        #if (TLKAPI_DEBUG_ENABLE)
            /* user can enable OTA flow log in BLE stack */
            //blc_debug_addStackLog(STK_LOG_OTA_FLOW);
        #endif

        blc_ota_initOtaServer_module();
        blc_ota_setOtaProcessTimeout(120);
		blc_ota_registerOtaStartCmdCb(app_ota_start);//ota mode enter
		blc_ota_registerOtaResultIndicationCb(app_ota_result);
    #endif
////////////////////////////////////////////////////////////////////////////////////////////////

    tlkapi_send_string_data(APP_LOG_EN, "user_init_normal over", 0, 0);
}

/**
 * @brief        user initialization when MCU wake_up from deepSleep_retention mode
 * @param[in]    none
 * @return      none
 */
_attribute_ram_code_ void user_init_deepRetn(void)
{
#if (PM_DEEPSLEEP_RETENTION_ENABLE)
    blc_app_loadCustomizedParameters_deepRetn();

    blc_ll_initBasicMCU();   //mandatory

    blc_ll_recoverDeepRetention();

    DBG_CHN0_HIGH;    //debug
    irq_enable();

    #if (UI_KEYBOARD_ENABLE)
        /////////// keyboard GPIO wakeup init ////////
        u32 pin[] = KB_DRIVE_PINS;
        for (unsigned int i=0; i<(sizeof (pin)/sizeof(*pin)); i++){
            cpu_set_gpio_wakeup (pin[i], WAKEUP_LEVEL_HIGH, 1);  //drive pin pad high level wakeup deepsleep
        }
    #endif

    #if (BATT_CHECK_ENABLE)
        adc_hw_initialized=0;
    #endif

    #if (TLKAPI_DEBUG_ENABLE)
        tlkapi_debug_deepRetn_init();
    #endif
#endif
}

/**
 * @brief        app_process_power_management
 * @param[in]    none
 * @return      none
 */

void app_process_power_management(void)
{
#if (BLE_APP_PM_ENABLE)
    //Log needs to be output ASAP, and UART invalid after suspend. So Log disable sleep.
    //User tasks can go into suspend, but no deep sleep. So we use manual latency.
    if (tlkapi_debug_isBusy() || vbus_status) {
        blc_pm_setSleepMask(PM_SLEEP_DISABLE);
    } else {
        blc_pm_setSleepMask(PM_SLEEP_LEG_ADV | PM_SLEEP_ACL_PERIPHR);

        if (ota_is_working || DEVICE_LED_BUSY || key_value || (loop_cnt < LONG_SUSPEND_TIMER)){
            bls_pm_setManualLatency(0);
            blc_pm_setWakeupSource(0);

            if(suspend_wake_up_enable)
            {
            #if WHEEL_FUN_ENABLE
                wheel_set_wakeup_level_suspend(0);
            #endif
            #if BUTTON_FUN_ENABLE
                btn_set_wakeup_level_suspend(0);
            #endif
            #if SENSOR_FUN_ENABLE
                sensor_set_wakeup_level_suspend(0);
            #endif
            }

            suspend_wake_up_enable = 0;
        } else {
            loop_cnt = LONG_SUSPEND_TIMER + 1;
            blc_pm_setWakeupSource(PM_WAKEUP_PAD);

            if(suspend_wake_up_enable == 0)
            {
                #if WHEEL_FUN_ENABLE
                wheel_set_wakeup_level_suspend(1);
                #endif
                #if BUTTON_FUN_ENABLE
                btn_set_wakeup_level_suspend(1);
                #endif
                #if SENSOR_FUN_ENABLE
                sensor_set_wakeup_level_suspend(1);
                #endif
            }
            suspend_wake_up_enable = 1;
        }
    }
#endif
}
/**
 * @brief        battery check handle
 * @param[in]    none
 * @return      none
 */

void app_bat_check_handle(void)
{
#if (BATT_CHECK_ENABLE)
   static u8 flag=0;
   /*The frequency of low battery detect is controlled by the variable lowBattDet_tick, which is executed every
	500ms in the demo. Users can modify this time according to their needs.*/
	if(vbus_status==0)
	{
        if(clock_time_exceed(lowBattDet_tick, 5000000))
        {
            lowBattDet_tick = clock_time();
            user_battery_power_check(2000);
        }
        if(low_battery_flag)
        {
            if(clock_time_exceed(battery_tick, 1000000))
            {
                battery_tick=clock_time();
                led_bat_lvd();
           }
        }
    }
   #endif
}

void ble_ui_loop(void)
{
    u8 buf[7] = {0, 0, 0, 0, 0, 0, 0};

    app_ble_check_connect_status();
    app_ble_get_sensor_data();

    if(active_disconnect_reason)
    {
        buf[0] = 0;//btn
        blc_atts_sendHandleValueNotify(conn_dev_list[ACL_CENTRAL_MAX_NUM].conn_handle, HID_MOUSE_REPORT_INPUT_DP_H, buf, 6);
        blc_ll_disconnect(conn_dev_list[ACL_CENTRAL_MAX_NUM].conn_handle, HCI_ERR_REMOTE_USER_TERM_CONN);
        return;
    }


    if(has_new_mouse_data)
    {
        has_new_mouse_data = 0;
        reset_idle_status();
        buf[0] = ms_data.btn;
        memcpy_(&buf[1], (u8*)&ms_data.x, 6);

        if(connect_complete)
        {
            u8 ret = blc_atts_sendHandleValueNotify(conn_dev_list[ACL_CENTRAL_MAX_NUM].conn_handle, HID_MOUSE_REPORT_INPUT_DP_H, buf, 6);
            if(ret == BLE_SUCCESS)
            {
                ms_data.z_wheel = 0;
            }
        }
        else
        {
            ms_data.z_wheel = 0;
        }
        ms_data.x=0;
        ms_data.y=0;
    }
#if BATT_CHECK_ENABLE  //batt check en
    else if (need_batt_data_notify) //notify batt
    {
        u8 status = blc_atts_sendHandleValueNotify(conn_dev_list[ACL_CENTRAL_MAX_NUM].conn_handle, BATT_LEVEL_INPUT_DP_H, my_batVal, 1);//send batt notify
        if(status == BLE_SUCCESS)
        {
            need_batt_data_notify = 0;
        }
    }
#endif

    loop_cnt++;

}


/**
 * @brief	Connection parameter update process
 * @param	none
 * @return	none
 * @note	Check whether the connection parameters are correct once per second
 */
void connect_params_proc(void)
{
	if (blc_ll_getAclConnectionInterval(connected_handle) < DEFAULT_INTERVAL)
	{
		/* Disconnected state, clear count and tick */
		conn_params_cout = 0;
		conn_params_tick = 0;
	}
	else if (conn_params_cout < PARAMS_GROUP_LEN)
	{
		/* Connected state, check connect latency and update to custom connect param per second */
		if (conn_params_tick && clock_time_exceed(conn_params_tick, (conn_params_cout+1)*1000000))
		{
			conn_params_cout ++;

			if (conn_params_cout < PARAMS_GROUP_LEN)
			{
				if (blc_ll_getAclConnectionLatency(connected_handle) != DEFAULT_LATENCY)
				{
					bls_l2cap_requestConnParamUpdate(connected_handle, DEFAULT_INTERVAL, DEFAULT_INTERVAL, DEFAULT_LATENCY, DEFAULT_TIMEOUT);
				}
			}
			else
			{
				clear_pair_flag();
				reset_idle_status();
			}
		}
	}
}

/**
* @brief      app ble main loop 
* @param[in]  none  

* @return     none
*/

void app_ble_loop(void)
{
    static u32 start_tick;
    u16 time_interval = 4500;

    if (conn_interval > 6) {
        time_interval = 8000;
    } else {
        time_interval = 4500;
    }
	#if(NOT_SUPPORT_CHARGE_USE)
	vbus_check();
	#endif
    if (clock_time_exceed(start_tick, time_interval))
    {
        start_tick = clock_time();
		#if(NOT_SUPPORT_CHARGE_USE)
		app_public_main_loop();
		#endif
		//vbus_check();
        ble_ui_loop();
        device_led_process();// led process
        connect_params_proc();

        if(connect_complete == 0)//no connect
        {
#if BLT_APP_LED_ENABLE
            led_ble_Adv_poll();//adv led
#endif
        }
    }
}


/////////////////////////////////////////////////////////////////////
// main loop flow
/////////////////////////////////////////////////////////////////////

/**
 * @brief     BLE main idle loop
 * @param[in]  none.
 * @return     none.
 */
int main_idle_loop(void)
{

    ////////////////////////////////////// BLE entry /////////////////////////////////
    blc_sdk_main_loop();

    ////////////////////////////////////// UI entry /////////////////////////////////
	app_ble_loop();
    ////////////////////////////////////// PM entry /////////////////////////////////
    app_process_power_management();

    return 0; //must return 0 due to SDP flow
}

/**
 * @brief     BLE main loop
 * @param[in]  none.
 * @return     none.
 */
_attribute_no_inline_ void main_loop(void)
{
    main_idle_loop();
}
/**
 * @brief        in ble mode  ，device connect status check
 * @param[in]    none
 * @return      none
 */

void app_ble_check_connect_status(void)
{
	static u32 led_tick;
	static u8 led_flag=0;
	static u32 interval_led = 1000000;
	if(ble_status == CON_OK_BLE_STATUS)
	{
		if(led_tick&&clock_time_exceed(led_tick, 2500000))
		{
			led_tick=0;
			gpio_set_level(BLE_LED, LED_OFF_HW);
		}
		if(idle_count > CON_NO_ACTIVE_TIMEOUT_S)
		{
			need_enter_sleep = BLE_CONNECT_NO_ACTIVE_TIMEOUT_SLEEP;
			blc_ll_disconnect(connected_handle, HCI_ERR_REMOTE_USER_TERM_CONN);
			ble_status = SLEEP_BLE_STATUS;
		}
		if(need_save_smp)
		{
			need_save_smp = 0;
			app_save_smp_to_flash();
		}
	}
	else if(ble_status == IDLE_BLE_STATUS)
	{
		connect_complete = 0;
		if(need_enter_sleep)
		{
		#if(NOT_SUPPORT_CHARGE_USE==0)
		if(vbus_status==0)
		#endif
			{
			 app_enter_sleep(need_enter_sleep);
			 return;
			}
		} else {
            set_adv_scanRsp_data();

            if(pair_flag)
            {
                ble_status = ADV_PAIR_BLE_STATUS;
                tlkapi_printf(APP_LOG_EN, "pair..\r\n");
                blc_ll_setAdvEnable(BLC_ADV_ENABLE);  //ADV enable
                interval_led = 100000;
            }
            else
            {
                ble_status = ADV_RECONNECT_BLE_STATUS;
                interval_led = 1000000;
                tlkapi_printf(APP_LOG_EN, "reconnect\r\n");
                blc_ll_setAdvEnable(BLC_ADV_ENABLE);  //ADV enable
            }
        }

        led_tick = clock_time()|1;
        led_flag = LED_ON_HW;
        gpio_set_level(BLE_LED, led_flag);
        tick_status=clock_time()|1;
	}
	else if(ble_status == ADV_PAIR_BLE_STATUS)
	{
		
		if(clock_time_exceed(tick_status, PAIR_TIMEOUT_US))
		{
			blc_ll_setAdvEnable(BLC_ADV_DISABLE);
			need_enter_sleep = BLE_PAIR_TIMEOUT_SLEEP;
			ble_status = IDLE_BLE_STATUS;
		}

        led_ble_Adv_poll();
	}
	else if(ble_status == ADV_RECONNECT_BLE_STATUS)
	{
		if(clock_time_exceed(tick_status, RECONN_TIMEOUT_US))
		{
			blc_ll_setAdvEnable(BLC_ADV_DISABLE);
			need_enter_sleep = BLE_RECONNECT_TIMEOUT_SLEEP;
			ble_status = IDLE_BLE_STATUS;
		}

        if(clock_time_exceed(tick_status, 200 * 1000)) {//200ms
            ble_status_t status = blc_ll_getBleCurrentState();
            if ((status == BLE_STATUS_IDLE) && connect_complete == 0) {
                tlkapi_printf(APP_LOG_EN, "restart adv\r\n");
                blc_ll_setAdvEnable(BLC_ADV_ENABLE);
            }
        }

        led_ble_Adv_poll();
	}
	else if(connect_complete == 1)
	{
		led_tick=clock_time()|1;
		tlkapi_printf(APP_LOG_EN, "con is ok\r\n");
		if (blc_ll_getAclConnectionInterval(connected_handle) >6)
		{
			bls_l2cap_requestConnParamUpdate(connected_handle, 6, 6, 0x2c, 300);
			tlkapi_printf(APP_LOG_EN, "update conn param\r\n");
		}
		ble_status = CON_OK_BLE_STATUS;
	}

}




