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
#include "app.h"

_attribute_ble_data_retention_ u8 ota_is_working = 0;

u32 first_rx_normal_data_tick = 0;
u32 pair_tick = 0;
u8  usb_device_status;
u8  usb_device_status_last;
u8  need_enter_suspend_flag = 0;
u32 need_enter_suspend_tick = 0;

volatile int rx_fail = 0;
u8 deep_flag = POWER_ON_ANA;

#if (AES_METHOD == 0)
	#define ID_LEN 4 
#elif (AES_METHOD == 1)
	#define ID_LEN 16 
    volatile u8  aes_dec[59];
#endif

const u16 consumer_list[]={
    0x221,		//0xa3 C_WWW_SEARCH		
    0x223,		//0xa4 C_WWW_HOME
    0x224,		//0xa5 C_WWW_BACKWARD
    0x225,		//0xa6 C_WWW_FORWARD
    0x226,		//0xa7 C_WWW_STOP
    0x227,		//0xa8 C_WWW_REFRESH
    0x22A,		//0xa9 C_MY_FAVORITE
    0x183,		//0xaa C_MEDIA_SELECT

    0x18A,		//0xab C_EMAIL
    0x192,		//0xac C_CALCULATOR
    0x194,		//0xad C_MY_COMPUTER
    0xB5,		//0xae C_NEXT_TRACK
    0xB6,		//0xaf C_PRE_TRACK
    0xB7,		//0xb0 C_STOP
    0xCD,		//0xb1 C_PLAY_PAUSE
    0xE2,		//0xb2 C_MUTE	

    0xE9,		//0xb3 C_VOL_INC
    0xEA,		//0xb4 C_VOL_DEC	
    0x00,		//0xb5 telinkԶ
    0x22D,		//0xb6 USAGE ZOOM IN
    0x22E,		//0xb7	 USAGE ZOOM OUT 
    0x236,		//0xb8	 USAGE PAN LEFT
    0x237,		//0xb9	 USAGE PAN RIGHT
    0x30B,		//0xba	C_BRIGHT_INC	

    0x30A,		//0xbb	C_BRIGHT_DEC
    0xB8,		//0Xbc	 c_rject
    0x30,		//0Xbd	C_POWER 		
    0x19E,		//0Xbe	C_TERMINAL_LOCK 
};


volatile u8 has_consume_key_press=0;
volatile u8 has_normal_key_press=0;
volatile u8 has_system_key_press=0;

typedef void (*callback_rx_func)(u8 *);

u8 * raw_pkt = NULL;
callback_rx_func p_post = NULL;

u8 bin_crc[4];
u32 pair_accesscode = 0x39517695; //default access code

USB_FIFO_DATA_S  usb_data_fifo; //usb data fifo, storage mouse or keyboard data

u8 mouse_not_release = 0;
volatile u32 dongle_id = 0;

volatile u32 kb_tick=0;
volatile u32 ms_tick=0;

u32 tick_suspend_interval;

static mouse_data_t mouse_last_data = {0,0,0,0};
static u8 consume_last_data[2] = {0,0};
static u8 sys_last_data = 0;
static u8 normal_last_data[8] = {0,0,0,0,0,0,0,0};

callback_rx_func p_keyboard_data_handle_post = NULL; //keyboard data call back flag
volatile u8 to_usb_keyboard_data[8]; //keyboard data

callback_rx_func p_mouse_data_handle_post = NULL; //mouse data call back flag
volatile u8 to_usb_mouse_data[8]; //mouse data

u8 allow_send_to_usb_flag = 1;
int custom_binding_idx = 0;

u8 encKey[16]={
    0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x10
};

u8 pub_key[16] =
{
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10
};


volatile unsigned char  rf_rx_buff[PKT_BUFF_SIZE*2] __attribute__((aligned(4)));
volatile u8 host_channel = 0;

AES_KEY key_enc[2];

u32 power_on_tick = 0;
u8  pair_success_flag;
custom_cfg_t user_config;

u8 mac_public[6];
u8 mac_random_static[6];

u8 key_value = 0;
mouse_data_t  ms_data __attribute__ ((aligned (4)));
#define PAIR_ACCESS_CODE       0x39517695


extern unsigned char host_keyboard_status;

/**
* @brief   push keyboard or mouse data to fifo
* @param	none
* @return	push result
*/
u8 push_usb_fifo(u8 type,u8 *buf,u8 len)
{
	/* get next buffer first address p */
	USB_DATA_S *p = (USB_DATA_S*)usb_data_fifo.fifo[usb_data_fifo.wptr & (USB_FIFO_NUM-1)];

	p->type = type; //save type
	memcpy(p->buf, buf, len); //save buffer

	usb_data_fifo.wptr++; //skip to next buffer

	/* get used fifo's num */
	int fifo_use = (usb_data_fifo.wptr - usb_data_fifo.rptr) & (USB_FIFO_NUM*2-1);

	if (fifo_use > USB_FIFO_NUM)
	{ //used fifo's num overflow
		usb_data_fifo.rptr++; //overlap older data
	}

	return 1;
}

