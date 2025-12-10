#include "app_ui.h"

u32 flash_sector_mouse_param;
int idx_mouse_param;
mouse_param_t ms_param_save;
unsigned char time_flag=0;

u8 mac_public[6];
u8 mac_random_static[6];
u32 tick_status;
u8 deep_flag = POWER_ON_ANA;
u8 pair_flag=0;
volatile int has_new_mouse_data = 0;
u8 fun_mode=0;
u8 key_value=0;
int auto_draw_flag=0;
int send_method=0;
int sim_data_count=0;
volatile unsigned int  tx_success_count=0;
volatile int test_one_data_flag=0;
mouse_data_t  ms_data __attribute__ ((aligned (4)));
u32 idle_tick = 0;
u32  idle_count;
u8 last_vbus_status = 0;
u8 vbus_status = 0;
volatile u8 sensor_is_ok = 0;
u8 need_save_ms_para_flag =0;
u32 wheel_start_tick = 0;
u8 mode_pin_last_level = 0;
u8 active_disconnect_reason = 0;

#define MAX_SAVE_FLASH_LENGTH       256
#define SAVE_SUCCESS                0
#define SAVE_FAILED                 -1


/**
 * @brief       This function write data to flash
 * @param[in]   addr	- flash addr
 * @param[in]   buf	- data buff
 * @param[in]   len	- data len
 * @return      
 * @note        
 */
void flash_write_page_user(unsigned long addr, int len, unsigned char *buf)
{

    u16 write_cnt = len / 8; //write cnt
    u8 last_write_len = len % 8;//last write len

    for(int i = 0; i < write_cnt; i++) { //loop write
        flash_write_page((addr + 8 * i), 8, (buf + 8 * i));//write 8 bytes every time
        sleep_us(20);//sleep 20 us
    }

    if (last_write_len > 0)//has other data
        flash_write_page((addr + 8 * write_cnt), last_write_len, (buf + 8 * write_cnt));//write data
}

/**
 * @brief       This function save data to flash
 * @param[in]   addr	- the flash addr
 * @param[in]   buf	- the buff of data need save
 * @param[in]   len	- data len
 * @param[in]   offset	- the pointer offset to flash addr
 * @return      
 * @note        
 */
int save_data_to_flash(unsigned long addr, int len, unsigned char *buf, int *offset)
{
    u8 tmp_buf[len];//tem buf
    int tmp_offset = 0;//tmp offset

    if (*offset > (4096 - 2 * len))//offset too larger
        flash_erase_sector(addr);//erase sector
    else
        tmp_offset = *offset + len;//update tmp_offset

    for (u8 i = 0; i < 2; i++) {//2 times
        flash_write_page_user(addr + tmp_offset, len, buf);//write buf to addr
        flash_read_page(addr + tmp_offset, len, tmp_buf);//read from addr
        if (memcmp(tmp_buf, buf, len) == 0) { //cmp
            *offset = tmp_offset;//update offset
             return SAVE_SUCCESS;//save suc
        } else {
            flash_erase_sector(addr);//erase sector
            tmp_offset = 0;//tmp_offset 0
        }
    }
    return SAVE_FAILED;
}


/**
 * @brief       This function save dev info to flash
 * @return      
 * @note        
 */
void save_dev_info_flash(void)
{
    save_data_to_flash(flash_sector_2p4_inf, SAVE_MAX_IN_FLASH, (u8 *)&flash_dev_info.dongle_id, &dev_info_idx);//save data to flash
}

/**
 * @brief   read flash information
 * @param[in]   s_addr    - the base address of flash.
 * @param[in]   len     - the length(in byte, must be above 0) of content needs to read out from the page.
 * @param[out]  d_addr     - the start address of the buffer(ram address). 
 * @return  The offset address of the last data
 */

int flash_info_load(u32 s_addr, u8 *d_addr,  int len)
{
    int idx;
    u32 buf;
    for (idx = 0; idx < (4096 - len); idx += len)
    {
        flash_read_page((u32)(s_addr + idx), 4, (u8 *)(&buf));
        if (buf == 0xffffffff)
        {
            break;
        }
    }
    idx -= len;
    if (idx < 0) 		// no binding
    {
        return idx;
    }
    flash_read_page((u32)(s_addr + idx), len, d_addr);

    if (idx > 3000) 			//3k, erase flash
    {
        flash_erase_sector((u32)s_addr);

       // sleep_us(10);

        flash_write_page((u32)s_addr, len, d_addr);
        idx = 0;
    }
    return idx;
}

