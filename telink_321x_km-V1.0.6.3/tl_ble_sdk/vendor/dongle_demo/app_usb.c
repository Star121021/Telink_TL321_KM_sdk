#include "app.h"

extern int ota_program_offset;

#if USB_OTA_ENABLE
OUTPUT_DEV_INFO output_dev_info =
{
    0,//u32 bin_crc;
    0x01020304, //u32 fw version
};
#endif

int push_fifo_app(my_fifo_t *f, u8 type, u8 *buf, u8 len)
{
    if (((f->wptr - f->rptr) & 255) >= f->num)
    {
        return 1;
    }

    if (len > f->size)
    {
        return 2;
    }
    u8 *pd = f->p + (f->wptr++ & (f->num - 1)) * f->size;
    *pd++ = len ;
    *pd++ = type ;
	for(int i=0;i<len;i++)
	{
		*pd++=buf[i];
	}

    return 0;
}

void app_usb_init(void)
{
    usb_init();
    /* enable data endpoint USB_EDP_MOUSE. */
    usbhw_set_eps_en(BIT(USB_EDP_MOUSE)|BIT(USB_EDP_KEYBOARD_IN)\
    |BIT(USB_EDP_VENDOR_IN)|BIT(USB_EDP_VENDOR_OUT)|BIT(USB_EDP_OTA_IN)|BIT(USB_EDP_OTA_OUT));

    usbhw_set_ep_addr(USB_EDP1_IN, 0);//16
    usbhw_set_ep_addr(USB_EDP2_IN, 0x10);//16
    usbhw_set_ep_addr(USB_EDP3_IN, 0x20);//64
    usbhw_set_ep_addr(USB_EDP4_IN, 0x60);//64
    usbhw_set_ep_addr(USB_EDP5_OUT, 0xA0);//64
    usbhw_set_ep_addr(USB_EDP6_OUT, 0xE0);//64

    BIT_CLR(reg_usb_iso_mode, 6);//clear ep6 ios mode

    //enable USB DP pull up 1.5k
    usb_set_pin(1);

    pm_set_suspend_power_cfg(FLD_PD_USB_EN, 1);
}



extern my_fifo_t usb_to_pc_data;
MYFIFO_INIT(usb_to_pc_data, 64, 4);

static u32 notify_rsp_tick;
u32 blt_ota_start_tick;
u8 usb_start_flag = 0;
u8 ui_ota_is_working = 0;

unsigned short crc16_user (unsigned char *pD, int len)
{
	unsigned short crc16_poly_user[2] = {0, 0xa001}; 
	unsigned short crc = 0xffff;
	int i,j;

	for(j=len; j>0; j--)
	{
		unsigned char ds = *pD++;
		for(i=0; i<8; i++)
		{
			crc = (crc >> 1) ^ crc16_poly_user[(crc ^ ds ) & 1];
			ds = ds >> 1;
		}
	}

	return crc;
}

u8 vendor_usb_in_data(u8 *data, u16 length)
{
    if (g_usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)
    {
        usb_hardware_remote_wakeup();
    }
    if(usbhw_is_ep_busy(USB_EDP_VENDOR_IN))
    {
        return 1;
    }

    reg_usb_ep_ptr(USB_EDP_VENDOR_IN) = 0;

    for(int i = 0; i < length; ++i)
    {
        reg_usb_ep_dat(USB_EDP_VENDOR_IN) = data[i];
    }

    reg_usb_ep_ctrl(USB_EDP_VENDOR_IN) = FLD_EP_DAT_ACK | (edp_toggle[USB_EDP_VENDOR_IN] ? FLD_USB_EP_DAT1 : FLD_USB_EP_DAT0);  // ACK
    edp_toggle[USB_EDP_VENDOR_IN] ^= 1;

	return 1;
}


u8 ota_usb_in_data(u8 *data, u16 length)
{
    if (g_usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)
    {
        usb_hardware_remote_wakeup();
    }
    if(usbhw_is_ep_busy(USB_EDP_OTA_IN))
    {
        return 0;
    }

    reg_usb_ep_ptr(USB_EDP_OTA_IN) = 0;

    for(int i = 0; i < length; ++i)
    {
        reg_usb_ep_dat(USB_EDP_OTA_IN) = data[i];
    }

    reg_usb_ep_ctrl(USB_EDP_OTA_IN) = FLD_EP_DAT_ACK | (edp_toggle[USB_EDP_OTA_IN] ? FLD_USB_EP_DAT1 : FLD_USB_EP_DAT0);  // ACK
    edp_toggle[USB_EDP_OTA_IN] ^= 1;

	return 1;
}