/**
 * @brief       This function cheak ram data
 * @param[in]   p	- 
 * @return      
 * @note        
 */
u8 check_from_ram(pair_data_t *p)
{
	static u16 buf[16]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};//init

	if(memcmp(buf, &p->did, ID_LEN))//cmp 
	{
		memcpy(buf, &p->did, ID_LEN);//cpy
		
		return 0;
	}
	
	return 1;
}


/**
 * @brief       This function save device info in fw
 * @param[in]   p	- 
 * @return      
 * @note        
 */
int set_device_id_in_firmware (u8 *p)
{
    rf_packet_t *p_rf_data_pkt = (rf_packet_t *)p;//rf pkt
    pair_data_t *p_pair_data = (pair_data_t *)&p_rf_data_pkt->dat[0];//pair data

	u8 dec[16]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
	
#if (AES_METHOD == 0)	
	memcpy(&dec[0], &p_pair_data->did, ID_LEN);//cpy did
#elif (AES_METHOD == 1)
	if(p_pair_data->cmd&BIT(7)) //AES ENABLE
	{
		memcpy(encKey, pub_key, 16);//pubkey
		aes_decrypt(encKey, (u8 *)&p_pair_data->did, &dec[0]);//descrpt to dec
		memcpy((u8*)&p_pair_data->did, dec, ID_LEN);//cpy 
	}
#endif

	u8 device_index = 0; //0 mouse 1 keyboard
	
    if ((p_pair_data->did&0x03)==2) //identify device type
    {
		device_index=1;//keyboard
    }
    printf("device_index %x\r\n", device_index);

#if GOLD_TEST_DONGLE
	memcpy(&key_enc[device_index].did, dec, ID_LEN); //when gold_dongle enable, save device_id to ram directly
#endif

    if (memcmp((u8*)&key_enc[device_index].did, dec, ID_LEN) == 0)
    { //received device_id is the same to ram data, means it's a paired device
		printf("---key_enc[%d]=0x%04x.fw_version=0x%02x.\n", device_index, key_enc[device_index].did, p_pair_data->fw_version);

    	pair_success_flag = 1; //set pair_success_flag

		return 1;
    }
	else if (custom_binding_idx < PARING_MAX_NUM)
	{
        #if APP_FLASH_PROTECTION_ENABLE
        app_flash_protection_operation(FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_BEGIN, 0, 0);
        printf("unlock \r\n");
        #endif
        //received device_id is not same to ram data, means it's a new device
		memcpy((u8*)&key_enc[device_index].did, dec, ID_LEN); //save device_id to ram

		u32 adr;
		adr = (flash_sector_2p4_inf + ID_LEN * custom_binding_idx);

		u8 tmp_buf[ID_LEN];

		/* save device_id to flash */
		flash_write_page(adr, ID_LEN, (u8*)&dec[0]);
		flash_read_page(adr, ID_LEN, tmp_buf);	//Read the stored content back out
		custom_binding_idx++;
#if APP_FLASH_PROTECTION_ENABLE
        app_flash_protection_operation(FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_END, 0, 0);
        printf("lock \r\n");
#endif

		//When the offset exceeds 3000, or the stored data is incorrect, than storage data from first address
		if ((ID_LEN * custom_binding_idx > 3000) || (memcmp(tmp_buf, dec, ID_LEN) != 0))
		{
#if APP_FLASH_PROTECTION_ENABLE
            app_flash_protection_operation(FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_BEGIN, 0, 0);
            printf("unlock \r\n");
#endif
			custom_binding_idx = 0;

			flash_erase_sector(flash_sector_2p4_inf);
	
			if ((key_enc[0].did != U32_MAX) && (key_enc[0].did != 0))
			{ //valid device_id, write to flash
				flash_write_page(flash_sector_2p4_inf + custom_binding_idx * ID_LEN, ID_LEN, (u8*)&key_enc[0].did);
				/* read back mouse id(device_index == 0) to ram */
				if (device_index == 0)
				{
					flash_read_page(flash_sector_2p4_inf + custom_binding_idx * ID_LEN, ID_LEN, tmp_buf);
				}
				custom_binding_idx ++;
			}
	
			if ((key_enc[1].did != U32_MAX) && (key_enc[1].did != 0))
			{ //valid device_id, write to flash
				flash_write_page(flash_sector_2p4_inf + custom_binding_idx * ID_LEN, ID_LEN, (u8*)&key_enc[1].did);
				/* read back keyboard id(device_index == 1) to ram */
				if(device_index == 1)
				{
					flash_read_page(flash_sector_2p4_inf + custom_binding_idx * ID_LEN, ID_LEN, tmp_buf);
				}
				custom_binding_idx ++;
			}
#if APP_FLASH_PROTECTION_ENABLE
            app_flash_protection_operation(FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_END, 0, 0);
            printf("lock \r\n");
#endif

		}

		/* check save result */
		if(memcmp(tmp_buf, dec, ID_LEN) != 0) while(1); //save fail 

		return 1;
	}

	return 0;
}

/**
 * @brief       This function deal rf pair response
 * @param[in]   p_rf_rx_data	- 
 * @return      
 * @note        
 */