/**
* @brief       When there is a mouse action, this function is called to reset the idle count 
* @param[in]   none
* @return      none
*/

_attribute_ram_code_ void reset_idle_status(void)
{
    idle_count = 0;
    loop_cnt = 0;
    idle_tick = clock_time();
}
/**
* @brief       Calculate the time when the mouse is inactive
* @param[in]   none
* @return      none
*/
_attribute_ram_code_ void idle_status_poll(void)
{
    u32 n;
    n = ((u32)(clock_time() - idle_tick)) / SYSTEM_TIMER_TICK_1S;

    idle_tick += n * SYSTEM_TIMER_TICK_1S;

    idle_count += n;
}
/**
* @brief       This is the hardware initialization function for the scroll wheel 
* @param[in]   none
* @return      none
*/

void wheel_hw_init()
{
#if WHEEL_FUN_ENABLE
	//qdec_clk_en();
	  reg_clk_en3|=FLD_CLK3_QDEC_EN;
    	qdec_reset();
	
    qdec_set_mode(DOUBLE_ACCURACY_MODE);
    qdec_set_pin(QDEC_CHN_PB6,QDEC_CHN_PB7);

    qdec_set_debouncing(1);   //set debouncing
#endif
}
/**
* @brief       wheel module starts working
* @param[in]   none
* @return      none
*/

void wheel_start(void)
{
#if WHEEL_FUN_ENABLE
	
    //before reading the hardware counting value,write 1 to reg_qdec_load.
    reg_qdec_load |= FLD_QDEC_COUNT0_RELOAD;
	wheel_start_tick=clock_time();
    // Wait for the count0_reload register to change from 1 to 0 before reading the value, otherwise it will read the old value
    //while(FLD_QDEC_COUNT0_RELOAD == (reg_qdec_load & FLD_QDEC_COUNT0_RELOAD)){}
   // return reg_qdec_count0;
#endif
}
/**
* @brief      get data from the scrolling wheel
* @param[in]   none
* @return      wheel count
*/

_attribute_ram_code_  s8 wheel_get_value(void)
{
#if WHEEL_FUN_ENABLE
	// Wait for the count0_reload register to change from 1 to 0 before reading the value, otherwise it will read the old value
	 while(FLD_QDEC_COUNT0_RELOAD == (reg_qdec_load & FLD_QDEC_COUNT0_RELOAD))
    {
#if (MODULE_WATCHDOG_ENABLE)
		wd_clear(); //clear watch dog
#endif
        if(clock_time_exceed(wheel_start_tick, 260))	////4 cylce is enough: 4*1/32k = 1/8 ms
        {
           qdec_reset();
		   
            return 0;
        }
    }
	 static signed char accumulate_wheel_cnt;
	 signed char wheel_cnt=reg_qdec_count0;
	 wheel_cnt += accumulate_wheel_cnt;
	 if (wheel_cnt & 1) 
    {
        accumulate_wheel_cnt = wheel_cnt > 0 ? 1 : -1;
    }
    else  
    {
        accumulate_wheel_cnt = 0;
    }
	
    wheel_cnt = (wheel_cnt / 2);
	 return  wheel_cnt;
#else
    return 0;
#endif
}
gspi_pin_config_t gspi_pin_config = {
    .spi_csn_pin        = 0,
    .spi_clk_pin        = GPIO_FC_PA0,
    .spi_mosi_io0_pin   = GPIO_FC_PB1,
    .spi_miso_io1_pin   = GPIO_FC_PB0,//3line mode is required, otherwise it is NONE_PIN.
    .spi_io2_pin        = 0,//quad  mode is required, otherwise it is NONE_PIN.
    .spi_io3_pin        = 0,//quad  mode is required, otherwise it is NONE_PIN.
};
	
#define  SPI_CLK   6000000	

/**
* @brief      sensor spi initialization
* @param[in]   none
* @return      none
*/

