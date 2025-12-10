#ifndef APP_2P4_RF_H_
#define APP_2P4_RF_H_

#define MOUSE_DATA_LEN  6    //mouth data len 6


#if (MCU_CORE_TYPE == MCU_CORE_TL721X)
    #define rf_stimer_get_tick()        rf_bb_timer_get_tick()
    #define RF_SYSTEM_TIMER_TICK_1US    BB_TIMER_TICK_1US
#else
    #define rf_stimer_get_tick()        stimer_get_tick()
    #define RF_SYSTEM_TIMER_TICK_1US    SYSTEM_TIMER_TICK_1US
#endif


enum
{
    PIPE_PARING			= 0x00,//pair pipe 0
    PIPE_MOUSE			= 0x01,//mouse pipe 1
    PIPE_KEYBOARD		= 0x02,//keyboard pipe 2
    PIPE_ALL   = 0X3F,//pipe all
};

enum
{
    EMPTY_CMD			= 0x00,
    EMPTY_ACK_CMD=1,
    
    PAIR_CMD=2,//pair cmd
    PAIR_ACK_CMD=3,//pair ack cmd

	MOUSE_CMD=4,//mouse cmd
	MOUSE_ACK_CMD=5,//mouse ack cmd

	KB_CMD=6,//kb cmd
	KB_ACK_CMD=7,//kb ack cmd

	RECONNECT_CMD=8,//reconnect cmd
	RECONNECT_ACK_CMD=9,//reconnect ack cmd

	D24G_OTA_CMD = 10,
	D24G_OTA_ACK_CMD = 11,

	D24G_OTA_KB_CMD = 12, //kb ota cmd
	D24G_OTA_ACK_KB_CMD = 13, //kb ota ack cmd
};

typedef struct
{
    u8 btn;//btn value
    s16 x;//x data
    s16 y;//y data
    s8 wheel;//wheel data
} mouse_data_t;//mouse data struct


typedef struct
{
	u32 did;

	u8 key[12];
}AES_KEY;

typedef struct
{
    u32 dma_len;//dma len

    u8 rf_len; //rf len
    u8 dat[59];
} rf_packet_t;//rf packet struct
extern volatile rf_packet_t  ack_rf_dat;

typedef struct
{	
	u8 cmd; //command word
	
	u16 fw_version; //frimware version

	u32 did;

	u8 key[12];
} pair_data_t;

typedef struct
{	
	u8 cmd;//data type
	u8 seq_no;
	u8 pno_no;
	
	u8 tick_0;
	u8 tick_1;
	u8 chn;
	u8 host_led_status;//host led status
	
	u32 gid;
	u32 did;
	u8 key[12];

} pair_ack_data_t;



typedef struct
{
	u8	cmd;	//command word, bit7=0: no aes  =1: aes
	u8	seq_no;	//The frame serial number
	u8	pn_no; 	//
	
	u32 did;	//Device ID

	u8 km_dat[6];//mouse data or kb
	u8  rsv1[3]; //for aes  16 bytes
	
	u16 crc16;

} km_3_c_1_data_t;


typedef struct
{
	u8 cmd;		//command word
	u8 seq_no;	//The frame serial number
	u8 pno_no;	
	
	u8 tick_0;
	u8 tick_1;
	u8 chn;//chanel
	u8 host_led_status;//host led status
	
} km_ack_data_t;//km ack data struct


typedef struct
{
	u8	cmd;//bit7=0: no aes  =1: aes
	u8	seq_no;
	u8  pno_no;
	u32 did;

	u8	report_id;
	u8 	opcode;
	u16	length;	
	u8 dat[20]; //include:u16 package_cnt; u8 data[16]; u16 crc16;
} ota_data_t;


typedef struct
{
	u8	cmd; //bit7=0: no aes  =1: aes
	u8	seq_no;
	u8  pno_no; //0-invalid data 1-valid data
	u32 did;

	u8	report_id;
	u8 	opcode;
	u16	length;	
	u8 dat[20]; //include:u16 package_cnt; u8 data[16]; u16 crc16;
} ota_ack_data_t;

void set_pair_access_code(u32 code);

void set_data_access_code(u32 code);

unsigned short tsync_crc16(unsigned short crc, unsigned char *pD, int len);
_attribute_ram_code_sec_ void pp_rf_irq_handler(void);
_attribute_ram_code_sec_ void user_rf_ack_send(u8 pipe, int rf_length);
_attribute_ram_code_sec_ void rf_set_channel(signed char chn);
_attribute_ram_code_sec_ void pp_rf_init(void);
unsigned int tsync_access_code_16to32 (unsigned short code);
unsigned int rf_access_code_16to32 (unsigned short code);
static inline unsigned short rf_access_code_32to16 (unsigned int code);
_attribute_ram_code_sec_ void rf_rx_irq_handle(void);
_attribute_ram_code_sec_ void rf_tx_irq_handle(void);

#endif