_attribute_ram_code_sec_ u8 rf_pair_response(rf_packet_t *p_rf_rx_data)
{
    static u8 rx_id_same_cnt = 0;
    pair_data_t *p_pair_data = (pair_data_t *)&p_rf_rx_data->dat[0];
    pair_ack_data_t *p_pair_ack_data = (pair_ack_data_t*)&ack_rf_dat.dat[0];

    if (check_from_ram(p_pair_data))
    {
        rx_id_same_cnt++;

        if (rx_id_same_cnt >= 2)
        {
            p_pair_ack_data->gid = dongle_id; //ACK dongle_id
        #if GOLD_TEST_DONGLE
            p_pair_ack_data->cmd = RECONNECT_ACK_CMD; //ACK reconnect CMD
        #else
            p_pair_ack_data->cmd = PAIR_ACK_CMD; //ACK pair CMD
        #endif
            memcpy(&p_pair_ack_data->did, &p_pair_data->did, ID_LEN); //ACK device_id

            if (pair_success_flag)
            {
                user_rf_ack_send(PIPE_PARING, 27);
            }

            p_post = (void *)set_device_id_in_firmware; //save device_id

            return 1;
        }
    }
    else
    {
        rx_id_same_cnt = 0;
        pair_success_flag = 0;
    }

    return 0;
}


/**
 * @brief       This function get next chn
 * @param[in]   chn	- 
 * @param[in]   mask	- 
 * @return      
 * @note        
 */
u8 get_next_channel(u8 chn)
{
   	return (chn + 1) % 5;
}

/**
 * @brief       This function poll soft tick
 * @return      
 * @note        
 */
void soft_tick_poll()
{
	static u32 tick;
	static u8 flag=0;

	if(clock_time_exceed(tick, 1000))//1ms
	{
		tick = clock_time();//update tick

		rx_fail++;//rxfail ++

		if (rx_fail > 18)
		{
			if (rf_pair_enable == 0)
			{ //normal mode
				rx_fail = 14;
			#if (MORE_PIPE_ENABLE == 0)
				set_data_access_code(dongle_id); //normal access code
			#endif
			}
			else
			{ //pair mode
				rx_fail = 17;

				/* auto switch between pair access code and normal access code */
				if (flag)
				{
					flag = 0;
				#if (MORE_PIPE_ENABLE == 0)
					set_pair_access_code(pair_accesscode); //pair access code
				#endif
				}
				else
				{
					flag = 1;
				#if (MORE_PIPE_ENABLE == 0)
					set_data_access_code(dongle_id); //normal access code
				#endif
				}
			}

			host_channel = get_next_channel(host_channel);//update chn
			rf_set_tx_rx_off();

			rf_set_channel (host_channel);
			rf_set_rxmode();
		}
	}
}

/**
 * @brief       This function call mouse data
 * @param[in]   buf	- 
 * @return      
 * @note        
 */
void call_mouse_data_handle(u8 *buf)
{
    ms_tick = clock_time();//update ms tick
    mouse_data_t *ms_dat = (mouse_data_t*)&buf[0];//ms data 

    check_first_normal_data();//check first normal data

    if(ms_dat->x||ms_dat->y)//has x or y data
    {
		x_smoother = ms_dat->x;//x smooth
		y_smoother = ms_dat->y;//y smooth
		adaptive_smoother();//adative smother
		ms_dat->x = x_smoother;//update ms x
		ms_dat->y = y_smoother;//update ms y
    }
	if(memcmp(&mouse_last_data.btn, &ms_dat->btn, sizeof(mouse_data_t))||(ms_dat->x!=0)||(ms_dat->y!=0)||(ms_dat->wheel!=0))//new ms data or x y wh no 0
	{
        //tlkapi_send_string_data(APP_LOG_EN, "m:",  &ms_dat->btn, sizeof(mouse_data_t));
		memcpy(&mouse_last_data.btn, &ms_dat->btn, sizeof(mouse_data_t));//update last ms data
		push_usb_fifo(MOUSE_DATA_TYPE, &ms_dat->btn, sizeof(mouse_data_t));//push ms data to usb fifo
	}
}

/**
 * @brief       This function push kb data to usb
 * @param[in]   buf	- 
 * @return      
 * @note        
 */
void call_keyboard_data_handle(u8 *buf)
{
	check_first_normal_data();//check first normal data
	kb_data_handle(buf);//update kb data to usb
}


/**
 * @brief   RF keyboard or mouse data process and ACK
 * @param	p_rf_rx_data: RF received data
 * @param	hw_crc_ok: hardware crc16 check result
 * @return	0:no need ACK, 1:need ACK
 */