void sensor_hw_gspi_init(void)
{
	spi_master_init(GSPI_MODULE, sys_clk.pll_clk * 1000000/SPI_CLK, SPI_MODE0);
	gspi_set_pin(&gspi_pin_config);
	 //spi_master_config_plus(GSPI_MODULE, &spi_b91m_slave_protocol_config);
	spi_master_config(GSPI_MODULE, SPI_NORMAL);
}
/**
 * @brief      Summary of all hardware initialization for the mouse
 * @param[in]   deepRetWakeUp  : 0 power on , 1；wake up from deep retention
 * @return      none
 */

void hw_init(int deepRetWakeUp)
{
	if(gpio_read(PIN_MODE_DET) == 0) {
		fun_mode = RF_1M_BLE_MODE;
		mode_pin_last_level = 0;

	} else {
		fun_mode = RF_2M_2P4G_MODE;
		mode_pin_last_level=1;
	}

    tlkapi_printf(APP_LOG_EN, "init mode %s\r\n", fun_mode?"RF_2M_2P4G_MODE":"RF_1M_BLE_MODE");

#if D24G_OTA_ENABLE
	if(deep_flag == POWER_ON_ANA && gpio_read(LEFT_BTN_PIN) == 0 && gpio_read(RIGHT_BTN_PIN) == 0) {
        d24g_ota_status = 1;    //Enter 2.4g ota mode
        tlkapi_printf(APP_LOG_EN, "Enter 2.4g ota mode\r\n");
        printf("ota_data_t %d\r\n", sizeof(ota_data_t));
    }
#endif
	
	
    led_hw_init();

#if RF_GPIO_DEBUG_ENABLE
	gpio_function_en(RF_MTX_PIN);
	gpio_output_en(RF_MTX_PIN);
	gpio_input_dis(RF_MTX_PIN);

	gpio_function_en(RF_MRX_PIN);
	gpio_output_en(RF_MRX_PIN);
	gpio_input_dis(RF_MRX_PIN);

	gpio_function_en(RF_MRX_CRC_ERROR_PIN);
	gpio_output_en(RF_MRX_CRC_ERROR_PIN);
	gpio_input_dis(RF_MRX_CRC_ERROR_PIN);

	gpio_function_en(RF_MRX_TIMEOUT_PIN);
	gpio_output_en(RF_MRX_TIMEOUT_PIN);
	gpio_input_dis(RF_MRX_TIMEOUT_PIN);

	gpio_function_en(RF_M_CHANNEL_CHANGE_PIN);
	gpio_output_en(RF_M_CHANNEL_CHANGE_PIN);
	gpio_input_dis(RF_M_CHANNEL_CHANGE_PIN);

	gpio_function_en(MOUSE_IN_TIME_DEBUG_PIN);
	gpio_output_en(MOUSE_IN_TIME_DEBUG_PIN);
	gpio_input_dis(MOUSE_IN_TIME_DEBUG_PIN);
#endif

    wheel_hw_init();

    sensor_hw_gspi_init();

#if SENSOR_FUN_ENABLE
	sensor_is_ok = OPTSensor_Init();
#endif
    tlkapi_printf(APP_LOG_EN, "sensor=%d\r\n",sensor_is_ok);
}

/**
 * @brief      button key scan
 * @param[in]   none 
 * @return      scanning results
 */

