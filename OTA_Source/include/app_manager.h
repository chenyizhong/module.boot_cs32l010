/** ——————————————————————————————————————————————————————————————————————————————
 * @brief app_manager.c
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  读取APP bin文件校验
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __APP_MANAGER_H__
#define __APP_MANAGER_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "user_config.h"
#include "mem_interface.h"

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_app1_validate App1区域数据是否有效判断
 * @param         NA
 * @return        bool  
 * @exception       NA
 * @property ：		boot 是否有效判断
—————————————————————————————————————————————————————————————————————————————————*/
bool csboot_app1_validate(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_app2_validate App2区域数据是否有效判断
 * @param         NA
 * @return        bool  
 * @exception 		NA
 * @property ：		boot 是否有效判断
—————————————————————————————————————————————————————————————————————————————————*/
bool csboot_app2_validate(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         hal_is_timeout 硬件定时器超时
 * @param         NA
 * @return        uint8_t 超时状态  
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t hal_is_timeout(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         hal_timeout_enable 硬件定时器使能
 * @param         NA
 * @return        NA  
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
void hal_timeout_enable(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         hal_timeout_enable 硬件定时器失能
 * @param         NA
 * @return        NA  
 * @exception 		NA
 * @property ：		
—————————————————————————————————————————————————————————————————————————————————*/
void hal_timeout_disable(void);

#ifdef __cplusplus
}
#endif

#endif 