_attribute_ram_code_sec_ u8 rf_km_data_repsonse(rf_packet_t *p_rf_rx_data, u8 hw_crc_ok, u8 pipe)
{
	u8 ret = 0;
	static u8 slave_seq_no[2] = {0xff,0xff};
	u8 *p_km_data_temp = (u8 *)&p_rf_rx_data->dat[0];
	km_ack_data_t *p_km_ack_data = (km_ack_data_t*)&ack_rf_dat.dat[0];//ack data
	
	if(hw_crc_ok)
	{
		ret = 1;
	}

    if(ret==1)
	{
		volatile km_3_c_1_data_t *km_ptr = (km_3_c_1_data_t*)&p_km_data_temp[0];//km darta
		p_km_ack_data->seq_no = km_ptr->seq_no;//seq
		p_km_ack_data->host_led_status = (host_keyboard_status&0x1f)|((g_usb_device_status&0x7)<<5);
		u8 device_index = 0;//0 mouse 1 keyboard
		
	    if(((km_ptr->cmd & 0x0f) == KB_CMD) || ((km_ptr->cmd & 0x0f) == D24G_OTA_KB_CMD))//kb cmd
		{
		    device_index = 1;
		}


	#if (AES_METHOD == 1)//aes method
		if (((km_ptr->cmd >>  7) & 1) == 1) {
			//packet have aes
			//aes decrypt
			//copy cmd pn_no to aes_dec
			memcpy((u8 *)aes_dec, (u8 *)&km_ptr->cmd, 2);//cpy aes dec
			//set private_key
			memcpy(encKey, &key_enc[device_index].did, ID_LEN);//cpy cnckey
			//decryption data
			aes_decrypt(encKey, (u8 *)&km_ptr->pn_no, (u8 *)&aes_dec[2]);//decrypt
			km_ptr = (km_3_c_1_data_t*)&aes_dec[0];//km ptr update
		}
	#endif

	#if CHECK_DEVICE_ID_ENABLE
        if(key_enc[device_index].did != km_ptr->did)//check did
        {
            printf("did %x %x\r\n", key_enc[device_index].did, km_ptr->did);
#if 0
            for (int i = 0; i < 20; i++)
            {
                 printf("%x ", raw_pkt[i]);
            }
            printf("\r\n");
#endif
        	return 0;
        }
	#endif

		if ((km_ptr->cmd & 0x0f) == MOUSE_CMD)//ms cmd
		{
			p_km_ack_data->cmd=MOUSE_ACK_CMD;//ms ack cmd
			user_rf_ack_send(pipe, 1);//ack
		}
		else if ((km_ptr->cmd & 0x0f) == KB_CMD)//kb cmd
		{
			p_km_ack_data->cmd = KB_ACK_CMD;//kb ack cmd
			
			user_rf_ack_send(pipe, 7);//ack
		}
	#if D24G_OTA_ENABLE
		else if(((km_ptr->cmd & 0x0f) == D24G_OTA_CMD) || ((km_ptr->cmd & 0x0f) == D24G_OTA_KB_CMD))
		{
			ota_ack_data_t *p_ota_ack_data = (ota_ack_data_t*)&ack_rf_dat.dat[0];
			
			memcpy(&p_ota_ack_data->cmd, &p_rf_rx_data->dat[0], sizeof(ota_ack_data_t));
	
			if (p_ota_ack_data->pno_no)
			{
				u8 *p = my_fifo_get(&tx_rf_fifo);
                //tlkapi_send_string_data(APP_LOG_EN, "1", &p_ota_ack_data->report_id, 24);
                //tlkapi_send_string_data(APP_LOG_EN, "2", &p[2], 24);
				if (0 != memcmp(&p_ota_ack_data->report_id,&p[2], 24))
				{
					printf("---rf err\n");
				}
				else
				{
					if (usb_data_handle((usb_data_t *)&p[2], 24))
					{
                        //printf("p");
						my_fifo_pop(&tx_rf_fifo);
					}
				}
			}

            if (device_index == 1) //kb_type
            {
                p_ota_ack_data->cmd = D24G_OTA_ACK_KB_CMD;
                p_ota_ack_data->pno_no = 0;
                user_rf_ack_send(pipe, 31);
            } else {
                p_ota_ack_data->cmd = D24G_OTA_ACK_CMD;//ota cmd
                p_ota_ack_data->pno_no = 0;//pn no
                user_rf_ack_send(PIPE_MOUSE, 31);//mouse ack
            }

			return 1;
		}
	#endif
		else
		{
			return 0;
		}

		if(km_ptr->seq_no==slave_seq_no[device_index])
		{
			return 1;
		}

		slave_seq_no[device_index]=km_ptr->seq_no;//update seq no
		
		if((km_ptr->cmd & 0x0f) == MOUSE_CMD)//mouse cmd
		{
			if(p_mouse_data_handle_post==NULL)
			{
				memcpy((u8 *)to_usb_mouse_data, &km_ptr->km_dat[0], 6);//cpy ms data to usb
				p_mouse_data_handle_post=(void *)call_mouse_data_handle;//callback ms data to usb
			}
		
			return 1;
		}
		else if((km_ptr->cmd & 0x0f) == KB_CMD)//kb cmd
		{	
			if(p_keyboard_data_handle_post==NULL)
			{
				memcpy((u8 *)to_usb_keyboard_data, &km_ptr->km_dat[0], 6);//cpy kb data to usb
				p_keyboard_data_handle_post=(void *)call_keyboard_data_handle;//callback kb data to usb
			}
		
			return 1;
		}
	}
	
	return 0;
}