void usb_ota_init(void)
{
	u32 startup_flag = 0;
	flash_read_page(0x20, sizeof(startup_flag), (u8 *)&startup_flag);

	if(START_UP_FLAG == startup_flag)
	{
		ota_program_offset = FW_SECTOR_LENGTH;
	}

	printf("***********************************************************\r\n");
	printf("****** firmware_addr = 0x%03x, ota_addr = 0x%03x ******\r\n", USER_FW_ADDR, ota_program_offset);
	printf("***********************************************************\r\n");

	u32 bin_size = 0;
	flash_read_page(USER_FW_ADDR + 0x18, 4, (u8 *)&bin_size);
	flash_read_page(USER_FW_ADDR + (bin_size - 4), 4, (u8 *)&output_dev_info.bin_crc);
}


int usb_ota_resut(u8 result)
{
	usb_data_t p;
	int ret= 0;
	p.report_id = USB_VENDOR_REPORT_ID;
	p.opcode = 0x02;
	p.length = 3;
	p.dat[0] = 0x06;
	p.dat[1] = 0xff;
	p.dat[2] = result;

    ota_usb_in_data(&p.report_id,USB_OTA_LENGTH);
    #if 0
    while(1)
	{
		usb_handle_irq();
		if(clock_time_exceed(tick, 50000))
		{
			tick=clock_time();
			if(count==0)
			{
				ret=vendor_usb_in_data(&p.report_id,USB_OTA_LENGTH);
				if(ret)
				{
					count=1;
				}
			}
			else
			{
				break;
			}
		}
		
	}
    #endif
	printf("---usb_ota_result = 0x%01x.\r\n", result);

	start_reboot();

	return ret;
}

void notify_rsp_update (void)
{
    if(notify_rsp_tick && clock_time_exceed(notify_rsp_tick, 600))
	{
		u8*p = my_fifo_get(&usb_to_pc_data);

		if(p)
		{
			int length=p[0]+(p[1]<<8);

			if(ota_usb_in_data(&p[2],length))
			{
				my_fifo_pop(&usb_to_pc_data);
				notify_rsp_tick = 0;
			}
		}
		else
		{
			notify_rsp_tick = 0;
		}
	}
}

void usb_update_loop(void)
{

	if((usb_start_flag == 1) && clock_time_exceed(blt_ota_start_tick , 120000000))
	{
		usb_ota_resut(OTA_TIMEOUT);
	}

	notify_rsp_update();
}


void notify_rsp_buf_init(void)
{
    my_fifo_reset(&usb_to_pc_data);
}


void app_enter_ota_mode(void)
{
	ui_ota_is_working = 1;

	printf("---start ota\r\n");

	blt_ota_start_tick = clock_time();
	usb_start_flag = 1;
}


