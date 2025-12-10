#include "app.h"

volatile __attribute__((section(".sdk_version"))) unsigned char pp_lib_version[]={"$$$321x_dongle_V1.0.1$$$"};

extern _attribute_data_retention_sec_ rf_fast_settle_t *g_fast_settle_cal_val_ptr;
void	rf_fast_settle_get_val(rf_tx_fast_settle_time_e tx_settle_us, rf_rx_fast_settle_time_e rx_settle_us, rf_fast_settle_t *fs_cv);
void	rf_fast_settle_set_val(rf_tx_fast_settle_time_e tx_settle_us, rf_rx_fast_settle_time_e rx_settle_us, rf_fast_settle_t *fs_cv);


_attribute_data_retention_sec_ rf_fast_settle_t fs_cv_2m;


typedef	struct {
	u16		size;
	u16		num;

	u16		wptr;
	u16		rptr;

	u8*		p;
}	pl_fifo_t;


volatile int rf_pair_enable = 1;

_attribute_aligned_(4)  u8 buf_rf_rxfifo[64*2];
_attribute_aligned_(4)  pl_fifo_t  rf_rxfifo=
{
	.size=64,
	.num=2,
	.wptr=0,
	.rptr=0,
	.p=buf_rf_rxfifo,
};

_attribute_aligned_(4)  u8 buf_rf_txfifo[32*16];
_attribute_aligned_(4)  pl_fifo_t  rf_txfifo=
{
	.size=32,
	.num=16,
	.wptr=0,
	.rptr=0,
	.p=buf_rf_txfifo,
};

_attribute_aligned_(4) rf_packet_t  rf_tx_packet;



u8 cb_fifo_rf_rx[48 * 16];
my_fifo_t	rx_rf_fifo =
{
    48,
    16,
    0,
    0,
    cb_fifo_rf_rx,
};

u8 cb_fifo_rf_tx[48 * 16];
my_fifo_t	tx_rf_fifo =
{
    48,
    16,
    0,
    0,
    cb_fifo_rf_tx,
};

volatile rf_packet_t  ack_rf_dat ;

#define RX_FIFO_NUM    4
#define RX_FIFO_DEP    128
unsigned char rx_packet[128 * 4] __attribute__((aligned(4)));


#define FRE_OFFSET 	0
const unsigned char rf_chn[5] =
{
    FRE_OFFSET + 5, FRE_OFFSET + 17, FRE_OFFSET + 30,
    FRE_OFFSET + 45, FRE_OFFSET + 60,
};

/**
 * @brief   set RF channel
 * @param	chn: frequency point
 * @param	set:
 * @return	none
 */
_attribute_ram_code_sec_ void rf_set_channel(signed char chn)
{
    rf_set_chn(rf_chn[chn]);
}

/**
 * @brief   ACK rf data
 * @param	rf_length
 * @return	none
 */
_attribute_ram_code_sec_ void user_rf_ack_send(u8 pipe, int rf_length)
{
	ack_rf_dat.dma_len = rf_tx_packet_dma_len(rf_length + 1);
	ack_rf_dat.rf_len = rf_length;

#if D24G_OTA_ENABLE
	u8*p = my_fifo_get(&tx_rf_fifo);
	
	if (p)
	{
		if (p[1] == D24G_OTA_ACK_CMD)
		{
			ack_rf_dat.dat[2] = 1; //pno_no = 1
			memcpy(&ack_rf_dat.dat[7], &p[2], 24);
		}
	}
#endif

#if MCU_CORE_B80B
	#if MORE_PIPE_ENABLE
		rf_tx_acc_code_select(pipe);
	#else
		rf_tx_acc_code_select(0); 
	#endif
#endif

	rf_set_tx_rx_off();
	rf_start_stx((void *)&ack_rf_dat.dma_len, clock_time());
}


/**
 *  @brief      This function is used to get the calibration value of rf tx/rx fast settle
 *  @param[in]  tx_settle_us    After adjusting the timing sequence, the time required for tx to settle.
 *  @param[in]  rx_settle_us    After adjusting the timing sequence, the time required for rx to settle.
 *  @param[in]  fs_cv           Fast settle related calibration value storage variable address.
 *  @return     none
 */
