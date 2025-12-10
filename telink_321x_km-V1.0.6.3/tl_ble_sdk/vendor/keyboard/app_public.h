/********************************************************************************************************
 * @file     AAA_public_Config.h
 *
 * @brief    This is the header file for KMD SDK
 *
 * @author	 KMD GROUP
 * @date         01,2022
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
 *******************************************************************************************************/

#ifndef _PUBLIC_CONFIG_H_
#define _PUBLIC_CONFIG_H_

#include "tl_common.h"
#include "drivers.h"
#include "string.h"
#include "stack/ble/ble.h"
#include "app_buffer.h"
#include "public_KeyValue.h"
#include "app_config.h"
#include "battery_check.h"
#include "stack/ble/service/ota/ota.h"
#include "app_att.h"
#include "app_ui.h"
#include "app.h"
#include "app_2p4.h"
#include "app_2p4_rf.h"
#include "app_usb.h"
#include "app_emi.h"
#include "application/usbstd/usb.h"

//---------------------------watchdog References-----------------------------------
extern my_fifo_t fifo_km;


typedef enum
{ 	
	IDLE,
	USB_DEVICE_CONNECT_PC,
	USB_DEVICE_CHECK_PC_SLEEP,
	USB_DEVICE_DISCONECT_PC,//may be pc power off
}USB_DEVICE_STATUS;


extern u8 usb_device_status;
extern u8 now_vbus_exist_flag;
extern u8 now_usb_connected_flag;
extern u8  last_usb_connected_flag;
extern u8 last_vbus_exist_flag;
extern const u16 consumer_list[];


//---------------------------security References----------------------------------------

#define RF_TX_FIFO_ALLOW_NUM		9			//14-5 audio -1 mouse =8 

#define COMB_BTN_PAIR				(T_ESC_PRESS | T_W_PRESS)
#define COMB_BTN_EMI				(T_ESC_PRESS | T_E_PRESS)
#define COMB_BTN_MODE_CHANGE		(T_ESC_PRESS | T_Q_PRESS)
#define COMB_BTN_CHANNEL1_SWITCH	(T_ESC_PRESS | T_KB_1_PRESS)
#define COMB_BTN_CHANNEL2_SWITCH	(T_ESC_PRESS | T_KB_2_PRESS)
#define COMB_BTN_CHANNEL3_SWITCH	(T_ESC_PRESS | T_KB_3_PRESS)
#define COMB_BTN_CHANNEL4_SWITCH	(T_ESC_PRESS | T_KB_4_PRESS)

//------------tx power define-------------------
#define DEFAULT_NORMAL_TX_POWER   RF_POWER_INDEX_P5p00dBm//RF_POWER_INDEX_P0p08dBm
#define DEFAULT_PAIR_TX_POWER	  RF_POWER_INDEX_P0p08dBm
#define DEFAULT_EMI_TX_POWER      RF_POWER_INDEX_P0p08dBm

extern int smp_bond_device_flash_cfg_idx;

#define ABS(a,b)	((a>b)?(a-b):(b-a))


typedef struct
{
	u32  dev_mac; 			//0~03
	
	u32  manufacturer_addr;	//04~07
	
	u8   bat_type;			//08
	u8	 tx_power;			//09
	u8	 paring_tx_power;	//0a
	u8   emi_tx_power;   	//0b
	
	u8	 wheel_direct;   	//0c
    u8	 internal_cap;   	//0d
	u8   sensor_direct;  	//0e
	u8 	 aes_enable;     	//0f

	u8   adc_calibrate_en;	//10
	u8   debug_en;			//11
	u16  rf_vid;			//12~13
	
    u8   pub_key[16];       //14~23
    u8   device_name[29];	//24~40
} custom_cfg_t;

extern u16 alarm_vol_mv;
extern u16 min_vol_mv;
extern u16 max_vol_mv;

extern u8 dongle_id_need_save_flag;

extern custom_cfg_t user_cfg;
extern u8 pub_key[];
extern u8 private_key[16];
extern u8 device_name_len;
extern u8 tbl_advData_aaa[];

extern u8 connect_ok;
extern u8 has_double_click_left;
extern u8 host_keyboard_status;
extern _attribute_data_retention_user u8 kb_status;


typedef enum
{
    POWER_ON_STATUS = 0,
    HIGH_ADV_STATUS = 1,
    LOW_ADV_STATUS = 2,
    BEGIN_CONNECTED_STATUS = 3,
    OK_CONNECTED_STATUS = 4,
    T5S_CONNECTED_STATUS = 5,
    DEEP_SLEEPE_STATUS = 6,
    DEEP_TERMINATE_STATUS = 7,
    MODE_CHANGE_TERMINATE_STATUS = 8,
    CONN_PARAM_FAIL_TERMINATE_STATUS = 9,
    MUTI_DEVICE_CHANGE_STATUS = 10,
} BLE_STATUS_AAA;

typedef enum
{
    KEY_PRESS_EVENT_AAA = BIT(0),
    NEW_KEY_EVENT_AAA = BIT(1),
    SENSOR_DATA_EVENT_AAA = BIT(2),
    WHEEL_DATA_EVENT_AAA = BIT(3),
} key_EVENT_AAA;