u8 usb_ota_write(usb_data_t *p_usb)
{
	static	u16 ota_index=0;
	static u16 start_index=0;
	static u32 flash_write_addr=0;
	static u8 first_3_packet_data_buf[16 * 3];
	static u32 fw_size=0;
	static u8 ota_error_flag=0;
	ota_pdu16_t *pd = (ota_pdu16_t*)&p_usb->dat[0];

	if((pd->adr_index== CMD_OTA_START)&&(p_usb->length==2))
	{
		blt_ota_start_tick = clock_time();
		usb_start_flag = 1;

        notify_rsp_buf_init();

	#if APP_WATCHDOG_ENABLE
		wd_stop();
	#endif

#if APP_FLASH_PROTECTION_ENABLE
        app_flash_protection_operation(FLASH_OP_EVT_STACK_OTA_WRITE_NEW_FW_BEGIN, 0, 0);
#endif
		ota_index=0;

		flash_write_addr=0;
		start_index=0;
		fw_size=0;
		ota_error_flag=OTA_SUCCESS;
		flash_erase_sector(ota_program_offset);
		app_enter_ota_mode();

		printf("******** usb_ota_start at=0x%03x ********\r\n",ota_program_offset);
		return ota_error_flag;
	}
	else if(ota_error_flag==OTA_SUCCESS)
	{
		if((pd->adr_index == CMD_OTA_END)&&(p_usb->length==6))
		{
			printf("---usb_ota_end\r\n");
			u32 *telink_mark=(u32*)&first_3_packet_data_buf[32];
			if(telink_mark[0]!=0x544c4e4b)
			{
				ota_error_flag = OTA_FIRMWARE_MARK_ERR;
				return ota_error_flag;
			}
			u32 real_bin_size = 0;
			real_bin_size = fw_size-4;
			printf("---real_bin_size=%d_%d.fw_size=%d.\n",real_bin_size,(start_index*16),fw_size);
			if(real_bin_size!=(start_index*16))
			{
				ota_error_flag=OTA_FW_SIZE_ERR;
				return ota_error_flag;
			}

			printf("******** write first packet to addr:0x%03x ********\n",ota_program_offset);
			flash_write_page(ota_program_offset, 16 * 3,first_3_packet_data_buf);

			u8 read_flash_buf[48];
			flash_read_page(ota_program_offset, 16 * 3, read_flash_buf);

			if(memcmp(read_flash_buf, first_3_packet_data_buf, 48))
			{  //do not equal
				flash_erase_sector(ota_program_offset);
				ota_error_flag = OTA_WRITE_FLASH_ERR;
				return ota_error_flag;
			}

			u32 flag = 0;

			u8 ret = flash_fw_check(0xffffffff); 

			if(ret==0)
			{
				extern u32 fw_crc_init;
				printf("---fw_crc_init=0x%04x\r\n",fw_crc_init);

				printf("---usb ota success,erase Firmware\r\n");
				flash_write_page(USER_FW_ADDR + 0x20, 4, (u8 *)&flag);	//Invalid flag
				usb_ota_resut(OTA_SUCCESS);
			}
			else
			{
				printf("---usb ota fail,erase OTA\r\n");
				flash_erase_sector(ota_program_offset);
				ota_error_flag=OTA_FW_CHECK_ERR;
				return ota_error_flag;
			}
		}
		else 
		{
			if((p_usb->length%20)!=0)
			{
				ota_error_flag=OTA_PDU_LEN_ERR;
				return ota_error_flag;
			}
			u8 cnt=p_usb->length/20;
			
			for(u8 i=0;i<cnt;i++)
			{
				pd=(ota_pdu16_t*)&p_usb->dat[20*i];
				//printf("pd_crc=%02x.user_crc=0x%02x.\n",pd->crc,crc16_user((u8*)&pd->cmd,18));
				if(crc16_user((u8*)&pd->adr_index,18)==pd->crc_16)
				{
					if(pd->adr_index==0x0000)//first_data
		 			{
						memcpy(first_3_packet_data_buf,pd->data,16);
						start_index = 0;
		 			} else if (pd->adr_index==0x0001) {
                        memcpy(&first_3_packet_data_buf[16], pd->data,16);
                        fw_size = pd->data[8] | (pd->data[9] <<8) |(pd->data[10]<<16) | (pd->data[11]<<24);
                        start_index = pd->adr_index;
                        if((fw_size) > FW_SECTOR_LENGTH)//128k
                        {
                            ota_error_flag=OTA_FW_SIZE_ERR;
                            return ota_error_flag;
                        }

                        if((fw_size) < flash_write_addr)
                        {
                            ota_error_flag = OTA_FW_SIZE_ERR;
                            return ota_error_flag;
                        }
                    } else if (pd->adr_index==0x0002) {
                        start_index=pd->adr_index;
                        memcpy(&first_3_packet_data_buf[32], pd->data, 16);
                    }
					else
					{
						if((start_index+1)!=pd->adr_index)
						{
							ota_error_flag=OTA_DATA_PACKET_SEQ_ERR;
							return ota_error_flag;
						}
						start_index=pd->adr_index;

						if((fw_size)<flash_write_addr)
						{
							ota_error_flag=OTA_FW_SIZE_ERR;
							return ota_error_flag;
						}

						if(ota_error_flag==OTA_SUCCESS)
						{
                            if((flash_write_addr%4096)==0)
                            {
                                flash_erase_sector(flash_write_addr+ota_program_offset);
                            }
                            flash_write_page(flash_write_addr+ota_program_offset,16,pd->data);
						}
					}
					flash_write_addr+=16;
				}
				else
				{
					ota_error_flag=OTA_DATA_CRC_ERR;
					return ota_error_flag;
				}
			}
		}
	}

	return ota_error_flag;
}