void rf_fast_settle_get_val(rf_tx_fast_settle_time_e tx_settle_us, rf_rx_fast_settle_time_e rx_settle_us, rf_fast_settle_t *fs_cv)
{
	u8 ble_tx_packet[6];
	unsigned char rf_data_len = 2;
	ble_tx_packet[4]=0;
	ble_tx_packet[5]=0;
	unsigned int rf_tx_dma_len = rf_tx_packet_dma_len(rf_data_len);
	ble_tx_packet[3] = (rf_tx_dma_len >> 24)&0xff;
	ble_tx_packet[2] = (rf_tx_dma_len >> 16)&0xff;
	ble_tx_packet[1] = (rf_tx_dma_len >> 8)&0xff;
	ble_tx_packet[0] = rf_tx_dma_len&0xff;
	//tx
	
    rf_set_tx_rx_off_auto_mode();      //STOP_RF_STATE_MACHINE;
    rf_clr_irq_status(FLD_RF_IRQ_ALL); //CLEAR_ALL_RFIRQ_STATUS;

    rf_set_tx_settle_time(115);        //adjust TX settle time
    rf_set_tx_dma(2, 128);

    for (unsigned char chn = 0; chn <= 80; chn++) {
        rf_set_chn(chn);
        rf_start_stx(ble_tx_packet, rf_stimer_get_tick());

        while (!(rf_get_irq_status(FLD_RF_IRQ_TX)))
            ;
        rf_clr_irq_status(FLD_RF_IRQ_TX);
        rf_tx_fast_settle_get_cal_val(tx_settle_us, chn, fs_cv);

        rf_set_tx_rx_off_auto_mode(); //STOP_RF_STATE_MACHINE;
        rf_clr_irq_status(FLD_RF_IRQ_ALL);
    }

    //rx
    rf_set_rx_settle_time(85); //adjust RX settle time

    #if 0//defined(MCU_CORE_B91) || defined(MCU_CORE_B92)
    rf_start_srx(rf_stimer_get_tick());
    delay_us(85); //Wait for the rx packetization action to complete
    rf_rx_fast_settle_get_cal_val(rx_settle_us, 0, fs_cv);
    while (rf_receiving_flag())
        ;
    rf_set_tx_rx_off_auto_mode(); //STOP_RF_STATE_MACHINE;
    rf_clr_irq_status(FLD_RF_IRQ_ALL);
    #elif 1//defined(MCU_CORE_TL721X) || defined(MCU_CORE_TL321X)
    rf_set_tx_rx_off_auto_mode(); //STOP_RF_STATE_MACHINE;
    rf_clr_irq_status(FLD_RF_IRQ_ALL);
    for (unsigned char chn = 4; chn <= 80; chn += 10) {
        rf_set_chn(chn);
        rf_start_srx(rf_stimer_get_tick());
        delay_us(85); //Wait for the rx packetization action to complete

        rf_rx_fast_settle_get_cal_val(rx_settle_us, chn, fs_cv);
        while (rf_receiving_flag())
            ;
        rf_set_tx_rx_off_auto_mode(); //STOP_RF_STATE_MACHINE;
        rf_clr_irq_status(FLD_RF_IRQ_ALL);
    }
    #endif
}

/**
 *  @brief      This function is used to set the calibration value of rf tx/rx fast settle
 *  @param[in]  tx_settle_us    After adjusting the timing sequence, the time required for tx to settle.
 *  @param[in]  rx_settle_us    After adjusting the timing sequence, the time required for rx to settle.
 *  @param[in]  fs_cv           Fast settle related calibration value storage variable address.
 *  @return     none
 */
void rf_fast_settle_set_val(rf_tx_fast_settle_time_e tx_settle_us, rf_rx_fast_settle_time_e rx_settle_us, rf_fast_settle_t *fs_cv)
{
    g_fast_settle_cal_val_ptr = fs_cv;
    #if 0//defined(MCU_CORE_B91) || defined(MCU_CORE_B92)
    for (unsigned char chn = 4; chn <= 80; chn += 10) {
        rf_tx_fast_settle_set_cal_val(tx_settle_us, chn, fs_cv);
    }
    rf_rx_fast_settle_set_cal_val(rx_settle_us, 0, fs_cv);
    #elif 1//defined(MCU_CORE_TL721X) || defined(MCU_CORE_TL321X)
    for (unsigned char chn = 4; chn <= 80; chn += 10) {
        rf_tx_fast_settle_set_cal_val(tx_settle_us, chn, fs_cv);
        rf_rx_fast_settle_set_cal_val(rx_settle_us, chn, fs_cv);
    }
    #endif
}