typedef enum
{
    UNKNOW_OS_TYPE = 0,
    APPLE_OS_TYPE = 1,
    ANDROID_OS_TYPE = 2,
    WINDOWS_OS_TYPE = 3,
    MAC_OS_TYPE = 4,
} PC_OS_TYPE_AAA;
	
typedef enum
{
    HAS_MOUSE_REPORT = BIT(0),
    HAS_KEYBOARD_REPORT = BIT(1),
    HAS_CONSUMER_REPORT = BIT(2),
	HAS_SYSYTEM_REPORT = BIT(3),
    HAS_JOYSTIC_REPORT = BIT(4),
} HAS_REPORT_TYPE_AAA;

typedef enum
{
	FN_PRESS = BIT(0),
	T_BIND_PRESS = BIT(1),
	MOUSE_KEY_PRESS = BIT(2),
	T_ESC_PRESS = BIT(3),
	T_Q_PRESS = BIT(4),
	T_W_PRESS = BIT(5),
	T_E_PRESS = BIT(6),
	T_R_PRESS = BIT(7),
	T_T_PRESS = BIT(8),
	T_Y_PRESS = BIT(9),
	T_U_PRESS = BIT(10),
	T_I_PRESS = BIT(11),
	T_O_PRESS = BIT(12),
	T_F1_PRESS = BIT(13),
	T_SPACE_PRESS = BIT(14),
	T_KB_1_PRESS = BIT(15),
	T_KB_2_PRESS = BIT(16),
	T_KB_3_PRESS = BIT(17),
	T_KB_4_PRESS = BIT(18),
	T_KB_5_PRESS = BIT(18),
	T_LCTRL_PRESS=BIT(19),
	T_DUNHAO_PRESS=BIT(20),
}SPECIAL_KEY_PRESS_FLAG;

typedef enum
{
	MOUSE_REPORT_CCC_EN=0x01,
	BATTERY_LEVEL_CCC_EN=0X02,
	KB_CONSUME_KEY_CCC_EN=0X04,
	KB_NORMAL_KEY_CCC_EN=0X08,
}Host_CCC_EN_ENUM;
extern  u32 ccc_flag;

typedef enum{
	RF_1M_BLE_MODE = 0,
	RF_2M_2P4G_MODE = 1,
	USB_MODE = 2,
}WORK_MODE;

#define MAX_BTN_CNT 6
typedef struct
{
    u8 cnt;
    u8 keycode[MAX_BTN_CNT];
    u8 press_cnt;
    u32 special_key_press_f;
} keyboard_data_t;
extern keyboard_data_t key_buf;

#define BUF_SIZE_KEYBOARD	8
extern u8 keyboard_buf[BUF_SIZE_KEYBOARD];

#if CONSUMER_REPORT_BYTE
#define BUF_SIZE_CONSUMER	1
#else
#define BUF_SIZE_CONSUMER	4
#endif

#define TX_FIFO_NUM_AAA   48
#define TX_BUF_SIZE_AAA   10

typedef struct
{
    u8 type;
    u8 len;
    u8 buf[TX_BUF_SIZE_AAA - 2];
} TX_PACKET;

typedef struct
{
    u32 dongle_id;	//4
    u8 key[12];		//16
	
    u8 slave_mac_addr[4];
    u8 mode;
    u8 mast_id;
#if BATTERT_STORAGE_ENABLE
	u8 battery_value;
	u8 temp1; 		//24
#else
	u16 temp1; 		//24
#endif

	u8 temp2[8]; //32
} FLASH_DEV_INFO;
#define SAVE_MAX_IN_FLASH	32
extern FLASH_DEV_INFO flash_dev_info;

extern int device_sync;
extern u8 deep_flag;
extern u8 pair_flag;
extern u8 ana_reg1_aaa;
extern u8 has_been_paired_flag;
extern u8 mode_change_flag;
extern u8 device_switch_flag;
extern u8 dongle_id_valid_f;
extern u8 mouse_send_need_f;

extern u8 ble_status;
extern u32 init_tick;
extern u8 d24g_power_on_Pair_flag;
extern u8 suspend_wake_up_enable;
extern u8 has_new_key_event;
extern u32 blt_ota_start_tick;
extern u8 usb_start_flag;

extern u32 row_pins[];
extern u32 col_pins[];

extern u32 btn_tick;
extern u32 power_on_tick;
extern u32 start_tick;

extern u8 active_disconnect_reason;

extern u8 encKey[];
extern u8 my_batVal[1] ;
extern u8 need_batt_data_notify;
extern u8 low_battery_flag;
extern u32 advertise_begin_tick;

extern u32 adv_begin_tick;
extern u32 adv_count;

extern u32 idle_tick;
extern u32 idle_count;
extern u32 loop_cnt;

extern u16 adv_timer_count;
extern u32 adv_led_interval;

extern u16 last_btn_value;
extern u8  device_status;
extern u32 wakeup_next_tick;
extern u8 combination_flag;

