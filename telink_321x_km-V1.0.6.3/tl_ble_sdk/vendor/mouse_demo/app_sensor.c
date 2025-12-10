#include "app_ui.h"
_attribute_ram_code_sec_  u8  Draw_a_square_test(signed short *x,signed short *y)
{
     static int cnt = 0;
     static u8 flag = 0;
    int step = 1;

    cnt++;
    if (cnt >= 200)
    {
        cnt = 0;
        flag++;
        if (flag > 3)
        {
            flag = 0;
        }

    }
    if (flag == 0)
    {
        x[0] = step;
       	y[0] = 0;
    }
    else if (flag == 1)
    {
        x[0] = 0;
        y[0] = step;
    }
    else if (flag == 2)
    {
        x[0] = -step;
        y[0] = 0;
    }
    else if (flag == 3)
    {
        x[0] = 0;
        y[0] = -step;
    }
    return 1;

}

#if SENSOR_FUN_ENABLE
#define		DLY_200NS    CLOCK_DLY_6_CYC//sleep_us(5)//asm("tnop");asm("tnop")
#define		DLY_100NS    CLOCK_DLY_6_CYC//sleep_us(5)//asm("tnop")


volatile int has_sensor_other_op=0;
#if(0)
/**
 * @brief   Simulate mouse data
 * @param[in,out]  x     - x data(ram address).

 * @param[in,out]  y     - y data(ram address)
 * @return  1: success 
 */
_attribute_ram_code_sec_  u8  Draw_a_square_test(signed short *x,signed short *y)
{
     static int cnt = 0;
     static u8 flag = 0;
    int step = 1;

    cnt++;
    if (cnt >= 200)
    {
        cnt = 0;
        flag++;
        if (flag > 3)
        {
            flag = 0;
        }

    }
    if (flag == 0)
    {
        x[0] = step;
       	y[0] = 0;
    }
    else if (flag == 1)
    {
        x[0] = 0;
        y[0] = step;
    }
    else if (flag == 2)
    {
        x[0] = -step;
        y[0] = 0;
    }
    else if (flag == 3)
    {
        x[0] = 0;
        y[0] = -step;
    }
    return 1;

}
#endif
/**
 * @brief	    send one byte
 * @param[in]	data
 * @return		one
 */

_attribute_ram_code_  void sif_SendByte(u8 data)
{
#if 0
    u8 i = 0;
    u8 buf = data;

    for (i = 0; i < 8; i++)
    {
        gpio_write(PIN_SENSOR_CLK, 0);// sif_spi_clk_low;
		
        gpio_write(PIN_SENSOR_MOSI, buf & 0x80);
        DLY_100NS;


        gpio_write(PIN_SENSOR_CLK, 1);//sif_spi_clk_high;
        buf <<= 1;
        DLY_100NS;
    }
#else
    u8 buf[2];
    buf[0]=data;
	
	spi_master_write(GSPI_MODULE,buf,1);
	
#endif
}
/**
 * @brief	    read one byte
 * @param[in]	none
 * @return		data
 */

_attribute_ram_code_  u8 sif_ReadByte(void)
{

    u8 i = 0;
    u8 dat = 0;
#if 0
    for (i = 0; i < 8; i++)
    {
       gpio_set_low_level(PIN_SENSOR_CLK);//  sif_spi_clk_low;
        dat <<= 1;
        DLY_100NS;

       gpio_set_high_level(PIN_SENSOR_CLK);//  sif_spi_clk_high;
        DLY_100NS;
        if (gpio_read(PIN_SENSOR_MISO))
        {
            dat |= 1;
        }
    }
#else
	 u8 buf[4];
    
	spi_master_read(GSPI_MODULE, buf, 1);
	dat=buf[1];		
#endif
    return dat;
}

/**
 * @brief	    read data from sensor
 * @param[in]	caddr    - sensor register address
 * @return		read data
 */