/**
 *  @brief      This function is used to set rf tx/rx fast settle
 *  @param[in]  tx_settle_us    After adjusting the timing sequence, the time required for tx to settle.
 *  @param[in]  rx_settle_us    After adjusting the timing sequence, the time required for rx to settle..
 *  @return     none
*/
void rf_fast_settle_setup(rf_tx_fast_settle_time_e tx_settle_us, rf_rx_fast_settle_time_e rx_settle_us)
{
	u8 ble_tx_packet[6];
	unsigned char rf_data_len = 2;
	ble_tx_packet[4]=0;
	ble_tx_packet[5]=0;
	unsigned int rf_tx_dma_len = rf_tx_packet_dma_len(rf_data_len);
	ble_tx_packet[3] = (rf_tx_dma_len >> 24)&0xff;
	ble_tx_packet[2] = (rf_tx_dma_len >> 16)&0xff;
	ble_tx_packet[1] = (rf_tx_dma_len >> 8)&0xff;
	ble_tx_packet[0] = rf_tx_dma_len&0xff;
	//tx
	rf_set_tx_rx_off_auto_mode();//STOP_RF_STATE_MACHINE;
	rf_clr_irq_status(FLD_RF_IRQ_ALL);//CLEAR_ALL_RFIRQ_STATUS;

	rf_set_tx_settle_time(115);//adjust TX settle time
	rf_set_tx_dma(2,128);

	for(unsigned char chn=0;chn<=80;chn++)
	{
		rf_set_chn(chn);
		rf_start_stx(ble_tx_packet,rf_stimer_get_tick());
		delay_us(115);//Wait for the tx packetization action to complete, ensuring that the settle time on each channel

		rf_tx_fast_settle_update_cal_val(tx_settle_us,chn);

		rf_set_tx_rx_off_auto_mode();//STOP_RF_STATE_MACHINE;
		rf_clr_irq_status(FLD_RF_IRQ_ALL);
	}

	//rx
	rf_set_rx_settle_time(85);//adjust RX settle time
	rf_start_srx(rf_stimer_get_tick());
	delay_us(85);//Wait for the rx packetization action to complete

#if (MCU_CORE_TYPE == MCU_CORE_B91)

	rf_rx_fast_settle_update_cal_val(rx_settle_us,0);
	rf_set_tx_rx_off_auto_mode();//STOP_RF_STATE_MACHINE;
	rf_clr_irq_status(FLD_RF_IRQ_ALL);
#elif ((MCU_CORE_TYPE == MCU_CORE_TL721X)||(MCU_CORE_TYPE == MCU_CORE_TL321X))
	rf_set_tx_rx_off_auto_mode();//STOP_RF_STATE_MACHINE;
	rf_clr_irq_status(FLD_RF_IRQ_ALL);
	for(unsigned char chn=4;chn<=80;chn+=10)
	{
		rf_set_chn(chn);
		rf_start_srx(rf_stimer_get_tick());
		delay_us(85);//Wait for the rx packetization action to complete

		rf_rx_fast_settle_update_cal_val(rx_settle_us,chn);

		rf_set_tx_rx_off_auto_mode();//STOP_RF_STATE_MACHINE;
		rf_clr_irq_status(FLD_RF_IRQ_ALL);
	}

#endif
}

/**
 * @brief       This function set to init rf drv private 2m
 * @return      
 * @note        
 */