_attribute_ram_code_ int key_scan(void)
{
    static u8 debounce = 0;
    u8 now_value = 0;
    static  u8 last_value=0;

	if(gpio_get_level(LEFT_BTN_PIN)==0)
	{
		now_value|= MS_BTN_LEFT;
	}
	if(gpio_get_level(RIGHT_BTN_PIN)==0)
	{
		now_value|= MS_BTN_RIGHT;
	}

	if(gpio_get_level(MIDDLE_BTN_PIN)==0)
	{
		now_value|= MS_BTN_MIDDLE;
	}
	if(gpio_get_level(FB_BTN_PIN)==0)
	{
		now_value|= MS_BTN_K4;
	}
	if(gpio_get_level(BB_BTN_PIN)==0)
	{
		now_value|= MS_BTN_K5;
	}
	if(gpio_get_level(DPI_BTN_PIN)==0)
	{
		now_value|=0x20;
	}
	if(gpio_get_level(RP_BTN_PIN)==0)
	{
		now_value|= MS_BTN_BLE_SWITCH;
	}

	if (last_value != now_value)	// new press and new rel is report
    {
        reset_idle_status();
        debounce = 1;
        last_value = now_value;
    }
    if(debounce)
    {
        debounce++;
        if(debounce == 3)
        {
            key_value = now_value;
            debounce = 0;
            return 1;
        }
    }
	return 0;
}
void pp_timer0_init(void)
{
	plic_interrupt_enable(IRQ_TIMER0);
	
	timer_set_init_tick(TIMER0,0);
	//timer_set_cap_tick(TIMER0,500*sys_clk.pclk*1000); //500ms
	timer_set_cap_tick(TIMER0,ms_param_save.report_rate_index*1000*sys_clk.pclk); //125us

	timer_set_mode(TIMER0, TIMER_MODE_SYSCLK);

	timer_set_irq_mask(FLD_TMR0_MODE_IRQ);

	timer_start(TIMER0);
}
/**
 * @brief   time0 interrupt  for 2.4g   stack
 * @param[in]   none
 * @return  none
 */

_attribute_ram_code_sec_ void pp_timer0_irq_handler(void)
{
	if(timer_get_irq_status(FLD_TMR0_MODE_IRQ))
	{
		timer_clr_irq_status(FLD_TMR0_MODE_IRQ);//clear irq status
		time_flag=1;

	}
}

u8 now_mouse_btn = 0;
 /**
  * @brief		change sensor report rate  and  save the value to flash 
  * @param[in]	 none 
  * @return 	 one
  */

 _attribute_ram_code_sec_ void change_report_rate(void)
 {
    if(ms_param_save.report_rate_index == 8){
        ms_param_save.report_rate_index = 4;
    }
    else if(ms_param_save.report_rate_index == 4){
        ms_param_save.report_rate_index = 2;
    }
    else if(ms_param_save.report_rate_index == 2){
        ms_param_save.report_rate_index = 1;
    }
    else{
        ms_param_save.report_rate_index = 8;
    }
    tlkapi_send_string_data(APP_LOG_EN, "change report rate:", &ms_param_save.report_rate_index, 1);
	if(fun_mode == WIRED_USB_MODE){
		save_data_to_flash(flash_sector_mouse_param, sizeof(mouse_param_t),(u8 *)&ms_param_save.cpi_index, &idx_mouse_param);
	}
	else
	{
		need_save_ms_para_flag =1;
	}
    /*During the writing of Flash, there will be interrupt operations. 
    * To prevent the loss of 2.4G RF RX interrupts due to disabling interrupts, 
    * which could cause the rf_state machine to stop running.
    */
   // rf_state = RF_IDLE_STATUS;
	if(ms_param_save.report_rate_index<4)
	{
		pp_timer0_init();
		time_flag =1;
	}
}


/**
* @brief	   Mouse button processing function 
* @param[in]	none 
* @return		one
*/
void ble_multi_device_change(void)
{

}


/**
* @brief	   Mouse button processing function 
* @param[in]	none 
* @return		one
*/