_attribute_ram_code_ u8 nsAPI_SSP_Sensor_Read(u8 cAddr)
{
	u8 buf[2];
    u8 dat = 0;

	//u8 i = 0;
  

   gpio_write(PIN_SENSOR_CS, 0);
	//sleep_us(2);
    //sif_SendByte(cAddr&0x7f);

	//sleep_us(4);

  // dat=sif_ReadByte();
   	
	// sleep_us(2);	 
	buf[0]=cAddr&0x7f;
	spi_master_write(GSPI_MODULE, buf, 1);
	
	spi_master_read(GSPI_MODULE, buf, 1);
	dat=buf[0];
	
	gpio_write(PIN_SENSOR_CS, 1);
	sleep_us(3);
    return dat;
}
/**
 * @brief	    wrte data to sensor
 * @param[in]	caddr    - sensor register address
 * @param[in]	cdata    - data
 * @return		none
 */

_attribute_ram_code_  void nsAPI_SSP_Sensor_Write(u8 cAddr, u8 cData)
{


#if 1
	//   u8 i = 0;
	  u8 buf[2];
 		buf[0]=0x80|cAddr;
		buf[1]=cData;

	   gpio_write(PIN_SENSOR_CS, 0);
	    //sleep_us(2);
   
	   //sif_SendByte(cAddr|0x80);
	   
		//sif_SendByte(cData);
		//sleep_us(2);
	   	spi_master_write(GSPI_MODULE, buf, 2);
		  	  
		  gpio_write(PIN_SENSOR_CS, 1);
	    sleep_us(3);
		
#endif
	
   //  irq_restore(r);

}

/**
* @brief	    cpi/dpi set
* @param[in]	cpi    - cpi value
* @return		1 :susccess  
*/

int sensor_cpi_set(u16 cpi)
{
	if(sensor_is_ok==0)
	{
		return 0;
	}
	u16 reg_w=cpi/50-1;
	u8 reg_l_w=reg_w&0xff;
	u8 reg_h_w=(reg_w>>8)&0xff;
	 u8 xl_r,xh_r,yl_r,yh_r,set_ok;
	//dpi_set //2400
	for(int i=0;i<8;i++)
	{
		nsAPI_SSP_Sensor_Write(0x48, reg_l_w);
		nsAPI_SSP_Sensor_Write(0x49, reg_h_w);

		nsAPI_SSP_Sensor_Write(0x4a, reg_l_w);
		nsAPI_SSP_Sensor_Write(0x4b, reg_h_w);

		nsAPI_SSP_Sensor_Write(0x47, 1);//update

		xl_r=nsAPI_SSP_Sensor_Read(0x48);
		xh_r=nsAPI_SSP_Sensor_Read(0x49);
		yl_r=nsAPI_SSP_Sensor_Read(0x4a);
		yh_r=nsAPI_SSP_Sensor_Read(0x4b);
		set_ok=nsAPI_SSP_Sensor_Read(0x47);

		
		
		if((xl_r==reg_l_w)&&(yl_r==reg_l_w)&&(xh_r==reg_h_w)&&(yh_r==reg_h_w)&&((set_ok&0x01)==1))
		{
		
			//printf("sensor_set_dpi_ok=%d\r\n",cpi);
			return 1;
		}
		
	}
	return 0;	
}
/**
 * @brief	    cpi handle function ,set and save cpi to flash
 * @param[in]	none
 * @return		1 :success
 */