_attribute_ram_code_sec_ void pp_rf_init(void)
{
    rf_mode_init();
    rf_set_pri_2M_mode();

    pm_set_suspend_power_cfg(FLD_PD_ZB_EN, 1);

    rf_set_rx_dma(rx_packet, RX_FIFO_NUM - 1, RX_FIFO_DEP);

    rf_set_tx_dma(2, 128);

    rf_set_preamble_len(4);
    rf_set_access_code_len(5);
    reg_rf_modem_sync_thres_ble = 38;

    #if 1
    rf_fast_settle_get_val(TX_SETTLE_TIME_23US, RX_SETTLE_TIME_15US, &fs_cv_2m);
    rf_fast_settle_set_val(TX_SETTLE_TIME_23US, RX_SETTLE_TIME_15US, &fs_cv_2m);
    if(-1 == rf_fast_settle_config(TX_SETTLE_TIME_23US,RX_SETTLE_TIME_15US))
    {
        //Incorrect configuration.
    }
    rf_tx_fast_settle_en();
    rf_rx_fast_settle_en();
    rf_set_tx_settle_time(23);
    rf_set_rx_settle_time(15);
#endif
    plic_interrupt_enable(IRQ_ZB_RT);
    rf_set_irq_mask(FLD_RF_IRQ_TX|FLD_RF_IRQ_RX);

    rf_set_power_level_index(DEFAULT_NORMAL_TX_POWER);
}


/**
 * @brief   Convert the access code
 * @param	code
 * @return	result
 */
static inline u32 rf_access_code_24to32 (u32 code)
{
	u32 r = (code & 0x00ffff00)>>8;
	u32 p = code & 0xff;
	u32 t = 0;
	for (int i=0; i<8; i++) {
		t = t << 2;
		t |= ((p & BIT(i)) ? 1 : 2);
		t = t << 2;
		t |= (r & 0x03);
		r = r >>2;
	}
	return t;
}

/**
 * @brief       This function set pair access code
 * @param[in]   code	- access code
 * @return      
 * @note        
 */
void set_pair_access_code(u32 code)
{
	//rf_access_code_comm(code);

    reg_rf_access_code =  ((code & 0xffffff00) | 0x71);
    reg_rf_access_4 = code;
    //The following two lines of code are for trigger access code in S2,S8 mode.It has no effect on other modes.
    reg_rf_modem_mode_cfg_rx1_0 &= ~FLD_RF_LR_TRIG_MODE;
    write_reg8(0x170425, read_reg8(0x170425) | 0x01);
}

/**
 * @brief       This function set data access code
 * @param[in]   code	- access code
 * @return      
 * @note        
 */
void set_data_access_code(u32 code)
{
	//rf_access_code_comm(code);
    reg_rf_access_code =  ((code & 0xffffff00) | 0x77);
    reg_rf_access_4 = code;
    //The following two lines of code are for trigger access code in S2,S8 mode.It has no effect on other modes.
    reg_rf_modem_mode_cfg_rx1_0 &= ~FLD_RF_LR_TRIG_MODE;
    write_reg8(0x170425, read_reg8(0x170425) | 0x01);
}


/**
 * @brief       This function get crc 16
 * @param[in]   crc	- 
 * @param[in]   len	- 
 * @param[in]   pD	- 
 * @return      
 * @note        
 */
unsigned short tsync_crc16(unsigned short crc, unsigned char *pD, int len)
{
	#define	poly			0x8408
	int i,j;
    for(j=len; j>0; j--)
    {
        unsigned int ds = *pD++;
        for(i=0; i<8; i++)
        {
        	int bit = (crc ^ ds ) & 1;
        	crc = crc >> 1;
        	if (bit)
        	{
				crc = crc ^ poly;
			}
			ds = ds >> 1;
        }
    }
	return crc;
}


/**
 * @brief       This function sync access code 16 to 32 bits
 * @param[in]   code	- 
 * @return      
 * @note        
 */
unsigned int tsync_access_code_16to32 (unsigned short code)
{
	unsigned int r = 0;
	for (int i=0; i<16; i+=2) {
		r = r << 4;
		int c = (code >> i) & 3;
		r |= (c<<2) | ((~c) & 3);
	}
	return r;
}

/**
 * @brief   This function serves to set RF access code 6bit to 32bit.
 * @param[in]  code - the access code.
 * @return  the value of the access code.
 */
unsigned int rf_access_code_16to32 (unsigned short code)
{
	unsigned int r = 0;
	for (int i=0; i<16; i++) {
		r = r << 2;
		r |= code & BIT(i) ? 1 : 2;
	}
	return r;
}

/**
 * @brief   This function serves to set RF access code 6bit to 32bit.
 * @param[in]   code - the access code.
 * @return  the value of access code.
 */
static inline unsigned short rf_access_code_32to16 (unsigned int code)
{
	unsigned short r = 0;
	for (int i=0; i<16; i++) {
		r = r << 1;

		r |= (code & BIT(i*2)) ? 1 : 0;

	}
	return r;
}


