#include "app_ui.h"


u8  usb_device_status_last;
u8  need_enter_suspend_flag = 0;
u32 need_enter_suspend_tick = 0;

void usb_host_status_proc(void)
{
    static u8 current_status = 0xff;
    static u8 last_status = 0xff;
    static u32 status_change_tick;
    static u16 status_change_cnt;

    current_status = usb_device_status_update();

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
#if(0)
    if ((usb_device_status_last == USB_DEVICE_SUSPEND)&&clock_time_exceed(need_enter_suspend_tick, 140*1000))
    {
#if WHEEL_FUN_ENABLE//wheel en
            wheel_set_wakeup_level_suspend(1);//wheel wk up en
#endif
#if BUTTON_FUN_ENABLE//btn 
            btn_set_wakeup_level_suspend(1);//btn gpio wk up en
#endif
#if SENSOR_FUN_ENABLE//sensor en
            sensor_set_wakeup_level_suspend(1);//sensor gpio wkup en
#endif
        tlkapi_printf(APP_LOG_EN,"usb suspend\r\n");
        cpu_sleep_wakeup(SUSPEND_MODE, PM_WAKEUP_CORE | PM_WAKEUP_PAD, 0);//gpio wakeup
        tlkapi_printf(APP_LOG_EN,"usb exit suspend\r\n");
    }
#endif
}


void usb_main_loop(void)
{
    static u32 tick = 0;

    if(g_usb_config && clock_time_exceed(tick, 1000 * ms_param_save.report_rate_index))   //Run once per millisecond
    {
        tick += ms_param_save.report_rate_index * SYSTEM_TIMER_TICK_1MS;
        app_usb_mode_get_sensor();
        //usb_host_status_proc();
    }
	if(vbus_status)
	{
		usb_host_status_proc();
	}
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
u8 ui_ota_is_working = 0;
static u8 ota_success_flag = 0;


u8 ota_usb_in_data(u8 *data, u16 length)
{
	if (g_usb_device_status != USB_DEVICE_CONFIGURED)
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
	if (g_usb_device_status != USB_DEVICE_CONFIGURED)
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