int cpi_change(void)
{
	int ret=0;
	u16 cpi_v[3]={400,2400,14000};
	static u8 power_on=1;
	if(power_on==0)
	{
		ms_param_save.cpi_index=(ms_param_save.cpi_index+1)%3;
		ret=sensor_cpi_set(cpi_v[ms_param_save.cpi_index]);
		if(fun_mode==WIRED_USB_MODE)
		{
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
        //rf_state = RF_IDLE_STATUS;
    }
	else
	{
		ret=sensor_cpi_set(cpi_v[ms_param_save.cpi_index]);
	}
	
	power_on=0;
	return ret;
}
/**
* @brief	    sensor  main loop
* @param[in]	none
* @return		none   
*/

void sensor_loop(void)
{
	if(BM_IS_SET(has_sensor_other_op, SENSOR_OP_SET_CPI))
	{
		cpi_change();
		BM_CLR(has_sensor_other_op, SENSOR_OP_SET_CPI);
	}
}
/**
 * @brief	    set sensor to game mode 
 * @param[in]	none
 * @return		none   
 */

void set_gaming_mode_paw3395(void)
{
	nsAPI_SSP_Sensor_Write(0x7f,0x05);
	nsAPI_SSP_Sensor_Write(0x51,0x40);
	nsAPI_SSP_Sensor_Write(0x53,0x40);
	nsAPI_SSP_Sensor_Write(0x61,0x31);
	nsAPI_SSP_Sensor_Write(0x6e,0x0F);
	nsAPI_SSP_Sensor_Write(0x7f,0x07);
	nsAPI_SSP_Sensor_Write(0x42,0x2f);
	nsAPI_SSP_Sensor_Write(0x43,0x00);
	nsAPI_SSP_Sensor_Write(0x7f,0x0d);
	nsAPI_SSP_Sensor_Write(0x51,0x12);
	nsAPI_SSP_Sensor_Write(0x52,0xdb);
	nsAPI_SSP_Sensor_Write(0x53,0x12);
	nsAPI_SSP_Sensor_Write(0x54,0xdc);
	nsAPI_SSP_Sensor_Write(0x55,0x12);
	nsAPI_SSP_Sensor_Write(0x56,0xea);
	nsAPI_SSP_Sensor_Write(0x57,0x15);
	nsAPI_SSP_Sensor_Write(0x58,0x2d);
	nsAPI_SSP_Sensor_Write(0x7f,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x55);
	nsAPI_SSP_Sensor_Write(0x40,0x83);
	nsAPI_SSP_Sensor_Write(0x40,0x03);//enable rest mode
}
/**
 * @brief	    set sensor to hp mode 
 * @param[in]	none
 * @return		none   
 */

void set_hp_mode_paw3395(void)
{
	u8 reg=0;
	nsAPI_SSP_Sensor_Write(0x7f,0x05);
	nsAPI_SSP_Sensor_Write(0x51,0x40);
	nsAPI_SSP_Sensor_Write(0x53,0x40);
	nsAPI_SSP_Sensor_Write(0x61,0x31);
	nsAPI_SSP_Sensor_Write(0x6e,0x0F);
	nsAPI_SSP_Sensor_Write(0x7f,0x07);
	nsAPI_SSP_Sensor_Write(0x42,0x32);
	nsAPI_SSP_Sensor_Write(0x43,0x00);
	nsAPI_SSP_Sensor_Write(0x7f,0x0d);
	nsAPI_SSP_Sensor_Write(0x51,0x00);
	nsAPI_SSP_Sensor_Write(0x52,0x49);
	nsAPI_SSP_Sensor_Write(0x53,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x5b);
	nsAPI_SSP_Sensor_Write(0x55,0x00);
	nsAPI_SSP_Sensor_Write(0x56,0x64);
	nsAPI_SSP_Sensor_Write(0x57,0x02);
	nsAPI_SSP_Sensor_Write(0x58,0xa5);
	nsAPI_SSP_Sensor_Write(0x7f,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x54);
	nsAPI_SSP_Sensor_Write(0x78,0x01);
	nsAPI_SSP_Sensor_Write(0x79,0x9c);
	
	reg=nsAPI_SSP_Sensor_Read(0x40)&0xfc;
	nsAPI_SSP_Sensor_Write(0x40,reg);
}

/**
 * @brief	    set sensor to lp mode 
 * @param[in]	none
 * @return		none   
 */

void set_lp_mode_paw3395(void)
{
	u8 reg = 0;

	nsAPI_SSP_Sensor_Write(0x7f,0x05);
	nsAPI_SSP_Sensor_Write(0x51,0x40);
	nsAPI_SSP_Sensor_Write(0x53,0x40);
	nsAPI_SSP_Sensor_Write(0x61,0x3B);
	nsAPI_SSP_Sensor_Write(0x6e,0x1F);
	nsAPI_SSP_Sensor_Write(0x7f,0x07);
	nsAPI_SSP_Sensor_Write(0x42,0x32);
	nsAPI_SSP_Sensor_Write(0x43,0x00);
	nsAPI_SSP_Sensor_Write(0x7f,0x0d);
	nsAPI_SSP_Sensor_Write(0x51,0x00);
	nsAPI_SSP_Sensor_Write(0x52,0x49);
	nsAPI_SSP_Sensor_Write(0x53,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x5b);
	nsAPI_SSP_Sensor_Write(0x55,0x00);
	nsAPI_SSP_Sensor_Write(0x56,0x64);
	nsAPI_SSP_Sensor_Write(0x57,0x02);
	nsAPI_SSP_Sensor_Write(0x58,0xa5);
	nsAPI_SSP_Sensor_Write(0x7f,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x54);
	nsAPI_SSP_Sensor_Write(0x78,0x01);
	nsAPI_SSP_Sensor_Write(0x79,0x9c);

	reg = nsAPI_SSP_Sensor_Read(0x40)&0xfc;
	nsAPI_SSP_Sensor_Write(0x40,reg);
}

/**
 * @brief	    set sensor to office mode 
 * @param[in]	none
 * @return		none   
 */

void set_office_mode_paw3395(void)
{
	u8 reg = 0;

	nsAPI_SSP_Sensor_Write(0x7f,0x05);
	nsAPI_SSP_Sensor_Write(0x51,0x28);
	nsAPI_SSP_Sensor_Write(0x53,0x30);
	nsAPI_SSP_Sensor_Write(0x61,0x3B);
	nsAPI_SSP_Sensor_Write(0x6e,0x1F);
	nsAPI_SSP_Sensor_Write(0x7f,0x07);
	nsAPI_SSP_Sensor_Write(0x42,0x32);
	nsAPI_SSP_Sensor_Write(0x43,0x00);
	nsAPI_SSP_Sensor_Write(0x7f,0x0d);
	nsAPI_SSP_Sensor_Write(0x51,0x00);
	nsAPI_SSP_Sensor_Write(0x52,0x49);
	nsAPI_SSP_Sensor_Write(0x53,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x5b);
	nsAPI_SSP_Sensor_Write(0x55,0x00);
	nsAPI_SSP_Sensor_Write(0x56,0x64);
	nsAPI_SSP_Sensor_Write(0x57,0x02);
	nsAPI_SSP_Sensor_Write(0x58,0xa5);
	nsAPI_SSP_Sensor_Write(0x7f,0x00);
	nsAPI_SSP_Sensor_Write(0x54,0x52);
	nsAPI_SSP_Sensor_Write(0x78,0x0A);
	nsAPI_SSP_Sensor_Write(0x79,0x0F);

	reg = nsAPI_SSP_Sensor_Read(0x40)&0xfc;
	nsAPI_SSP_Sensor_Write(0x40,reg);
}

/**
 * @brief	    disable sensor motion synchronous
 * @param[in]	none
 * @return		none   
 */

void disable_motion_sys(void)
 {
 	 nsAPI_SSP_Sensor_Write(0x7f, 0x0d);
	 nsAPI_SSP_Sensor_Write(0x48, 0xdc);
	 nsAPI_SSP_Sensor_Write(0x7f, 0x00);
 }
/**
 * @brief	    enable sensor motion synchronous
 * @param[in]	none
 * @return		none   
 */

void enable_motion_sys(void)
 {
 	 nsAPI_SSP_Sensor_Write(0x7f, 0x0d);
	 nsAPI_SSP_Sensor_Write(0x48, 0xdd);
	 nsAPI_SSP_Sensor_Write(0x7f, 0x00);
 }
/**
* @brief	    sensor shut down 
* @param[in]	none
* @return		none   
*/

void sensor_Shutdown(void)
{
 #if  SENSOR_WAKE_UP_MCU_ENABLE
		gpio_write(PIN_SENSOR_RST, 	1);		// Hard Reset 
		sleep_us(100);
		gpio_write(PIN_SENSOR_RST,	0); 
		sleep_us(1000);
		gpio_write(PIN_SENSOR_RST,	1); 
	
		sleep_ms(1000);
		nsAPI_SSP_Sensor_Write(0x79,1);
		nsAPI_SSP_Sensor_Write(0x7b,1);
#else	
   		nsAPI_SSP_Sensor_Write(0x3b, 0xb6);
  
#endif
}

/**
 * @brief	    wake up sensor 
 * @param[in]	none
 * @return		none   
 */

int sensor_Wakeup(u32 sensor)
{

	nsAPI_SSP_Sensor_Write(0x5a, 0x3a);
   //printf("sensor_wakeup\r\n");	

    return 1;
}
/**
* @brief	    sensor initialization
* @param[in]	none
* @return		none   
*/

u8 OPTSensor_Init(void)
{
#if 0//(SENSOR_SHUT_DOWN_ENABLE==0)
   if(mode!=0)
   {
   		sensor_type=SENSOR_PAW3395;
		if(mode==DEEP_SLEEP_ANA_AAA)
		{
			//Sensor3204_Wakeup(sensor_type);
		}
   		return 1;
   }
 #endif  
	unsigned int is_ok=0; 
	//sensor_type=0xff;
	
	sleep_ms(60);

	gpio_write(PIN_SENSOR_RST, 	1);

	gpio_write(PIN_SENSOR_CS, 	1);
	sleep_us(10);
	gpio_write(PIN_SENSOR_CS, 	0);

	
	
#if  0
		nsAPI_SSP_Sensor_Write(0x3A, 0x5A); 	// Soft Reset
		sleep_ms(80);					// wait for 60ms  
			
				
#else
		gpio_write(PIN_SENSOR_RST, 	1);		// Hard Reset 
		sleep_us(100);
		gpio_write(PIN_SENSOR_RST,	0); 
		sleep_us(1000);
		gpio_write(PIN_SENSOR_RST,	1); 

		sleep_ms(10);					// wait for 60ms
		gpio_write(PIN_SENSOR_CS, 	1);
		sleep_us(200);	
#endif

	nsAPI_SSP_Sensor_Write(0x7F, 0x07); 
	nsAPI_SSP_Sensor_Write(0x40, 0x41);
	nsAPI_SSP_Sensor_Write(0x7F, 0x00);
	nsAPI_SSP_Sensor_Write(0x40, 0x80);
	sleep_us(200);	
	nsAPI_SSP_Sensor_Write(0x7F, 0x0E);
	nsAPI_SSP_Sensor_Write(0x55, 0x0D);
	nsAPI_SSP_Sensor_Write(0x56, 0x1B);
	nsAPI_SSP_Sensor_Write(0x57, 0xE8);
	nsAPI_SSP_Sensor_Write(0x58, 0xD5);
	nsAPI_SSP_Sensor_Write(0x7F, 0x14);
	nsAPI_SSP_Sensor_Write(0x42, 0xBC);
	nsAPI_SSP_Sensor_Write(0x43, 0x74);
	nsAPI_SSP_Sensor_Write(0x4B, 0x20);
	nsAPI_SSP_Sensor_Write(0x4D, 0x00);
	nsAPI_SSP_Sensor_Write(0x53, 0x0E);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x05);
	nsAPI_SSP_Sensor_Write(0x44, 0x04);
	nsAPI_SSP_Sensor_Write(0x4D, 0x06);
	nsAPI_SSP_Sensor_Write(0x51, 0x40);
	nsAPI_SSP_Sensor_Write(0x53, 0x40);
	nsAPI_SSP_Sensor_Write(0x55, 0xCA);
	nsAPI_SSP_Sensor_Write(0x5A, 0xE8);
	nsAPI_SSP_Sensor_Write(0x5B, 0xEA);
	nsAPI_SSP_Sensor_Write(0x61, 0x31);
	nsAPI_SSP_Sensor_Write(0x62, 0x64);
	nsAPI_SSP_Sensor_Write(0x6D, 0xB8);
	nsAPI_SSP_Sensor_Write(0x6E, 0x0F);
	nsAPI_SSP_Sensor_Write(0x70, 0x02);
	nsAPI_SSP_Sensor_Write(0x4A, 0x2A); 	
	nsAPI_SSP_Sensor_Write(0x60, 0x26); 
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x06);
	nsAPI_SSP_Sensor_Write(0x6D, 0x70);
	nsAPI_SSP_Sensor_Write(0x6E, 0x60);
	nsAPI_SSP_Sensor_Write(0x6F, 0x04);
	nsAPI_SSP_Sensor_Write(0x53, 0x02);
	nsAPI_SSP_Sensor_Write(0x55, 0x11);
	nsAPI_SSP_Sensor_Write(0x7A, 0x01);
	nsAPI_SSP_Sensor_Write(0x7D, 0x51);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x07);
	nsAPI_SSP_Sensor_Write(0x41, 0x10);
	nsAPI_SSP_Sensor_Write(0x42, 0x32);
	nsAPI_SSP_Sensor_Write(0x43, 0x00);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x08);
	nsAPI_SSP_Sensor_Write(0x71, 0x4F);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x09);
	nsAPI_SSP_Sensor_Write(0x62, 0x1F);
	nsAPI_SSP_Sensor_Write(0x63, 0x1F);
	nsAPI_SSP_Sensor_Write(0x65, 0x03);
	nsAPI_SSP_Sensor_Write(0x66, 0x03);
	nsAPI_SSP_Sensor_Write(0x67, 0x1F);
	nsAPI_SSP_Sensor_Write(0x68, 0x1F);
	nsAPI_SSP_Sensor_Write(0x69, 0x03);
	nsAPI_SSP_Sensor_Write(0x6A, 0x03);
	nsAPI_SSP_Sensor_Write(0x6C, 0x1F);
	nsAPI_SSP_Sensor_Write(0x6D, 0x1F);
	nsAPI_SSP_Sensor_Write(0x51, 0x04);
	nsAPI_SSP_Sensor_Write(0x53, 0x20);
	nsAPI_SSP_Sensor_Write(0x54, 0x20);
	nsAPI_SSP_Sensor_Write(0x71, 0x0C);
	nsAPI_SSP_Sensor_Write(0x72, 0x07);
	nsAPI_SSP_Sensor_Write(0x73, 0x07);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x0A);
	nsAPI_SSP_Sensor_Write(0x4A, 0x14);
	nsAPI_SSP_Sensor_Write(0x4C, 0x14);
	nsAPI_SSP_Sensor_Write(0x55, 0x19);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x14);
	nsAPI_SSP_Sensor_Write(0x4B, 0x30);
	nsAPI_SSP_Sensor_Write(0x4C, 0x03);
	nsAPI_SSP_Sensor_Write(0x61, 0x0B);
	nsAPI_SSP_Sensor_Write(0x62, 0x0A);
	nsAPI_SSP_Sensor_Write(0x63, 0x02);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x15);
	nsAPI_SSP_Sensor_Write(0x4C, 0x02);
	nsAPI_SSP_Sensor_Write(0x56, 0x02);
	nsAPI_SSP_Sensor_Write(0x41, 0x91);
	nsAPI_SSP_Sensor_Write(0x4D, 0x0A);
	
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x0C);
	nsAPI_SSP_Sensor_Write(0x4A, 0x10);
	nsAPI_SSP_Sensor_Write(0x4B, 0x0C);
	nsAPI_SSP_Sensor_Write(0x4C, 0x40);
	
	nsAPI_SSP_Sensor_Write(0x41, 0x25);
	nsAPI_SSP_Sensor_Write(0x55, 0x18);
	nsAPI_SSP_Sensor_Write(0x56, 0x14);
	nsAPI_SSP_Sensor_Write(0x49, 0x0A);
	nsAPI_SSP_Sensor_Write(0x42, 0x00);
	nsAPI_SSP_Sensor_Write(0x43, 0x2D);
	nsAPI_SSP_Sensor_Write(0x44, 0x0C);
	nsAPI_SSP_Sensor_Write(0x54, 0x1A);
	nsAPI_SSP_Sensor_Write(0x5A, 0x0D);
	nsAPI_SSP_Sensor_Write(0x5F, 0x1E);
	nsAPI_SSP_Sensor_Write(0x5B, 0x05);
	nsAPI_SSP_Sensor_Write(0x5E, 0x0F);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x0D);
	nsAPI_SSP_Sensor_Write(0x48, 0xDC); //motion disable sysn
	nsAPI_SSP_Sensor_Write(0x4F, 0x03);
	
	nsAPI_SSP_Sensor_Write(0x52, 0x49);
	nsAPI_SSP_Sensor_Write(0x51, 0x00);
	nsAPI_SSP_Sensor_Write(0x54, 0x5B);
	nsAPI_SSP_Sensor_Write(0x53, 0x00);
	nsAPI_SSP_Sensor_Write(0x56, 0x64);
	nsAPI_SSP_Sensor_Write(0x55, 0x00);
	nsAPI_SSP_Sensor_Write(0x58, 0xA5);
	nsAPI_SSP_Sensor_Write(0x57, 0x02);
	
	nsAPI_SSP_Sensor_Write(0x5A, 0x29);
	nsAPI_SSP_Sensor_Write(0x5B, 0x47);
	nsAPI_SSP_Sensor_Write(0x5C, 0x81);
	nsAPI_SSP_Sensor_Write(0x5D, 0x40);
	nsAPI_SSP_Sensor_Write(0x71, 0xDC);
	
	
	nsAPI_SSP_Sensor_Write(0x70, 0x07);
	nsAPI_SSP_Sensor_Write(0x73, 0x00);
	nsAPI_SSP_Sensor_Write(0x72, 0x08);
	nsAPI_SSP_Sensor_Write(0x75, 0xDC);
	nsAPI_SSP_Sensor_Write(0x74, 0x07);
	nsAPI_SSP_Sensor_Write(0x77, 0x00);
	nsAPI_SSP_Sensor_Write(0x76, 0x08);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x10);
	nsAPI_SSP_Sensor_Write(0x4C, 0xD0);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x00);
	nsAPI_SSP_Sensor_Write(0x4F, 0x63);
	nsAPI_SSP_Sensor_Write(0x4E, 0x00);
	nsAPI_SSP_Sensor_Write(0x52, 0x63);
	nsAPI_SSP_Sensor_Write(0x51, 0x00);
	nsAPI_SSP_Sensor_Write(0x54, 0x54);
	nsAPI_SSP_Sensor_Write(0x5A, 0x10);
	nsAPI_SSP_Sensor_Write(0x77, 0x4F);
	nsAPI_SSP_Sensor_Write(0x47, 0x01);
	nsAPI_SSP_Sensor_Write(0x5B, 0x40);
	nsAPI_SSP_Sensor_Write(0x64, 0x60);
	nsAPI_SSP_Sensor_Write(0x65, 0x06);
	nsAPI_SSP_Sensor_Write(0x66, 0x13);
	nsAPI_SSP_Sensor_Write(0x67, 0x0F);
	nsAPI_SSP_Sensor_Write(0x78, 0x01);
	nsAPI_SSP_Sensor_Write(0x79, 0x9C);
	nsAPI_SSP_Sensor_Write(0x40, 0x00);
	
	nsAPI_SSP_Sensor_Write(0x55, 0x02);
	nsAPI_SSP_Sensor_Write(0x23, 0x70);
	nsAPI_SSP_Sensor_Write(0x22, 0x01);
	sleep_us(2000);							// wait for 1ms

	
	u8 reg=0;
	
	for(int ctr = 0; ctr< 60; ctr++)	
	{
       reg=nsAPI_SSP_Sensor_Read(0x6C);
	  // printf("reg=%d\r\n",reg);
		if ( reg== 0x80) 
		{
			
			is_ok=1;
			break;
		}
        
		sleep_ms(1);//1ms interval from osciloscope // ~15us per step
	
	}
	
	if(is_ok==0)
	{
		for(int ctr = 0; ctr< 60; ctr++)
		{
			if (nsAPI_SSP_Sensor_Read(0x6C) != 0x80)
			{
				nsAPI_SSP_Sensor_Write(0x7F,0x14);					
				nsAPI_SSP_Sensor_Write(0x6C,0x00);
				nsAPI_SSP_Sensor_Write(0x7F,0x00);
				sleep_ms(10);
			}
			else
			{
				is_ok=1;
				break;
			}
		}
	}
	nsAPI_SSP_Sensor_Write(0x22,0x00);					
	nsAPI_SSP_Sensor_Write(0x55,0x00);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x07);	
	nsAPI_SSP_Sensor_Write(0x40, 0x40);
	
	nsAPI_SSP_Sensor_Write(0x7F, 0x00);
	nsAPI_SSP_Sensor_Write(0x68, 0x01);

	

	if(is_ok)
	{
		//sensor_type=SENSOR_PAW3395;
		//printf("sensor_is_ok\r\n");

		sleep_ms(20);
        //set_lp_mode_paw3395();
        set_office_mode_paw3395();
		
	}
	else
	{
		//printf("sensor_is_fail\r\n");
	}

  return is_ok;
}
/**
 * @brief	    sensor burst read
 * @param[in]	buf  - buf ram address
  * @param[in]	len  - buf length
 * @return		none   
 */