/**
 * @brief       This function wake up pc
 * @return      
 * @note        
 */
void special_key_wake_up_pc(void)
{
    /* for example  fn conusmer key  wake up window pc
    The disadvantage is that an extra L is sent_ ctrl
    the user decides whether to need this function*/
    if(g_usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)//pc sleep
    {
        if(need_enter_suspend_flag)//enter suspend flag
        {
            u8 x[8] = {0,0,0,0,0,0,0,0};
            x[1] = 0;

            push_usb_fifo(MOUSE_DATA_TYPE, x, 6);
        }
    }
}


/**
 * @brief       This function update kb data to usb
 * @param[in]   buf	- 
 * @return      
 * @note        
 */
u8 kb_data_handle(u8 *buf)
{
	u16 consume_key = 0;
	u8 system_key = 0;
	u8 normal_key[8] = {0,0,0,0,0,0,0,0};
	u8 nk_offset = 2;
	u8 len = 0;

	/* get valid key nums */
	for (u8 i=0; i<6; i++)
	{
		if (buf[i] != 0)
			len ++; //key num plus 1
		else
			break;
	}

	if (len == 0)//release
	{ //have no valid key
		has_normal_key_press = 0;
		has_consume_key_press = 0;
		has_system_key_press = 0;

		if (need_enter_suspend_tick == 0)
		{
			special_key_wake_up_pc(); //for fn
		}
	}
	else
	{ //have valid key
		for(u8 i=0; i<len; i++)
		{
			if ((buf[i] >= 0xa0) && (buf[i] <= 0xa2))
			{ //system_key set
				system_key = 1<<(buf[i]-0xa0);
				has_system_key_press = 1;
			}
			else if ((buf[i] >= 0xa3) && (buf[i] <= 0xbe))
			{ //consume_key set
				consume_key = consumer_list[buf[i]-0xa3];
				has_consume_key_press = 1;
			}
			else if ((buf[i] >= 0xe0) && (buf[i] <= 0xe7))
			{ //normal_key[0] set
				normal_key[0] |= (1 << (buf[i]-0xe0));
				has_normal_key_press = 1;
			}
			else
			{ //normal_key set
				normal_key[nk_offset++] = buf[i];
				has_normal_key_press = 1;
			}
		}
	}

	kb_tick = clock_time();

	if (memcmp(normal_last_data, normal_key, 8))
	{ //new normal key, push to fifo
		memcpy(normal_last_data, normal_key, 8);
		push_usb_fifo(NORMAL_KB_DATA_TYPE, normal_key, 8);
	}

	if (memcmp(consume_last_data, (u8*)&consume_key, 2))
	{ //new consumer key, push to fifo
		memcpy(consume_last_data, (u8*)&consume_key, 2);
		special_key_wake_up_pc(); //for fn
		push_usb_fifo(CONSUME_DATA_TYPE, (u8*)&consume_key, 2);
	}

	if (sys_last_data!=system_key)
	{ //new system key, push to fifo
		sys_last_data=system_key;
		special_key_wake_up_pc(); //for fn
		push_usb_fifo(SYSTEM_DATA_TYPE, &system_key, 1);
	}

	return 1;
}



/**
 * @brief	notify fifo data to host
 * @param	none
 * @return	none
 */
void pull_usb_data()
{
	int success = 1;

	if (usb_data_fifo.wptr != usb_data_fifo.rptr) //fifo has data
	{
		/* get fifo buffer address */
		USB_DATA_S *p = (USB_DATA_S*)usb_data_fifo.fifo[usb_data_fifo.rptr&(USB_FIFO_NUM-1)];

		if (p->type == MOUSE_DATA_TYPE)
		{ //mouse data
			success = usb_mouse_hid_report(1, p->buf, sizeof(mouse_data_t)); //notify

     		if ((mouse_last_data.btn == 0) && (mouse_last_data.wheel == 0))
			{
				mouse_not_release = 0; //no key
			}
			else
			{
				mouse_not_release = 1; //has key
			}
		}
		else if (p->type == NORMAL_KB_DATA_TYPE)
		{ //normal data
			success = usb_keyboard_hid_report(p->buf); //notify
		}
		else if (p->type == CONSUME_DATA_TYPE)
		{ //consumer data
			success = usb_mouse_hid_report(2, p->buf, 2); //notify
		}
		else if (p->type == SYSTEM_DATA_TYPE)
		{ //system data
			success = usb_mouse_hid_report(3, p->buf, 1); //notify
		}

		if(success)
		{ //notify success, pop fifo
			usb_data_fifo.rptr ++;
		}
	}
    
	/* check weather key release because overtime(2s) */
    {
		u8 release_data[8] = {0,0,0,0,0,0,0,0};

		if (mouse_not_release && clock_time_exceed(ms_tick, 2000000))
		{
			if (usb_mouse_hid_report(1, release_data, 6))
			{
				mouse_not_release = 0; //mouse release
			}
		}
		else if (has_consume_key_press && clock_time_exceed(kb_tick, 2000000))
		{
			if (usb_mouse_hid_report(2, release_data, 2))
			{
				has_consume_key_press = 0; //consumer release
			}
		}
		else if (has_system_key_press && clock_time_exceed(kb_tick, 2000000))
		{
			if (usb_mouse_hid_report(3, release_data, 1))
			{
				has_system_key_press = 0; //system release
			}
		}
		
		if (has_normal_key_press && clock_time_exceed(kb_tick, 2000000))
		{
			if (usb_keyboard_hid_report(release_data))
			{
				has_normal_key_press = 0; //normal release
			}
		}
	}
}


