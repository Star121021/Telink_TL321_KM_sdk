#include "app_public.h"

u8 allow_suspend = 0;
u8 need_wake_up_host_flag;
u32 tick_resume_host;
u32 tick_host_start_power_off=0;
/**
 * @brief      This function serves to return report to host
 * @param[in]  end_point - usb endpoint 
 * @param[in]  report_id - usb report ID
 * @param[in]  *data - report data
 * @param[in]  cnt - data length
 * @return     0 success   1 fail
 */

int usb_hid_report(u8 end_point,unsigned char report_id, unsigned char *data, int cnt)
{
	if (g_usb_device_status == USB_DEVICE_SUSPEND)
    {
        usb_hardware_remote_wakeup();
    }

    if(usbhw_is_ep_busy(end_point))
    {
        return 1;
    }


    reg_usb_ep_ptr(end_point) = 0;

    if(report_id!=0)
    {
		 reg_usb_ep_dat(end_point) = report_id;
    }
    for(int i=0;i<cnt;++i)
    {
        reg_usb_ep_dat(end_point) = data[i];
    }

    reg_usb_ep_ctrl(end_point) = FLD_EP_DAT_ACK | (edp_toggle[end_point] ? FLD_USB_EP_DAT1 : FLD_USB_EP_DAT0);  // ACK
    edp_toggle[end_point] ^= 1;

    return 0;
}


/**
 * @brief       This function notify usb data
 * @return      
 * @note        
 */
void usb_notify_data_proc_aaa()
{
	int success=1;//fail

	 if (my_fifo_get(&fifo_km)!=0)//has fifo data
	 {
		TX_PACKET *p = (TX_PACKET*) my_fifo_get(&fifo_km);//point to data
	    if(combination_flag)
		{
 			memset(p->buf, 0, p->len);//set 0 to data
     	}
		
		else if(p->type == HAS_CONSUMER_REPORT)//consumer report
		{
			u16 temp=0;
			if(p->buf[0]!=0)// no release data
			{
			   temp=consumer_list[p->buf[0] - C_INDEX_START];//get c key
			}
			else
			{
				temp=0;
			}

			//success=usb_mouse_hid_report_aaa(2, (u8*)&temp, 2);//send data to usb
			success=usb_hid_report(USB_EDP_MOUSE,2, (u8*)&temp, 2);	
			tlkapi_printf(APP_LOG_EN, "send usb consume %04x, %d\r\n", temp,success);
		 }
		 else if(p->type == HAS_KEYBOARD_REPORT)//has normal key
		 {
			    //success=usb_keyboard_hid_report_aaa(p->buf);//send to usb
			    success = usb_hid_report(USB_EDP_KEYBOARD_IN,0, p->buf, 8);
				tlkapi_printf(APP_LOG_EN, "send usb kb %d\r\n", success);
		 }
		 else if(p->type == HAS_SYSYTEM_REPORT)//sys key hav
		 {
                //success=usb_mouse_hid_report_aaa(3,p->buf, 1);//send to usb
                success=usb_hid_report(USB_EDP_MOUSE,3, p->buf, 1);
		 }

		 if(success==0)//suc
		 {
		 	my_fifo_pop(&fifo_km);//rptr++
		 }
	 }
}

/**
* @brief      This function is usb init
* @param[in]  buf - mouse  data  

* @return     none
*/

void app_usb_init(void)
{
	
	usb_init();
    /* enable data endpoint USB_EDP_MOUSE. */
    usbhw_set_eps_en(BIT(USB_EDP_MOUSE) |BIT(USB_EDP_KEYBOARD_IN) \
    |BIT(USB_EDP_OTA_IN)|BIT(USB_EDP_OTA_OUT)|BIT(USB_EDP_VENDOR_IN)|BIT(USB_EDP_VENDOR_OUT));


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

#if USB_OTA_ENABLE
    usb_ota_init();
#endif

}

u8  usb_device_status_last;
u8  need_enter_suspend_flag = 0;
u32 need_enter_suspend_tick = 0;