u8 usb_data_handle(usb_data_t *p,u16 length)
{
	if (((p->report_id == USB_OTA_REPORT_ID) && (length == USB_OTA_LENGTH))||\
        ((p->report_id == D24G_OTA_REPORT_ID) && (length == D24G_OTA_LENGTH)))
	{ //if received USB data is OTA data
		if ((p->opcode == 0x01) && (p->length == 0))
		{ //PC get firmware version,
			p->length = 8;
			memcpy(&p->dat[0], (u8 *)&output_dev_info.fw_version, 4);
			memcpy(&p->dat[4], (u8 *)&output_dev_info.bin_crc, 4);
		}
		else if (p->opcode == 0x02)
		{ //PC send OTA data, check OTA data is right or wrong, if right write data to flash ,if wrong return ota_error_flag
			if (p->report_id == USB_OTA_REPORT_ID)
			{
				u8 ota_error_flag = usb_ota_write(p);

				if(ota_error_flag)
				{ //OTA data is wrong, run OTA result call back
					usb_ota_resut(ota_error_flag);
				}
			}
		}

		/* ACK received packet data to PC */
		if (ota_usb_in_data(&p->report_id, length) == 0)
		{
			if (p->report_id == USB_OTA_REPORT_ID || p->report_id == D24G_OTA_REPORT_ID)
			{	//notify fail, mark time and push ACK data to fifo, wait for next notify, until notify success or OTA timeout fail
				notify_rsp_tick = clock_time()|1;
				my_fifo_push(&usb_to_pc_data, &p->report_id, length);
			}

			return 0;
		}
	}


    return 1;
}


void hid_ota_out_report_handle(u8 *data, u16 length)
{
	u8 report_id;

    //tlkapi_send_string_data(APP_LOG_EN, "hid out length = %d\r\n", &length, 2);

    report_id = data[0];

#if USB_OTA_ENABLE
	if(report_id == USB_VENDOR_REPORT_ID && length == USB_OTA_LENGTH)
	{
		usb_data_t *p = (usb_data_t *)&data[0];
        if (p->opcode == APP_DATA_TYPE_GET_VERSION || p->opcode == APP_DATA_TYPE_USB_OTA) {
            usb_data_handle(p, length);
        }
	}
#endif
#if D24G_OTA_ENABLE
    else if (report_id == D24G_OTA_REPORT_ID) {
        //if (length == D24G_OTA_LENGTH) {
            push_fifo_app(&tx_rf_fifo, D24G_OTA_ACK_CMD, &data[0], D24G_OTA_LENGTH);
        //}
    }
#endif
}

void hid_vendor_out_report_handle(u8 *data, u16 length)
{

    tlkapi_send_string_data(APP_LOG_EN, "length = %d\r\n", &length, 2);
}


/**
 * @brief	usb_mouse_hid_report
 * @param	report_id
 * @param	p
 * @param	len
 * @return	result
 */
int usb_mouse_hid_report(u8 report_id, unsigned char * p, u8 len)
{
	if (usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)
    {
        usb_hardware_remote_wakeup();
        //need_enter_suspend_flag = 0;
        return 0;
    }
    else if ((usb_device_status != USB_DEVICE_CONNECT_PC))
    { //host status wrong, return directly
        return 1;
    }

	if (usbhw_is_ep_busy(USB_EDP_MOUSE))
	{
        return 0;
    }

	reg_usb_ep_ptr(USB_EDP_MOUSE) = 0;

	if (usb_mouse_report_proto == 0)
	{
		reg_usb_ep_dat(USB_EDP_MOUSE) = p[0]; //btn
		reg_usb_ep_dat(USB_EDP_MOUSE) = p[1]; //xl8
        reg_usb_ep_dat(USB_EDP_MOUSE) = p[3]; //yl8
	}
	else
	{
		reg_usb_ep_dat(USB_EDP_MOUSE) = report_id;

		for(u8 i = 0; i < len; i++)
		{
			reg_usb_ep_dat(USB_EDP_MOUSE) = p[i];
		}
	}

    reg_usb_ep_ctrl(USB_EDP_MOUSE) = FLD_EP_DAT_ACK | (edp_toggle[USB_EDP_MOUSE] ? FLD_USB_EP_DAT1 : FLD_USB_EP_DAT0); // ACK
    edp_toggle[USB_EDP_MOUSE] ^= 1;

	return 1;
}