_attribute_ram_code_sec_ void m_key_handle(void)
{
    static u8 last_key_value = 0;

	if(key_scan())
	{

        if (key_value == 0 && last_key_value == MS_BTN_BLE_SWITCH) {
            //btn release
            tlkapi_send_string_data(APP_LOG_EN, "MS_BTN_BLE_SWITCH", 0, 0);
            flash_dev_info.mast_id++;
            if (flash_dev_info.mast_id > 3) {
                flash_dev_info.mast_id = 0;
            }

            if (connect_complete) {
                active_disconnect_reason = MUTI_DEVICE_REBOOT_ANA;
            }
            else
            {
                clear_pair_flag();
                save_dev_info_flash();
                user_reboot(MUTI_DEVICE_REBOOT_ANA);
            }
        }

        last_key_value = key_value;

        now_mouse_btn = key_value&0x07;
		if(now_mouse_btn!= ms_data.btn)
		{
			ms_data.btn = now_mouse_btn;
			has_new_mouse_data|=0x01;
		}

		switch (key_value)
		{
			case  MS_BTN_K4:
				auto_draw_flag^=0x01;
				sim_data_count=0;
				send_method=1;
				break;
			 case MS_BTN_DPI:
			 	#if SENSOR_FUN_ENABLE
				if((device_status == STATE_NORMAL)||conn_dev_list[ACL_CENTRAL_MAX_NUM].conn_state||g_usb_config)
				{
			 		BM_SET(has_sensor_other_op, SENSOR_OP_SET_CPI);
				}
				#endif
			 	break;
			case  MS_BTN_K5:
				change_report_rate();
				break;
			case  MS_BTN_BLE_SWITCH:

				break;
			default:
				break;
			
		}
	}
}
#if(NOT_SUPPORT_CHARGE_USE ==0)
void vbus_check(void)
{
	static  u8 last_vbus_status = 0;
	static u8 last_usb_config = 0;

	vbus_status = 1;
	if(gpio_read(PIN_5V_DET)==0)
	{
		vbus_status = 0;
		app_bat_check_handle();
        gpio_set_level(USB_LED, LED_OFF_HW);
	}
	if(last_vbus_status != vbus_status)
	{
		last_vbus_status = vbus_status;
		reset_idle_status();
		tick_status=clock_time()|1;
		if(vbus_status==0)
		{
			g_usb_config = 0;
			g_usb_device_status = USB_DEVICE_DISCONNECT;
			//reg_usb_mdev &= ~(BIT(7));
			//g_usb_device_status =0;
		}
		else
		{
            #if (BATT_CHECK_ENABLE)
			lowBattDet_tick = clock_time() + 10 * SYSTEM_TIMER_TICK_1S;
            #endif
			low_battery_cnt = 0;
			low_battery_flag = 0;
			analog_write_reg8(USED_DEEP_ANA_REG, analog_read_reg8(USED_DEEP_ANA_REG) & (~LOW_BATT_FLG));
			app_usb_init();
            gpio_set_level(USB_LED, LED_ON_HW);
		}

		reset_idle_status();
	}
	
	if(last_usb_config != g_usb_config)
	{
		reset_idle_status();
		last_usb_config = g_usb_config;
	}
}
#else
/**
* @brief	   USB vbus check and  related processing
* @param[in]	none 
* @return		one
*/

_attribute_ram_code_ void vbus_check(void)
{
	//static  u8 last_vbus_status = 0;
	static u8 last_usb_config = 0;

	//vbus_status = 1;
	if(gpio_read(PIN_5V_DET)==0)
	{
		//tlkapi_printf(APP_LOG_EN, "enter sleep=%0d\r\n",reason);
		vbus_status = 0;
		g_usb_config = 0;
		app_bat_check_handle();
        gpio_set_level(USB_LED, LED_OFF_HW);
	}
	else
	{
		vbus_status = 1;
	}
	if(last_vbus_status != vbus_status)
	{
		last_vbus_status = vbus_status;
		reset_idle_status();
		tick_status=clock_time()|1;
		if(vbus_status==0)
		{
			g_usb_config = 0;
			g_usb_device_status = USB_DEVICE_DISCONNECT;
			if(gpio_read(PIN_MODE_DET) == 0) {
			fun_mode = RF_1M_BLE_MODE;
			mode_pin_last_level = 0;
			} else {
			fun_mode = RF_2M_2P4G_MODE;
			mode_pin_last_level=1;
			}
			//start_reboot();
		}
		else
		{
            #if (BATT_CHECK_ENABLE)
			lowBattDet_tick = clock_time() + 10 * SYSTEM_TIMER_TICK_1S;
            #endif
			low_battery_cnt = 0;
			low_battery_flag = 0;
			analog_write_reg8(USED_DEEP_ANA_REG, analog_read_reg8(USED_DEEP_ANA_REG) & (~LOW_BATT_FLG));
			fun_mode =WIRED_USB_MODE;
			app_usb_init();
            gpio_set_level(USB_LED, LED_ON_HW);
		}
		tlkapi_printf(APP_LOG_EN, "vbus status =%0d\r\n",vbus_status);
		reset_idle_status();
		start_reboot();
	}
	
	if(last_usb_config != g_usb_config)
	{
		reset_idle_status();
		last_usb_config = g_usb_config;
	}
}
#endif
/**
* @brief	   get sensor  data 
* @param[in]	none 
* @return		one
*/

