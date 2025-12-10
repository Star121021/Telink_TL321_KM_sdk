#ifndef APP_2P4_H_
#define APP_2P4_H_

extern my_fifo_t	fifo_km;
extern u8 device_channel;
extern volatile unsigned int rf_state;
extern u8 d24g_ota_status;
extern u8 deep_flag;
typedef enum
{
    POWER_ON_ANA = 0,
    DEEP_SLEEP_ANA = 1,
    MODE_CHANGE_REBOOT_ANA = 2,
    BLE_PAIR_REBOOT_ANA= 3,
    CONN_PARAM_FAIL_REBOOT_ANA = 4,
    CLEAR_FLAG_ANA = 5,
    MUTI_DEVICE_REBOOT_ANA = 6,
    MODE_CHANGE_TO_CHARGING_REBOOT_ANA = 7,
    MODE_CHANGE_TO_USB_REBOOT_ANA = 8,
    D24G_OTA_ENABLE_REBOOT_ANA = 9,
    MODE_CHANGE_TO_2P4G = 10,
    MODE_CHANGE_TO_USB = 11,
    MODE_CHANGE_TO_BLE = 12,
} ANA_STATUS_AAA;


typedef enum
{
    STATE_POWERON = 0,
    STATE_SYNCING,
    STATE_PAIRING,
    STATE_NORMAL,
	STATE_OTA,
} DEVICE_STATE;

void d24_user_init(void);

void d24_main_loop(void);

void d24g_ota_loop(void);

#endif