/**
 * @brief	usb_keyboard_hid_report_aaa
 * @param	data
 * @return	result
 */
int usb_keyboard_hid_report(unsigned char *data)
{
    if (usb_device_status == USB_DEVICE_CHECK_PC_SLEEP)
    {
        usb_hardware_remote_wakeup();
        need_enter_suspend_flag = 0;
		return 0;
    }
	else if((usb_device_status != USB_DEVICE_CONNECT_PC))
    { //host status wrong, return directly
    	return 1;
    }

	if (usbhw_is_ep_busy(USB_EDP_KEYBOARD_IN))
	{
		return 0;
	}

	reg_usb_ep_ptr(USB_EDP_KEYBOARD_IN) = 0; //point to keyboard endpoint

	for(int i = 0; i < 8; ++i) {
    	reg_usb_ep_dat(USB_EDP_KEYBOARD_IN) = data[i]; //notify data
    }

    reg_usb_ep_ctrl(USB_EDP_KEYBOARD_IN) = FLD_EP_DAT_ACK | (edp_toggle[USB_EDP_KEYBOARD_IN] ? FLD_USB_EP_DAT1 : FLD_USB_EP_DAT0); // ACK
    edp_toggle[USB_EDP_KEYBOARD_IN] ^= 1;

	return 1;
}

int sm_sum_x, sm_pre_x, sm_sum_y, sm_pre_y;
s16 x_smoother;
s16 y_smoother;

/**
 * @brief       This function smoother x,y data
 * @return      
 * @note        
 */
void iir_smoother(void)
{
    sm_sum_x = sm_sum_x - sm_pre_x + x_smoother;//sum -pre +now
    sm_pre_x = sm_sum_x / 2;//pre = sum/2
    x_smoother = sm_pre_x;//pkt is now pre

    sm_sum_y = sm_sum_y - sm_pre_y + y_smoother;//sum -pre +now
    sm_pre_y = sm_sum_y / 2;//pre = sum/2
    y_smoother = sm_pre_y;//pkt is now pre
}


/**
 * @brief       This function clear smoother
 * @return      
 * @note        
 */
static inline void iir_smoother_clear(void)
{
    sm_sum_x = 0;//0
    sm_pre_x = 0;//0

    sm_sum_y = 0;//0
    sm_pre_y = 0;//0
}

#define sm_dyn_pth1  6
#define  sm_dyn_pth2 4

/**
 * @brief       This function adaptive smoother
 * @return      
 * @note        
 */
u8 adaptive_smoother(void)
{
     static u8 asm_flg = 0;
     static u32 sm_last_smoother_tick = 0;

    //auto clear asm sum when no data for a long time
    if (asm_flg && clock_time_exceed(sm_last_smoother_tick, 100000))//100ms
    {
        asm_flg = 0;//reset asm_flg 0
        iir_smoother_clear();//smooth
    }
    if (!asm_flg)
    {
        if ((abs(x_smoother) > sm_dyn_pth1) || (abs(y_smoother) > sm_dyn_pth1))
        {
            asm_flg = 1;
            iir_smoother();//smoother
        }
        else
        {
            asm_flg = 0;
            iir_smoother_clear();//smooth clear
        }
    }
    else
    {
        if ((abs(x_smoother) < sm_dyn_pth2) && (abs(y_smoother) < sm_dyn_pth2))
        {
            asm_flg = 0;
            iir_smoother_clear();//smooth clear
        }
        else
        {
            asm_flg = 1;
            iir_smoother();//smoother
        }
    }

    if (asm_flg)
    {
        sm_last_smoother_tick = clock_time();//update tick
    }

    return asm_flg;
}