_attribute_ram_code_sec_ void app_pp_get_sensor_data(void)
{
#if SENSOR_FUN_ENABLE
	s16 x = 0;
	s16 y = 0;

	if(sensor_is_ok)
	{
		OPTSensor_motion_report(&x, &y);
	}
#else
	s16 x = 0;
	s16 y = 0;

#endif

    if(auto_draw_flag)
    {
		Draw_a_square_test(&x, &y);
    }
	if((x!= 0)||(y!= 0))
	{
		ms_data.x = x;
		ms_data.y = y;
		has_new_mouse_data |= 0x02;
		#if TEST_SENSOR_PRINT_ENABLE
		sensor_cnt++;
		#endif
	}
//#endif
}



/**
 * @brief	   Common UI initialization functions for BLE .2.4G ,USB
 * @param[in]	0: power on   1:wake up  from deep retention 
 * @return		one
 */


void public_ui_init(int deepRetWakeUp)
{
	if(deepRetWakeUp==0)
	{
#if 1
		//////////////////////////// basic hardware Initialization	Begin //////////////////////////////////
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
    #endif

			blc_readFlashSize_autoConfigCustomFlashSector();
            blc_ota_setFirmwareSizeAndBootAddress(200, MULTI_BOOT_ADDR_0x40000);

            flash_sector_app_smp = flash_sector_2p4_inf - 4096;//4k
            flash_sector_mouse_param = flash_sector_app_smp - 4096;
            /* attention that this function must be called after "blc readFlashSize_autoConfigCustomFlashSector" !!!*/
            blc_app_loadCustomizedParameters_normal();

#if (APP_FLASH_PROTECTION_ENABLE)
            app_flash_protection_operation(FLASH_OP_EVT_APP_INITIALIZATION, 0, 0);
            blc_appRegisterStackFlashOperationCallback(app_flash_protection_operation); //register flash operation callback for stack
#endif

		//////////////////////////// basic hardware Initialization	End /////////////////////////////////
#endif
		
		blc_initMacAddress(flash_sector_mac_address, mac_public, mac_random_static);
	}

	reset_idle_status();

	hw_init(deepRetWakeUp);
	if(!sensor_is_ok)
	{
	   auto_draw_flag=1;
	}

	idx_mouse_param = flash_info_load(flash_sector_mouse_param, (u8 *)&ms_param_save.cpi_index, sizeof(mouse_param_t));
	if(idx_mouse_param<0)
	{
		ms_param_save.cpi_index=1;
		//ms_param_save.report_rate_index=2;
		ms_param_save.report_rate_index=1;
	}
	
	
	#if SENSOR_FUN_ENABLE
	BM_SET(has_sensor_other_op, SENSOR_OP_SET_CPI);
	#endif
	#if 0//RF_GPIO_DEBUG_ENABLE
	app_uart_init();
	#endif
}

/**
 * @brief       This function write data to ana
 * @param[in]   buf	- 1 byte data
 * @return      
 * @note        
 */
_attribute_ram_code_ void write_deep_ana(u8 buf)
{
    deep_flag = buf;
    analog_write(USED_DEEP_ANA_REG, buf);
}

/**
* @brief	   device enter deep sleep
* @param[in]	reason - Reason for entering sleep
* @return		one
*/

_attribute_ram_code_ void app_enter_sleep(u8 reason)
{
	u8 cnt=0;
	tlkapi_printf(APP_LOG_EN, "enter sleep=%0d\r\n",reason);
#if SENSOR_FUN_ENABLE
	sensor_Shutdown();
#endif

    write_deep_ana(reason);

    if(vbus_status==1)
    {
        pm_set_gpio_wakeup (PIN_5V_DET, 0, 1);
    }
	else
	{
		pm_set_gpio_wakeup (PIN_5V_DET, 1, 1);
	}


#if WHEEL_FUN_ENABLE //wheel fun en
        wheel_set_wakeup_level_suspend(1);//wheel wake up
#endif

#if BUTTON_FUN_ENABLE //btn fun en
        btn_set_wakeup_level_suspend(1);//btn wake up
#endif //

#if SENSOR_FUN_ENABLE //sensor en
        sensor_set_wakeup_level_suspend(1);//sensor wake up
#endif

	sleep_ms(100);

	cpu_sleep_wakeup(DEEPSLEEP_MODE, PM_WAKEUP_PAD, 0);  //deepsleep

}

