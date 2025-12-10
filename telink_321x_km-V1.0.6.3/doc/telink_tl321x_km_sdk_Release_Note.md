# telink_321x_km_sdk

### Version

* SDK Version: telink_321x_km_sdk V1.0.6
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]C1T335A3_V1_0
	
* BLE SDK Version: 
  - TL321X:                  tl_ble_sdk-V4.0.4.4_Patch_0002
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Features
* **update sdk to tl_ble_sdk-V4.0.4.4_Patch_0002**


# telink_321x_km_sdk

### Version

* SDK Version: telink_321x_km_sdk V1.0.3
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]C1T335A3_V1_0
	
* Driver Version: 
  - TL321X:                  tl_ble_sdk V4.0.4.3 Patch_01
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Features
* **Optimize RF settings to reduce power consumption**
* **hange rf setting, set rf not power off when enter suspend**
* **Enable fastsettle and mouse sensor use office mode**
* **update stack lib for fix fasttle, copy from buteo 4k src**
* **Mouse BLE add multi device function**

# telink_321x_km_sdk

### Version

* SDK Version: telink_321x_km_sdk V1.0.4
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]C1T335A3_V1_0
	
* Driver Version: 
  - TL321X:                  tl_ble_sdk V4.0.4.3 Patch_01
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Features
* **Optimize RF settings to reduce power consumption**
* **hange rf setting, set rf not power off when enter suspend**
* **Enable fastsettle and mouse sensor use office mode**
* **update stack lib for fix fasttle, copy from buteo 4k src**
* **Mouse BLE add multi device function**

# telink_321x_km_sdk

### Version

* SDK Version: telink_321x_km_sdk V1.0.3
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]C1T335A3_V1_0
	
* Driver Version: 
  - TL321X:                  tl_ble_sdk V4.0.4.3 Patch_01
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Features
* **Optimize RF settings to reduce power consumption**
* **hange rf setting, set rf not power off when enter suspend**
* **Enable fastsettle and mouse sensor use office mode**
* **update stack lib for fix fasttle, copy from buteo 4k src**
* **Mouse BLE add multi device function**

# telink_321x_km_sdk

### Version

* SDK Version: telink_321x_km_sdk V1.0.2
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]TL3218F+WCH-C1T353A3_V2_1_20241204
	
* Driver Version: 
  - TL321X:                  tl_ble_sdk V4.0.4.3 Patch_01
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Features
* **Mouse usb add interface commuication with app**
* **Dongle usb add interface commuication with app**
* **Mouse add EMI mode**
* **Dongle add EMI mode**

# telink_tl321x_game_mouse_sdk 

### Version

* SDK Version: telink_tl321x_game_mouse_sdk V1.0.0
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]TL3218F+WCH-C1T353A3_V2_1_20241204
	
* Driver Version: 
  - TL321X:                  tl_ble_sdk V4.0.4.3 Patch_01
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Note
* Battery Voltage Check is a very important function for mass production. The user must check the battery voltage to prevent abnormal writing or erasing Flash at a low voltage.
* Flash protection is a critical function for mass production.
    * Flash protection is enabled by default in SDK. User must enable this function on their mass production application.
    * Users should use the "Unlock" command in the Telink BDT tool for Flash access during the development and debugging phase.
    * Flash protection demonstration in SDK is a reference design based on sample code. Considering that the user's final application may be different from the sample code, for example, the user's final firmware size is bigger, or the user has a different OTA design, or the user needs to store more data in some other area of Flash, all these differences imply that Flash protection reference design in SDK can not be directly used on user's mass production application without any change. User should refer to sample code, understand the principles and methods, and then change and implement a more appropriate mechanism according to their application if needed.

* When the bin size is larger than 256K, please change the OTA startup address using API `blc_ota_setFirmwareSizeAndBootAddress`. The API needs to be placed before `sys_init()`.
### Features
* **Demo & Library**
  - Provide mouse and dongle demos,supports three modes: BLE, 2.4G, and USB 
  - BLE Mode.
	- 1: Pairing: Press and hold the DPI button to power on and enter pairing mode. The blue light flashes rapidly. After successful connection, the blue light stays on for 3 seconds before turning off. The pairing timeout is 1 minute and enters deep sleep.
	- 2: Reconnect: The blue light flashes slowly. After successful connection, the blue light lights up for 3 seconds and then goes out. The timeout for reconnection is 1 minute, and it enters deep sleep.
	- 3: Connection: Mouse does not move for 10 minutes, enter deep sleep.
	- 4: Deep sleep: The red light flashes twice, indicating entering deep sleep
	- 5: Report rate: Supports 125
  - 2.4G mode
	- 1: Pairing: Press and hold the DPI button to power on, enter pairing mode, the green light flashes quickly, and after successful connection, the green light stays on for 3 seconds before turning off. The pairing timeout is 1 minute, and enter deep sleep.
	- 2: Reconnect: The green light flashes slowly. After a successful connection, the green light stays on for 3 seconds before turning off. The timeout for reconnection is 1 minute, and it enters deep sleep.
	- 3: Connection: Mouse does not move for 10 minutes, enter deep sleep.
	- 4: Deep sleep: The red light flashes twice, indicating entering deep sleep
	- 5: Report rate: Supports 1000, 2000, 4000, and 8000 (when testing high report rates, try to set the sensor cpi as high as possible, use a high-performance dedicated computer, do not run other programs on the computer, and free up more CPU resources)
  - USB mode:
	- 1: USB plug and play
	- 2: Report rate: 125,250,500,1000