void usb_host_status_proc(void)
{
    static u8 current_status = 0xff;
    static u8 last_status = 0xff;
    static u32 status_change_tick;
    static u16 status_change_cnt;

    current_status = g_usb_device_status;

	if (last_status != current_status)
	{
		tlkapi_printf(APP_LOG_EN,"---1 usb_device_status=%d.\r\n", current_status);

		last_status = current_status;; //save current status

		status_change_tick = clock_time()|1; //mark status change tick

		if (current_status == USB_DEVICE_DISCONNECT)
		{
			status_change_cnt = 800;
		}
		else
		{
			status_change_cnt = 200;
		}

		if ((current_status == USB_DEVICE_SUSPEND) || (current_status == USB_DEVICE_DISCONNECT))
		{
			need_enter_suspend_tick = clock_time()|1; //mart enter sleep tick
		}
	}
	else if (status_change_tick && (clock_time_exceed(status_change_tick, status_change_cnt*1000)))
	{ //debounce status 200ms !!!
		status_change_tick = 0; //clear status change tick

		if (usb_device_status_last != current_status)
		{
			tlkapi_printf(APP_LOG_EN,"---2 usb_device_status=%d.\r\n", current_status);
			usb_device_status_last = current_status; //save current status

			/* current status is connect, last status is disconnect, maybe PC has reboot, if has normal key, notify to PC*/
	        if (usb_device_status_last == USB_DEVICE_CONFIGURED)
			{
				need_enter_suspend_flag = 0;//need_enter suspend flag 0
				need_enter_suspend_tick = 0;//need enter suspend tick 0
			}
			else if (usb_device_status_last == USB_DEVICE_SUSPEND) //sleep
			{
             tlkapi_printf(APP_LOG_EN,"USB_DEVICE_SUSPEND\n");
				need_enter_suspend_flag = 1;//need_enter suspend flag 1
				need_enter_suspend_tick = clock_time()|1;//update need enter suspend tick
			}
			else if (usb_device_status_last == USB_DEVICE_DISCONNECT) //unplug
			{
             tlkapi_printf(APP_LOG_EN,"USB_DEVICE_DISCONNECT\n");
				need_enter_suspend_flag = 1;//need enter_suspend_flag 1
				need_enter_suspend_tick = clock_time()|1;//update need enter suspend tick
			}

		}
	}
}

/**
 * @brief       This function proc usb suspend
 * @return      
 * @note        
 */
void usb_proc_suspend (void)
{
    u8 power_off_flag = 0;

	if(g_usb_device_status == USB_DEVICE_SUSPEND || g_usb_device_status == USB_DEVICE_DISCONNECT)//pwn en and host conn
	{
		power_off_flag = 1;
		tlkapi_printf(APP_LOG_EN, "enter usb suspend%d\r\n", g_usb_device_status);
	}

	if(power_off_flag)//if power off
	{
		if(tick_host_start_power_off)//tick power start
		{
			if(clock_time_exceed(tick_host_start_power_off, 1000000))//over 1s
			{
				tick_host_start_power_off=0;//reset pw off tick 0
				tick_resume_host = clock_time()+1000000*SYSTEM_TIMER_TICK_1US;//resume tick update
				allow_suspend=1;//allow supend 1
			}
			else
			{
				need_wake_up_host_flag=0;//need wake up host flag 0
			}
		}
		else if(need_wake_up_host_flag)//if en
		{
			if(tick_resume_host==0)//if resum tick 0
			{
				tick_resume_host=clock_time()|1;//update resume tick
			}
			if(clock_time_exceed(tick_resume_host, 200000))//over 200ms
			{
				tick_resume_host=0;//update resume tick 0
				allow_suspend = 0;//no allow suspend
			}
		}
		else if(allow_suspend)//allow
		{
            btn_set_wakeup_level_suspend(1);//btn gpio wk up en

            cpu_sleep_wakeup(SUSPEND_MODE, PM_WAKEUP_CORE | PM_WAKEUP_PAD, 0);//gpio wakeup

            usb_hardware_remote_wakeup();
			need_wake_up_host_flag = 1;//need wakeup_host flag en
		}
	}
	else
	{
		tick_host_start_power_off = clock_time()|1;
		allow_suspend = 0;
		need_wake_up_host_flag = 0;
		tick_resume_host = 0;
	}
}

void usb_main_loop(void)
{
    static u32 tick = 0;

    if(g_usb_config && clock_time_exceed(tick, 1000 * 6))   //Run once per millisecond
    {
        tick += 6 * SYSTEM_TIMER_TICK_1MS;
        //app_usb_mode_get_sensor();
        usb_proc_suspend();
    }
}
/**
 * @brief       This function ui usb mode
 * @return      
 * @note        
 */
_attribute_ram_code_ void ui_usb_loop()
{
	static u32 tick_usb_loop;
	u8 is_new_event=0;

	//u8 cnt=0;
	
	if(clock_time_exceed(tick_usb_loop, 8000))//8ms
	{
		tick_usb_loop = clock_time();//update tick
		
	    for (int i = 0; i < TOTAL_ROW; i++) {
	        gpio_set_up_down_res(row_pins[i],PM_PIN_PULLUP_10K);
	    }

 		is_new_event = get_data_report();//report data
 		for (int i = 0; i < TOTAL_ROW; i++) {
        gpio_set_up_down_res(row_pins[i],PM_PIN_PULLUP_1M);
    	}
	}
	
	if(is_new_event)//has new event
	{
		reset_idle_status();//reset idle params
	}

	idle_status_poll();//poll idle params
	
	usb_notify_data_proc_aaa();//notify data proc

}
_attribute_ram_code_ void usb_mode_loop()
{
	usb_handle_irq();//usb irq handle
	#if(CHARGE_CAN_USE_EN)
	if(usb_connect_ok)
	#endif
	{
	kb_led_out(host_keyboard_status);//kb led status deal
	ui_usb_loop();
	device_led_process();
	usb_update_loop();
	usb_host_status_proc();
	}
	//usb_proc_suspend();
}