/**
 * @brief       This function let mcu suspend
 * @return      
 * @note        
 */
void mcu_enter_suspend(void)
{
	if(clock_time_exceed (tick_suspend_interval, 40000))//40ms
	{
		u8 r = irq_disable();//irq disble
		cpu_sleep_wakeup (SUSPEND_MODE, PM_WAKEUP_TIMER|PM_WAKEUP_CORE, clock_time() + 200 * SYSTEM_TIMER_TICK_1MS);//suspend 200ms
        irq_restore(r);
        tick_suspend_interval = clock_time()|1;//update tick suspend tick
        irq_enable();
	}
}


/**
 * @brief       This function check pair time
 * @return      
 * @note        
 */
static inline void check_pair_timeout()
{
	if (pair_tick && clock_time_exceed(pair_tick, user_config.paring_limit_t*1000000))//over pair time
	{
		clear_pair_enable_flag();
	}
}


/**
 * @brief   clear pair flag
 * @param	none
 * @return	none
 * @note	means exit pair mode
 */
void clear_pair_enable_flag(void)
{
	printf("---clear_pair_enable_flag\n");

#if (GOLD_TEST_DONGLE == 0)
	rf_pair_enable = 0;
#endif

	pair_tick = 0;
	pair_success_flag = 0;
	first_rx_normal_data_tick = 0;
}

/**
 * @brief   check_first_normal_data
 * @param	none
 * @return	none
 * @note	if received normal overtime(1s), clear pair flag
 */
void check_first_normal_data(void)
{
	if(first_rx_normal_data_tick == 0)
	{
		first_rx_normal_data_tick = clock_time()|1;
	}
	else if(rf_pair_enable && clock_time_exceed(first_rx_normal_data_tick,1000000))
	{
	    clear_pair_enable_flag();
	}
}


/**
* @brief	   Common UI initialization functions 
* @param[in]	0: power on   1:wake up  from deep retention 
* @return		one
*/

void public_ui_init(void)
{
    //////////////////////////// basic hardware Initialization	Begin //////////////////////////////////
    /* random number generator must be initiated here( in the beginning of user_init_normal).
     * When deepSleep retention wakeUp, no need initialize again */
    random_generator_init();

    #if (TLKAPI_DEBUG_ENABLE)
        tlkapi_debug_init();
        // TODO: blc_debug_enableStackLog(STK_LOG_NONE);
    #endif

    blc_readFlashSize_autoConfigCustomFlashSector();

    /* attention that this function must be called after "blc readFlashSize_autoConfigCustomFlashSector" !!!*/
    blc_app_loadCustomizedParameters_normal();

    #if (APP_FLASH_PROTECTION_ENABLE)
        app_flash_protection_operation(FLASH_OP_EVT_APP_INITIALIZATION, 0, 0);
        //blc_appRegisterStackFlashOperationCallback(app_flash_protection_operation); //register flash operation callback for stack
    #endif
    //////////////////////////// basic hardware Initialization	End /////////////////////////////////

    blc_initMacAddress(flash_sector_mac_address, mac_public, mac_random_static);

	printf("flash_sector_mac_address: 0x%04x.\n", flash_sector_mac_address);
	printf("flash_sector_2p4_inf: 0x%04x.\n", flash_sector_2p4_inf);

    #if USB_OTA_ENABLE
    /* get firmware information */
    usb_ota_init();
    #endif

    custom_init();

    pp_rf_init();

#if GOLD_TEST_DONGLE
     rf_pair_enable = 1;
#endif

    if (rf_pair_enable)
    {
        pair_tick = clock_time()|1;
    }
}