/**
 * @brief       This function set wheel gpios as wake up gpios
 * @return      
 * @note        
 */
_attribute_ram_code_ void wheel_set_wakeup_level_suspend(u8 enable)
{
    if (gpio_read(PIN_WHEEL_1))//read 1
    {

        cpu_set_gpio_wakeup(PIN_WHEEL_1, 0, enable);//low wake up
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_1, 1, enable);//high wake up
    }

    if (gpio_read(PIN_WHEEL_2))// read 1
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_2, 0, enable);//low wake up
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_WHEEL_2, 1, enable);//high wake up
    }
}


_attribute_data_retention_ 	u32 btn_pins[BTN_NUM] = BTN_MATRIX;

/**
 * @brief       This function set btn gpio wake up
 * @param[in]   enable	- en
 * @return      
 * @note        
 */
_attribute_ram_code_ void btn_set_wakeup_level_suspend(u8 enable)
{
    for (u8 i = 0; i < BTN_NUM; i++) //for evr btn
    {
        if (gpio_read(btn_pins[i]))//if btn 1
        {
            cpu_set_gpio_wakeup(btn_pins[i], 0, enable); //low wakeup suspend

        }
        else
        {
            cpu_set_gpio_wakeup(btn_pins[i], 1, enable);//high wakeup suspend
        }
    }
}

/**
 * @brief       This function set sensor motion gpio as wakeup gpio
 * @param[in]   enable	- 
 * @return      
 * @note        
 */
_attribute_ram_code_ void sensor_set_wakeup_level_suspend(u8 enable)
{
    if (gpio_read(PIN_SIF_MOTION))
    {
        cpu_set_gpio_wakeup(PIN_SIF_MOTION, 0, enable); //low wakeup suspend
    }
    else
    {
        cpu_set_gpio_wakeup(PIN_SIF_MOTION, 1, enable);//high wakeup suspend
    }
}


/**
 * @brief      This function serves to return report to host
 * @param[in]  end_point - usb endpoint 
 * @param[in]  report_id - usb report ID
 * @param[in]  *data - report data
 * @param[in]  cnt - data length
 * @return     0 success   1 fail
 */