_attribute_ram_code_ void read_sensor_data_burst(u8 *buf,u8 len)
{
	gpio_set_low_level(PIN_SENSOR_CS);
	
	sif_SendByte(0x16);
	
	 spi_master_read(GSPI_MODULE, buf, len);
	 
	 gpio_set_high_level(PIN_SENSOR_CS);
	 
}
/**
* @brief	    get sensor data report
* @param[in]	x  - x buf ram address
* @param[in]	y  - y buf ram address
* @return		none   
*/

_attribute_ram_code_ void  OPTSensor_motion_report(s16 *x,s16 *y)
{
#if 1
    u8 MotionS, reg_x_L, reg_y_L, reg_x_H, reg_y_H, dummy;
    x[0]=0;
	y[0]=0;
#if 0
    if (gpio_read(PIN_SIF_MOTION))
    {

        return ;
    }
#endif
	if(has_sensor_other_op)
	{
		return;
	}

	if (gpio_read(PIN_SIF_MOTION)==0)
	{
	    u8 buf[6]={0,0,0,0,0,0};
		read_sensor_data_burst(buf,6);
		MotionS = buf[0];
		//MotionS|=0x80;
		if (MotionS & 0x80)
		{
			x[0]  = ( buf[3] << 8) & 0xff00;
	        x[0]  |= buf[2] & 0x00FF;

	        y[0]  = ( buf[5] << 8) & 0xff00;
	        y[0]  |=  buf[4] & 0x00FF;
		}
	}

    return ;
#else
      u8 MotionS, reg_x_L, reg_y_L, reg_x_H, reg_y_H;
    x[0]=0;
	y[0]=0;
#if 1
    if (gpio_read(PIN_SIF_MOTION))
    {

        return ;
    }
#endif


    MotionS = nsAPI_SSP_Sensor_Read(0x02);
   
    
 

    if (MotionS & 0x80)
    {
		reg_x_L = nsAPI_SSP_Sensor_Read(3);
  
	    reg_x_H = nsAPI_SSP_Sensor_Read(4);
	  
	    reg_y_L = nsAPI_SSP_Sensor_Read(5);
	   
	    reg_y_H = nsAPI_SSP_Sensor_Read(6);

        x[0]  = (reg_x_H << 8) & 0xff00;
        x[0]  |= reg_x_L & 0x00FF;

        y[0]  = (reg_y_H << 8) & 0xff00;
        y[0]  |= reg_y_L & 0x00FF;


        return;
    }

    return ;
#endif
}
#endif