void usb_host_status_proc(void)
{
    static u8 current_status = 0xff;
    static u8 last_status = 0xff;
    static u32 status_change_tick;
    static u16 status_change_cnt;

    current_status = usb_host_status_check();

	if (last_status != current_status)
	{
		printf("---1 usb_device_status=%d.\r\n", current_status);

		last_status = current_status;; //save current status

		status_change_tick = clock_time()|1; //mark status change tick

		if (current_status == USB_DEVICE_DISCONNECT_PC)
		{
			status_change_cnt = 800;
		}
		else
		{
			status_change_cnt = 200;
		}

		if ((current_status == USB_DEVICE_CHECK_PC_SLEEP) || (current_status == USB_DEVICE_DISCONNECT_PC))
		{
			need_enter_suspend_tick = clock_time()|1; //mart enter sleep tick
		}
	}
	else if (status_change_tick && (clock_time_exceed(status_change_tick, status_change_cnt*1000)))
	{ //debounce status 200ms !!!
		status_change_tick = 0; //clear status change tick

		if (usb_device_status != current_status)
		{
			printf("---2 usb_device_status=%d.\r\n", current_status);
			usb_device_status = current_status; //save current status

			/* current status is connect, last status is disconnect, maybe PC has reboot, if has normal key, notify to PC*/
	        if (usb_device_status == USB_DEVICE_CONNECT_PC)
			{
				if (usb_device_status_last == USB_DEVICE_DISCONNECT_PC)
				{
					printf("pc_power_on");
					if (has_normal_key_press)
					{
						push_usb_fifo(NORMAL_KB_DATA_TYPE, normal_last_data, 8);
					}
				}

				need_enter_suspend_flag = 0;//need_enter suspend flag 0
				need_enter_suspend_tick = 0;//need enter suspend tick 0
			}
			else if (usb_device_status == USB_DEVICE_CHECK_PC_SLEEP) //sleep
			{
                printf("USB_DEVICE_CHECK_PC_SLEEP");
				need_enter_suspend_flag = 1;//need_enter suspend flag 1
				need_enter_suspend_tick = clock_time()|1;//update need enter suspend tick
			}
			else if (usb_device_status == USB_DEVICE_DISCONNECT_PC) //unplug
			{
                printf("USB_DEVICE_DISCONNECT_PC");
				need_enter_suspend_flag = 1;//need enter_suspend_flag 1
				need_enter_suspend_tick = clock_time()|1;//update need enter suspend tick
			}

			usb_device_status_last = usb_device_status; //save host status
		}
	}

    if (usb_device_status==USB_DEVICE_CHECK_PC_SLEEP)
    {
        mcu_enter_suspend();
    }
}

/**
 * @brief       This function is dongle main loop
 * @return      
 * @note        
 */
void main_loop (void)
{
#if (TLKAPI_DEBUG_ENABLE)
     tlkapi_debug_handler();
#endif

#if (APP_WATCHDOG_ENABLE)
    wd_clear();
#endif

    /* USB IRQ process */
    usb_handle_irq();//must first

#if USB_OTA_ENABLE
    /* USB OTA polling */
    usb_update_loop();
#endif

    usb_host_status_proc();

#if EMI_TEST_FUN_ENABLE
    /* USB host cmd process */
    usb_host_cmd_proc();

    if(emi_flag)
    {
        return;
    }
#endif

#if KM_DATA_HANDLE_CALL_BACK_ENABLE
	if( p_keyboard_data_handle_post)
	{ //keyboard data process
		(*p_keyboard_data_handle_post)((u8 *)to_usb_keyboard_data);	//Run the data handler function
		p_keyboard_data_handle_post = NULL;
	}

	if(p_mouse_data_handle_post)
	{ //mouse data process
		(*p_mouse_data_handle_post)((u8 *)to_usb_mouse_data);	//Run the data handler function
		p_mouse_data_handle_post = NULL;
	}
#endif

	if (p_post)
    {
        (*p_post)(raw_pkt);
        p_post = NULL;
    }

	/* notify fifo data to host */
	pull_usb_data();

	/* check_pair_timeout */
    check_pair_timeout();

    /* RF status poll */
	soft_tick_poll();

	if (need_enter_suspend_tick && clock_time_exceed(need_enter_suspend_tick, 3200000))
	{
		need_enter_suspend_tick = 0;
	}

    static u32 tick = 0;
    if(clock_time_exceed(tick, 1000*1000*2))
    {
        tick = clock_time();
        tlkapi_printf(APP_LOG_EN, "loop, g_usb_device_status %d\n", g_usb_device_status);
    }
}



/**
 * @brief       This function custom init
 * @return      
 * @note        
 */