_attribute_ram_code_ int usb_hid_report(u8 end_point,unsigned char report_id, unsigned char *data, int cnt)
{
	if (g_usb_device_status != USB_DEVICE_CONFIGURED)
    {
        usb_hardware_remote_wakeup();
		return 0;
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
 * @brief      This function serves to return report to host
 * @param[in]  buf - mouse  data  

 * @return     0 success   1 fail
 */

_attribute_ram_code_ int usb_mouse_report_to_usb(u8 *buf)
{
	if(usb_mouse_report_proto==0)
	{
		u8 tmp[3]={0,0,0};
		tmp[0]=buf[0];
		tmp[1]=buf[1];
		tmp[2]=buf[3];
		
		return usb_hid_report(USB_EDP_MOUSE,0,tmp, 3);
	}
	else
	{
		return usb_hid_report(USB_EDP_MOUSE,1,buf, 7);
	}
}
/**
* @brief      This function is usb init
* @param[in]  buf - mouse  data  

* @return     none
*/

_attribute_ram_code_ void app_usb_init(void)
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

/**
 * @brief      get mouse sensor data  in usb mode 
 * @param[in]  none

 * @return     none
 */

_attribute_ram_code_sec_ void app_usb_mode_get_sensor(void)//1ms
{

	#if SENSOR_FUN_ENABLE
		s16 x=0;
		s16 y=0;
		if(sensor_is_ok)
		{
			OPTSensor_motion_report(&x,&y);
		}
	    if(auto_draw_flag)
	    {
			Draw_a_square_test(&x,&y);
	    }
		if((x!=0)||(y!=0))
		{
			ms_data.x=x;
			ms_data.y=y;
			has_new_mouse_data|=0x02;
			#if TEST_SENSOR_PRINT_ENABLE
			sensor_cnt++;
			#endif
		}
#endif
}
/**
 * @brief      main loop  in usb mode
 
 * @param[in] none

 * @return     none
 */

void app_usb_loop(void)
{
	if((vbus_status))
	{
		usb_handle_irq();
		if(g_usb_config)
		{
#if USB_OTA_ENABLE
            usb_update_loop();
#endif
			if(has_new_mouse_data)
			{
				reset_idle_status();

                my_fifo_push(&fifo_km, (u8*)&ms_data.btn, 7);
				has_new_mouse_data = 0;
				ms_data.x = 0;
				ms_data.y = 0;
				ms_data.z_wheel = 0;
			}

			u8 *p = my_fifo_get(&fifo_km);
			if(p)
			{
				int ret = usb_mouse_report_to_usb(p);
				if(ret == 0)
				{
                    my_fifo_pop(&fifo_km);
				}
			}
		}
	}
}

/**
 * @brief      get mouse sensor data  in ble mode 
 * @param[in]  none  

 * @return     none
 */

_attribute_ram_code_ void app_ble_get_sensor_data(void)
{
#if SENSOR_FUN_ENABLE
		//m_key_handle();
		s16 x=0;
		s16 y=0;
		if(sensor_is_ok)
		{
			OPTSensor_motion_report(&x,&y);
		}
	    if(auto_draw_flag)
	    {
			Draw_a_square_test(&x,&y);
	    }
		if((x!=0)||(y!=0))
		{
			ms_data.x=x;
			ms_data.y=y;
			has_new_mouse_data|=0x02;
			#if TEST_SENSOR_PRINT_ENABLE
			sensor_cnt++;
			#endif
		}
#endif
}


/**
 * @brief      BLE and 2.4g mode switch detection
 * @param[in]  none  

 * @return     none
 */

_attribute_ram_code_ void check_mode_switch(void)
{
	static u8 debounce=0;
	u8 now_level=0;
	if(gpio_read(PIN_MODE_DET)==0)
	{
		now_level = 0;
	}
	else
	{
		now_level = 1;
	}
	if(mode_pin_last_level != now_level)
	{
		debounce=1;
		mode_pin_last_level = now_level;
	}
	else  if(debounce)
    {
        debounce++;
        if(debounce == 3)
        {
            debounce = 0;
            start_reboot();
        }
    }
}
#if(NOT_SUPPORT_CHARGE_USE==0)
/**
* @brief      Three modes of common UI
* @param[in]  none  

* @return     none
*/

_attribute_ram_code_ void app_public_main_loop(void)
{
    static int t10ms_cnt = 0;
    int read_wheel_flag = 0;
    static u32 tick;

    app_usb_loop();
    usb_main_loop();

	if(clock_time_exceed(tick, 1000))   //Run once per millisecond
	{
		tick += 1000 * SYSTEM_TIMER_TICK_1US;
	}
	else
	{
		return;
	}

	t10ms_cnt++;
	if(t10ms_cnt > 10)
	{
		t10ms_cnt = 0;
		read_wheel_flag = 1;
		wheel_start();

		vbus_check();

	#if SENSOR_FUN_ENABLE
        sensor_loop();
	#endif
		idle_status_poll();
		check_mode_switch();
	}

	m_key_handle();

	if(read_wheel_flag)
	{
		s8 wheel_value = wheel_get_value();
		if(wheel_value!=0)
		{
			ms_data.z_wheel += wheel_value;
			has_new_mouse_data|= 0x04;
		}
	}
}
#else
_attribute_ram_code_ void app_public_main_loop(void)
{
    static int t10ms_cnt = 0;
    int read_wheel_flag = 0;
    static u32 tick;

//    app_usb_loop();
//    usb_main_loop();

	//t10ms_cnt++;
	//if(t10ms_cnt > 10)
	{
		t10ms_cnt = 0;
		read_wheel_flag = 1;
		wheel_start();

		//vbus_check();

	#if SENSOR_FUN_ENABLE
        sensor_loop();
	#endif
		idle_status_poll();
		if(fun_mode!=WIRED_USB_MODE)
		{
			check_mode_switch();
		}
	}

	m_key_handle();

	if(read_wheel_flag)
	{
		s8 wheel_value = wheel_get_value();
		if(wheel_value!=0)
		{
			ms_data.z_wheel += wheel_value;
			has_new_mouse_data|= 0x04;
		}
	}
}
#endif

