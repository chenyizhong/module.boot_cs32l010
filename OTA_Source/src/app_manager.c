/** ——————————————————————————————————————————————————————————————————————————————
 * @brief app_manager.c
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  读取APP bin文件校验
—————————————————————————————————————————————————————————————————————————————————*/
#include "app_manager.h"

#define APP_MANAGER_LOG_ENABLE         0
					
uint32_t timeout = 0;

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       crc32_calculate CRC32数据校验
 * @param       data
 * @param       len
 * @return      NA
 * @exception   NA
 * @property ： CRC32数据校验
—————————————————————————————————————————————————————————————————————————————————*/
uint32_t crc32_calculate(uint8_t *data, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFF;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            crc = (crc >> 1) ^ (crc & 1 ? 0xEDB88320 : 0);
        }
    }
    return ~crc;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       check_app_crc flash App区域数据校验
 * @param       app_start_addr  App区域开始地址
 * @param       app_end_addr    App区域结束地址
 * @return      bool
 * @exception   NA
 * @property ： App区域数据校验校验
—————————————————————————————————————————————————————————————————————————————————*/
bool check_app_crc(uint32_t app_start_addr, uint32_t app_end_addr) 
{
    uint32_t app_start = app_start_addr; // App起始地址
    uint32_t app_end = app_end_addr;    // CRC值前地址（不含CRC自身）
    uint32_t stored_crc = *(uint32_t*)app_end_addr; // 读取存储的CRC值

    // 计算实际CRC（需排除CRC自身4字节）
    uint32_t calc_crc = crc32_calculate((uint8_t*)app_start, app_end - app_start);

    LOG_PRINT(APP_MANAGER_LOG_ENABLE, "crc32_calculate %lx\n", calc_crc);
    LOG_PRINT(APP_MANAGER_LOG_ENABLE, "stored_crc %lx\n", stored_crc);

    if (calc_crc != stored_crc) {
        return false;
        // 校验失败：跳转错误处理（如复位或报错）
    }
    return true;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_app1_is_valid App1区域数据是否有效判断
 * @param         NA
 * @return        bool  
 * @exception 		NA
 * @property ：		boot 是否有效判断
—————————————————————————————————————————————————————————————————————————————————*/
bool csboot_app1_is_valid(void)
{
    bool crc_flag = true;

    crc_flag = check_app_crc(IAP_FLASH_1_BEGAIN_ADDR, IAP_FLASH_1_END_ADDR - 4);

    LOG_PRINT(APP_MANAGER_LOG_ENABLE, "crc_flag %d\n", crc_flag);

    return crc_flag;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_app2_is_valid App1区域数据是否有效判断
 * @param         NA
 * @return        bool  
 * @exception 		NA
 * @property ：		boot 是否有效判断
—————————————————————————————————————————————————————————————————————————————————*/
bool csboot_app2_is_valid(void)
{
    bool crc_flag = true;

    crc_flag = check_app_crc(IAP_FLASH_2_BEGAIN_ADDR, IAP_FLASH_2_END_ADDR - 4);

    LOG_PRINT(APP_MANAGER_LOG_ENABLE, "crc_flag %d\n", crc_flag);

    return crc_flag;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_app1_validate App1区域数据是否有效判断
 * @param         NA
 * @return        bool  
 * @exception 		NA
 * @property ：		boot 是否有效判断
—————————————————————————————————————————————————————————————————————————————————*/
bool csboot_app1_validate(void)
{	
	  return csboot_app1_is_valid();
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_app2_validate App2区域数据是否有效判断
 * @param         NA
 * @return        bool  
 * @exception 		NA
 * @property ：		boot 是否有效判断
—————————————————————————————————————————————————————————————————————————————————*/
bool csboot_app2_validate(void)
{	
	  return csboot_app2_is_valid();
}

#if	CSBOOT_CONFIG_FORCE_BOOT_ENABLE	
bool csboot_app_boot_is_forced(void)
{
	return hal_boot_pin_asserted();
}
#endif

#if	CSBOOT_CONFIG_DELAY_BOOT_ENABLE	

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         hal_timeout_enable 硬件定时器使能
 * @param         NA
 * @return        NA  
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
void hal_timeout_enable(void)
{
	timeout = CSBOOT_DELAY_BOOT_TIMEOUT;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         hal_timeout_enable 硬件定时器失能
 * @param         NA
 * @return        NA  
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
void hal_timeout_disable(void)
{
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
	timeout = 0xFFFFFFFF;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         hal_is_timeout 硬件定时器超时
 * @param         NA
 * @return        uint8_t 超时状态  
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t hal_is_timeout(void)
{
    if(timeout != 0)
    {
        return 0;
    }	
    
    return 1;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         SysTick_Handler 硬件定时器回调处理
 * @param         NA
 * @return        NA
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
void SysTick_Handler(void)
{
    HAL_IncTick();
    if (timeout != 0)
    { 
        timeout--;
    }
}

#endif