void custom_init(void)
{
	/* Read user configuration information from CFG_ADR_MAC */
	flash_read_page(flash_sector_mac_address, sizeof(custom_cfg_t), (u8*)&user_config.mac_addr);

	/* If the MAC address is not burned, 4-byte MAC is randomly generated and written to the corresponding address */
	if (user_config.mac_addr == U32_MAX)
    {
        generateRandomNum(4, (u8 *)&user_config.mac_addr);
        flash_write_page(flash_sector_mac_address, 4, (u8 *)&user_config.mac_addr);
    }
	printf("---user_cfg.dev_mac = 0x%04x.\r\n",user_config.mac_addr);

	/* Get dongle_id */
	if (user_config.access_code_type != U8_MAX)
	{
		dongle_id = user_config.mac_addr;
	}
	else
	{ //conversion MAC to dongle_id
		int c = tsync_crc16 (0xffff, (u8*)&user_config.mac_addr, 4);
		dongle_id = tsync_access_code_16to32 (c);
	}
	printf("---dongle_id = 0x%04x.\n", dongle_id);
	
	/* Get pair access code, if no burned will be default value */
    if (user_config.rf_id != 0xffff)
    {
		pair_accesscode = rf_access_code_16to32(user_config.rf_id);
    }

	user_config.paring_limit_t = 60; //unit 1s
	user_config.tx_power_emi = DEFAULT_EMI_TX_POWER;


#if (AES_METHOD == 1)
	/* If the AES public key is not burned (that is, full FF), use the default value as the AES public key,
	 * if it is burned (not all FF), use the burned information as the public key */
	for (u8 i = 0; i < 16; i++)
	{
   	    if (user_config.encKey[i] != 0xff)
    	{
    		memcpy(pub_key, &user_config.encKey[0], 16);

    		break;
    	}
	}
#endif

	/* modify internal cap */
	if (user_config.internal_cap != U8_MAX)
	{
		rf_update_internal_cap(user_config.internal_cap);
	}


    AES_KEY tmp_key;
	u8 index = 0;

    for (u8 i = 0; i < PARING_MAX_NUM; i++)
    {
    	/* get device_id */
	    flash_read_page(flash_sector_2p4_inf + ID_LEN*i, ID_LEN, (u8*)&tmp_key.did);

        if (tmp_key.did == U32_MAX)
        {
			break;
        }
		else
		{
			index = (tmp_key.did  & 0x03) - 1; //get device type 0:mouse, 1:keyboard
			memcpy(&key_enc[index].did, &tmp_key.did, ID_LEN); //save device_id to ram
			custom_binding_idx ++; //index plus 1
		}
    }

	if ((ID_LEN * custom_binding_idx) > 3000)
	{
		custom_binding_idx = 0;

		flash_erase_sector(flash_sector_2p4_inf);

		if ((key_enc[0].did != U32_MAX) && (key_enc[0].did != 0))
		{ //valid mouse device_id, write to flash
			flash_write_page(flash_sector_2p4_inf + custom_binding_idx * ID_LEN, ID_LEN, (u8*)&key_enc[0].did);
			custom_binding_idx ++;
		}

		if ((key_enc[1].did != U32_MAX) && (key_enc[1].did != 0))
		{ //valid keyboard device_id, write to flash
			flash_write_page(flash_sector_2p4_inf + custom_binding_idx * ID_LEN, ID_LEN, (u8*)&key_enc[1].did);
			custom_binding_idx ++;
		}
	}

	printf("---custom_binding_idx=%d.\n",custom_binding_idx);
    printf("---mouse_id=0x%04x.\n",key_enc[0].did);
    printf("---kb_id=0x%04x.\n",key_enc[1].did);
}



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
    if(flash_op_evt == FLASH_OP_EVT_APP_INITIALIZATION)
    {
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
            }
            else if(multiBootAddress == MULTI_BOOT_ADDR_0x40000){
                app_lockBlock = FLASH_LOCK_FW_LOW_512K;
            }
            else if(multiBootAddress == MULTI_BOOT_ADDR_0x80000){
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
    else if(flash_op_evt == FLASH_OP_EVT_STACK_OTA_CLEAR_OLD_FW_BEGIN)
    {
        /* OTA clear old firmware begin event is triggered by stack, in "blc ota_initOtaServer_module", rebooting from a successful OTA.
         * Software will erase whole old firmware for potential next new OTA, need unlock flash if any part of flash address from
         * "op addr_begin" to "op addr_end" is in locking block area.
         * In this sample code, we protect whole flash area for old and new firmware, so here we do not need judge "op addr_begin" and "op addr_end",
         * must unlock flash */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA clear old FW begin, unlock flash\n");
        flash_unlock();
    }
    else if(flash_op_evt == FLASH_OP_EVT_STACK_OTA_CLEAR_OLD_FW_END)
    {
        /* ignore "op addr_begin" and "op addr_end" for END event
         * OTA clear old firmware end event is triggered by stack, in "blc ota_initOtaServer_module", erasing old firmware data finished.
         * In this sample code, we need lock flash again, because we have unlocked it at the begin event of clear old firmware */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA clear old FW end, restore flash locking\n");
        flash_lock(flash_lockBlock_cmd);
    }
    else if(flash_op_evt == FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_BEGIN)
    {
        /* OTA write new firmware begin event is triggered by stack, when receive first OTA data PDU.
         * Software will write data to flash on new firmware area,  need unlock flash if any part of flash address from
         * "op addr_begin" to "op addr_end" is in locking block area.
         * In this sample code, we protect whole flash area for old and new firmware, so here we do not need judge "op addr_begin" and "op addr_end",
         * must unlock flash */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA write new FW begin, unlock flash\n");
        flash_unlock();
    }
    else if(flash_op_evt == FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_END)
    {
        /* ignore "op addr_begin" and "op addr_end" for END event
         * OTA write new firmware end event is triggered by stack, after OTA end or an OTA error happens, writing new firmware data finished.
         * In this sample code, we need lock flash again, because we have unlocked it at the begin event of write new firmware */
        tlkapi_printf(APP_FLASH_PROT_LOG_EN, "[FLASH][PROT] OTA write new FW end, restore flash locking\n");
        flash_lock(flash_lockBlock_cmd);
    }
    /* add more flash protection operation for your application if needed */
}
#endif