#if USB_OTA_ENABLE

OUTPUT_DEV_INFO output_dev_info =
{
    0,//u32 bin_crc;
    0x01020304, //u32 fw version
};


extern my_fifo_t usb_to_pc_data;
MYFIFO_INIT(usb_to_pc_data, 64, 4);

static u32 notify_rsp_tick;
u32 blt_ota_start_tick;
u8 usb_start_flag = 0;
static u8 ota_success_flag = 0;


u8 ota_usb_in_data(u8 *data, u16 length)
{
    if (g_usb_device_status == USB_DEVICE_SUSPEND)
    {
        usb_hardware_remote_wakeup();
    }
    if(usbhw_is_ep_busy(USB_EDP_OTA_IN))
    {
        return 1;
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
	int count= 0;
	u32 tick = clock_time();

	p.report_id = USB_OTA_REPORT_ID;
	p.opcode = 0x02;
	p.length = 3;
	p.dat[0] = 0x06;
	p.dat[1] = 0xff;
	p.dat[2] = result;

    printf("-------usb ota result %d +++++++++\r\n", result);

    ret = ota_usb_in_data(&p.report_id,USB_OTA_LENGTH);

    while(!ret)
	{
		usb_handle_irq();
		if(clock_time_exceed(tick, 50000))
		{
			tick=clock_time();
			if(count==0)
			{
				ret=ota_usb_in_data(&p.report_id,USB_OTA_LENGTH);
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

	printf("---usb_ota_result = 0x%01x.\r\n", result);
    sleep_ms(300);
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


void app_usb_enter_ota_mode(void)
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
		app_usb_enter_ota_mode();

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
			u32 temp_ota_program_offset;
			temp_ota_program_offset = ota_program_offset;

			if(!ota_program_offset) ////zero, firmware is stored at flash 0x40000.
			{
				ota_program_offset = ota_program_bootAddr; ///NOTE: this flash offset need to set according to OTA offset
			}
			else ////note zero, firmware is stored at flash 0x00000.
			{
				ota_program_offset = 0x00000;
			}

			u32 flag = 0;
			u8 ret = flash_fw_check(0xffffffff); 
			ota_program_offset = temp_ota_program_offset;

			if(ret==0)
			{
				extern u32 fw_crc_init;
				printf("---fw_crc_init=0x%04x\r\n",fw_crc_init);
				printf("---usb ota success,erase Firmware\r\n");
                //(ota_program_offset ? 0 : ota_program_bootAddr)
                flash_write_page((ota_program_offset ? 0 : ota_program_bootAddr) + 0x20, 4, (u8 *)&flag);
                //flash_write_page(USER_FW_ADDR + 0x20, 4, (u8 *)&flag);	//Invalid flag
                ota_success_flag = 1;
                usb_ota_resut(OTA_SUCCESS);
			}
			else
			{
				printf("---usb ota fail,erase OTA\r\n");
				printf("-erase %x\r\n", ota_program_offset);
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
	if ((p->report_id == USB_OTA_REPORT_ID) && (length == USB_OTA_LENGTH))
	{ //if received USB data is OTA data
		if ((p->opcode == 0x01) && (p->length == 0))
		{ //PC get firmware version,
			p->length = 8;
			memcpy(&p->dat[0], (u8 *)&output_dev_info.fw_version, 4);
			memcpy(&p->dat[4], (u8 *)&output_dev_info.bin_crc, 4);
		}
		else if (p->opcode == 0x02 && ota_success_flag == 0)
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
			if (p->report_id == USB_OTA_REPORT_ID)
			{	//notify fail, mark time and push ACK data to fifo, wait for next notify, until notify success or OTA timeout fail
				notify_rsp_tick = clock_time()|1;
				my_fifo_push(&usb_to_pc_data, &p->report_id, length);
			}

			return 0;
		}
	}


    return 1;
}

#endif

void hid_ota_out_report_handle(u8 *data, u16 length)
{
	u8 report_id;

    tlkapi_send_string_data(APP_LOG_EN, "length = %d\r\n", &length, 2);

    report_id = data[0];

#if USB_OTA_ENABLE
	if(report_id == USB_OTA_REPORT_ID && length == USB_OTA_LENGTH)
	{
		usb_data_t *p = (usb_data_t *)&data[0];
        if (p->opcode == APP_DATA_TYPE_GET_VERSION || p->opcode == APP_DATA_TYPE_USB_OTA) {
            usb_data_handle(p, length);
        }
	}
#endif
}

void hid_vendor_out_report_handle(u8 *data, u16 length)
{

    tlkapi_send_string_data(APP_LOG_EN, "length = %d\r\n", &length, 2);
}


u8 vendor_usb_in_data(u8 *data, u16 length)
{
    if (g_usb_device_status == USB_DEVICE_SUSPEND)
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


