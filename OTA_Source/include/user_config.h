/** ——————————————————————————————————————————————————————————————————————————————
 * @brief user_config  用户配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  
—————————————————————————————————————————————————————————————————————————————————*/

#ifndef __USER_CONFIG_H__
#define __USER_CONFIG_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "main.h"

typedef struct 
{
	uint8_t code;
	uint8_t type;
	void (*pfunc)(uint8_t *pdata);
}csboot_cmd_t;


/**  
  * @brief CSBOOT_CONFIG define
  */
#define CSBOOT_CONFIG_DEBUG_LOG_ENABLE		(1)
#define CSBOOT_CONFIG_WATCHDOG_ENABLE		  (0)	
#define CSBOOT_CONFIG_FORCE_BOOT_ENABLE   (0)
#define CSBOOT_CONFIG_DELAY_BOOT_ENABLE   (1)
#define CSBOOT_CONFIG_PASSWORD_ENABLE		  (0)			//<! Bootloader password feature enable 
#define CSBOOT_CONFIG_CHECKSUM_LEVEL		  (2)			//<! 0 - none check, 1 - sum check, 2 - crc check 
#define CSBOOT_CONFIG_APPVALID_LEVEL		  (1)

#if CSBOOT_CONFIG_PASSWORD_ENABLE == 1
#define CSBOOT_CONFIG_PASSWORD          	((uint32_t)0xC5A39786)	//<! 
#endif

#if	CSBOOT_CONFIG_DELAY_BOOT_ENABLE == 1	
#define CSBOOT_DELAY_BOOT_TIMEOUT			(5000)		//<! 100ms			
#endif

#if	CSBOOT_CONFIG_CHECKSUM_LEVEL == 2					//<! CRC check	
#define CSBOOT_CRC16_METHOD					(2)			//<! 0 - Hardware Module, 1 - slaa221 implemented, 2 - table search method			
#endif

#define CSBOOT_CONFIG_CHIP_ID  				((uint32_t)0x00000036)

/**  
  * @brief WDT Feed function
  */
#if CSBOOT_CONFIG_WATCHDOG_ENABLE == 1
#define WDT_FEED()							wdt_counter_reset()
#endif

/**  
  * @brief I2C Slave Address
  */
#define CSBOOT_CONFIG_I2C_SLAVE_ADDR        (0x26)		//!< 7-bit slave address

/**
* @brief CSBOOT version number V0.1.0
*/
#define CSBOOT_CONFIG_VERSION_MAIN   		(0x00)		//!< [31:24] main version
#define CSBOOT_CONFIG_VERSION_SUB1   		(0x01) 		//!< [23:16] sub1 version
#define CSBOOT_CONFIG_VERSION_SUB2   		(0x02) 		//!< [15:8]  sub2 version
#define CSBOOT_CONFIG_VERSION_RC     		(0x03) 		//!< [7:0]  release candidate
#define CSBOOT_CONFIG_VERSION        		((CSBOOT_CONFIG_VERSION_MAIN    << 24) \
                                              | (CSBOOT_CONFIG_VERSION_SUB1 << 16) \
                                              | (CSBOOT_CONFIG_VERSION_SUB2 << 8)  \
                                              | (CSBOOT_CONFIG_VERSION_RC))


typedef   ErrorStatus error_status_t;

#ifdef __cplusplus
}
#endif

#endif 