### Bug Fixes
   * N/A
	
### BREAKING CHANGES
   * N/A
   
### Refactoring
   * N/A

### Performance Improvements
   * N/A

### Known issues
* **rf**
	- rf fast settle 
### Flash
* TL321X
    - P25Q80U
    - P25Q16SU
    - GD25LE80E
    - GD25LE16E
### CodeSize

* TL321X
    - Compiling acl_mouse_demo
        - Flash bin size: 130.0 KB
        - IRAM size: 62.9 KB
        - DRAM size: 0.42 KB
    - Compiling acl_dongle_demo
        - Flash bin size: 132.0 KB
        - IRAM size: 19.2 KB
        - DRAM size: 0.19 KB

### 版本

* SDK Version: telink_tl321x_game_mouse_sdk V1.0.0
* Chip Version: 
  - TL321X:                  A2
  
* Hardware EVK Version:
    - TL321X:                  [Mouse]C1T345A6_V1_3
    - TL321X:                  [Dongle]TL3218F+WCH-C1T353A3_V2_1_20241204
	
* Driver Version: 
  - TL321X:                  tl_ble_sdk V4.0.4.3 Patch_01
  
* Toolchain Version:
  - TL321X:                  TL32 ELF MCULIB V5 GCC12.2 (IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/Telink_IoT_Studio/))

### Note
*电池电压检查是批量生产中非常重要的功能。用户必须检查电池电压，以防止在低电压下异常写入或擦除Flash。
*闪存保护是大规模生产的关键功能。
*默认情况下，SDK中启用了Flash保护。用户必须在其批量生产应用程序上启用此功能。
*用户应在开发和调试阶段使用Telink BDT工具中的“解锁”命令访问Flash。
*SDK中的Flash保护演示是基于示例代码的参考设计。考虑到用户的最终应用程序可能与示例代码不同，例如，用户的最终固件大小更大，或者用户具有不同的OTA设计，或者用户需要在Flash的其他区域存储更多数据，所有这些差异都意味着SDK中的Flash保护参考设计不能在不进行任何更改的情况下直接用于用户的大规模生产应用程序。用户应该参考示例代码，了解原理和方法，然后在需要时根据他们的应用程序更改和实现更合适的机制。
*当bin大小大于256K时，请使用API `blc_OTA_setFirmwareSizeAndBootAddress`更改OTA启动地址。API需要放在“sys_init（）”之前。

### Features
* **Demo & Library**
  - 提供鼠标和接收器demo，支持三模：BLE,2.4G,USB 
  - BLE Mode.
	- 1: 配对:  按住dpi按键上电，进入配对状态，蓝灯快速闪烁，连接成功后，蓝灯亮3秒后灭，配对超时为1分钟，进入深睡。
	- 2: 回连：蓝灯慢速闪烁，连接成功后，蓝灯亮3秒后灭，回连超时为1分钟，进入深睡。
	- 3: 连接：鼠标10分钟无动作，进入深睡。
	- 4: 深睡：红灯闪烁2次，提示进入深睡。
	- 5: 报告率：支持125
  - 2.4G mode
	- 1: 配对：按住dpi按键上电，进入配对状态，绿灯快速闪烁，连接成功后，绿灯亮3秒后灭，配对超时为1分钟，进入深睡。
	- 2: 回连：绿灯慢速闪烁，连接成功后，绿灯亮3秒后灭，回连超时为1分钟，进入深睡。
	- 3: 连接：鼠标10分钟无动作，进入深睡。
	- 4: 深睡：红灯闪烁2次，提示进入深睡。
	- 5: 报告率：支持1000,2000，4000,8000(测试高报告率的时候，sensor cpi尽量设置为最高，用高性能专用电脑，电脑不运行其他程序，释放更多的CPU资源）
  - USB mode:
	- 1: USB即插即用
	- 2: 报告率: 支持125,250,500,1000
### Bug Fixes
   * N/A
	
### BREAKING CHANGES
   * N/A
   
### Refactoring
   * N/A

### Performance Improvements
   * N/A

### Known issues
* **rf**
	- rf fast settle 
### Flash
* TL321X
    - P25Q80U
    - P25Q16SU
    - GD25LE80E
    - GD25LE16E
### CodeSize

* TL321X
    - Compiling acl_mouse_demo
        - Flash bin size: 130.0 KB
        - IRAM size: 62.9 KB
        - DRAM size: 0.42 KB
    - Compiling acl_dongle_demo
        - Flash bin size: 132.0 KB
        - IRAM size: 19.2 KB
        - DRAM size: 0.19 KB