/**
*  @brief 	 rf start rx
*  @param[in]  tick  rx start tick time  
*  @param[in]  timeout_us  rx timeout
*  @return	none
*/

_attribute_ram_code_sec_ void pp_rf_start_srx(unsigned int tick, u32 timeout_us)
{
	reg_rf_ll_rx_fst_timeout = timeout_us;					// first timeout.
	reg_rf_ll_cmd_schedule = tick;
	reg_rf_ll_ctrl3 |= FLD_RF_R_CMD_SCHEDULE_EN;	// Enable cmd_schedule mode.
	reg_rf_ll_cmd = 0x86;
}


/**
 * @brief       This function deal 2m private irq
 * @return      
 * @note        
 */
_attribute_ram_code_sec_ void pp_rf_irq_handler(void)
{
    if(rf_get_irq_status(FLD_RF_IRQ_RX))
    {
        rf_rx_irq_handle();
		rf_clr_irq_status(FLD_RF_IRQ_RX);
    }

    if(rf_get_irq_status(FLD_RF_IRQ_TX))
    {
        rf_tx_irq_handle();
        rf_clr_irq_status(FLD_RF_IRQ_TX);
    }
}

/**
 * @brief       This function handle rf tx handle
 * @return      
 * @note        
 */
_attribute_ram_code_sec_ void rf_tx_irq_handle(void)
{
    rf_set_tx_rx_off();		//add for save

    rf_set_channel (host_channel);//set chn
    rf_set_rxmode ();//rxmode
}


/**
 * @brief       This function handle rf_rx irq
 * @return      
 * @note        
 */
_attribute_ram_code_sec_ void rf_rx_irq_handle(void)
{
	u8 need_ack = 0;
	u8 hw_crc_ok = 0;
	u8 more_pipe_enable = 0;
	u8 pipe = 0;

    raw_pkt = rx_packet;
    rf_packet_t *p_rf_rx_data = (rf_packet_t*)raw_pkt;

	/* check data crc16 and data length */
    if (rf_pri_tpll_packet_crc_ok(raw_pkt))
    {
        hw_crc_ok = 1;
        #if MORE_PIPE_ENABLE
        pipe = GET_RX_PIPE(raw_pkt);
        #endif
#if 0
        for (int i = 0; i < 20; i++)
        {
             printf("%x ", raw_pkt[i]);
        }
        printf("\r\n");
#endif
    }

	#if MORE_PIPE_ENABLE
        more_pipe_enable = 1;
	#endif

    if (rf_pair_enable || more_pipe_enable) //pair en
    {
		if (hw_crc_ok)
		{
			pair_data_t *pair_data_ptr = (pair_data_t*)&p_rf_rx_data->dat[0];//pair data

            //printf("pair_data_ptr->cmd %d\r\n", pair_data_ptr->cmd);
           // tlkapi_printf(APP_LOG_EN, "pair_data_ptr->cmd %d\r\n",pair_data_ptr->cmd);

		#if (GOLD_TEST_DONGLE || MORE_PIPE_ENABLE)
			#if (AES_METHOD == 1)
				if (((pair_data_ptr->cmd == (PAIR_CMD|BIT(7))) && (rf_pair_enable)) || (pair_data_ptr->cmd == (RECONNECT_CMD|BIT(7))))
			#else
				if (((pair_data_ptr->cmd == PAIR_CMD) && (rf_pair_enable)) || (pair_data_ptr->cmd == RECONNECT_CMD))
			#endif
		#else
			#if (AES_METHOD == 1)
				if (pair_data_ptr->cmd == (PAIR_CMD|BIT(7))) //pair enc cmd
			#else
				if (pair_data_ptr->cmd == PAIR_CMD) //pair cmd
			#endif
		#endif
				{
					need_ack = rf_pair_response(p_rf_rx_data);//pair rsp
				}
				else 
				{
					need_ack = rf_km_data_repsonse(p_rf_rx_data, hw_crc_ok, pipe);//kmdata rsp
				}
			
		}
    } 
	else 
	{
		need_ack = rf_km_data_repsonse(p_rf_rx_data, hw_crc_ok, pipe);//kmdata rsp
	}

	if (need_ack)
	{
		rx_fail = 0;
	}
    raw_pkt[0] = 1;
}