extern u8 keyboard_buf[BUF_SIZE_KEYBOARD];

extern int dev_info_idx;

extern u16 led_pin;
extern u8 kb_led_status;
extern u8 fun_mode;
extern custom_cfg_t        user_cfg;
extern int vbus_status;
extern u32 main_loop_tick;
extern u8 usb_connect_ok;
extern u32 usb_init_tick;

#if(CHARGE_CAN_USE_EN)
extern u8 d24g_ble_mode_change_check(u16 check_ms);
extern void vbus_check(void);
extern void usb_check_loop();

#endif

extern void debug_loop_toggle();
extern void user_init_normal();
extern void user_init_deepRetn();
extern void main_loop(void);
extern void save_dev_info_flash();
extern int cccWrite(u16 connHandle, void *p);
extern int batteryWrite(void *p);

extern u8 push_data_fifo_aaa(u8 *buf, u8 data_type, u8 len);


extern void clear_pair_flag();

extern void set_pair_flag();
extern void user_reboot(u8 reason);

extern void d24_start_pair();
extern void reset_idle_status();
extern void idle_status_poll();
extern void adv_count_poll();

extern void	rf_power_enable(int en);
extern u8 adaptive_smoother();
extern void battery_check();
extern void battery_hw_init(void);

extern u16 btn_scan();
extern u8 btn_get_value();
extern void btn_set_wakeup_level_suspend(u8 enable);
extern void set_deepsleep_wakeup_level(u8 en);

extern u8 get_data_report();

extern void d24_main_loop();
extern void d24_user_init();
extern void enter_deep(void);

extern void deep_wakeup_proc();
extern int device_send_packet(u8 *p, int retry, u16 rx_waittime);
extern void btn_dpi_set();
extern void sensor_dpi_set(u8 dpi);

extern void key_data_handle(void);

extern void emi_process();

extern int flash_info_load(u32 s_addr, u8 *d_addr,  int len);
extern void flash_write_page_user(unsigned long addr, unsigned long len, unsigned char *buf);

extern void hw_init();
extern void led_hw_init();
extern void led_ble_ConnectedStatus();
extern void user_get_device_name(void);
extern void user_config(void);

extern void led_24g_mode_display();
extern void led_bat_lvd();
extern void led_2p4_Adv_poll();
extern void led_ota_ready_set();
extern void led_num_set(u8 status);
extern void led_caps_set(u8 status);
extern void led_scroll_set(u8 status);
extern void led_ble_mode_display();
extern void led_ble_Adv_poll();
extern void mult_dev_led_set(u8 idx);
extern void kb_led_out(u8 status);
extern void ui_loop(void);
extern void muti_device_change(u16 check_ms);
extern void ble_notify_data_proc(void);
extern void set_suspend_wakeup_level( u8 en);
extern u8 emi_key_scan();
extern void emi_cd_push_fifo(void);

extern void delet_soft_time();
extern void add_soft_time();
extern void check_softe_time();
extern void switch_type_poll();

extern void user_batt_check_init(void);

void ota_key_check(u16 check_ms);

extern void aes_ll_decryption(u8 *key, u8 *plaintext, u8 *result);
extern void swapX(const u8 *src, u8 *dst, int len);
extern void aes_user_encryption(u8 *key, u8 *plaintext, u8 *encrypted_data);
extern void aes_user_decryption(u8 *key, u8 *encrypted_data, u8 *decrypted_data);
extern void aes_user_set_key();

extern void  double_click_left_24G_mode();

extern int speckWrite(void *p);
extern void write_deep_ana1(u8 buf);

extern void rf_stx_to_rx(u8 *p,u32 rx_timeout_us);

extern void resume_data_fifo(u8 cnt,u8 rptr);
extern void matrix_init();
extern u8 matrix_scan();
extern void save_key(u8 key_code);
extern void set_special_key_flag(u8 key_code);
extern void user_button_check_proc(void);
extern void pair_key_check_aaa(u16 check_ms);
extern void emi_key_check(u16 check_ms);
extern void mode_change_check_aaa(u16 check_ms);
extern void BufToHexString(u8 *rp, u8 *sp, u8 len);

extern void ui_loop(void);
extern int save_data_to_flash(unsigned long addr, unsigned long len, unsigned char *buf,int *offset);
extern void change_ble_stack_smp_inf();
extern void user_rf_reset_handle();
#if MODULE_USB_ENABLE
extern void ui_usb_mode();
extern void usb_user_init();
extern void usb_mode_loop();
extern void usb_update_loop();
#endif
extern unsigned short crc16_user (unsigned char *pD, int len);
#if MODULE_USB_ENABLE
extern void usb_resume_host();
extern int usb_mouse_hid_report_aaa(u8 report_id,unsigned char * p,u8 len);
extern int usb_keyboard_hid_report_aaa(unsigned char *data);
extern void usb_init_interrupt(void);
extern void usb_handle_irq(void) ;
extern void usb_host_status_check(void);
#endif
extern void mode_change_check_in_loop();


#endif

