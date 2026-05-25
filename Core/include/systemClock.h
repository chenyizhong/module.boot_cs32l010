/** ——————————————————————————————————————————————————————————————————————————————
 * @brief systemClock 系统时钟配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __SYSTEMCLOCK_H
#define __SYSTEMCLOCK_H

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------Include-----------------------------------------*/
#include "main.h"

/* -------------------------------Functions-----------------------------------------*/
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       SystemClock_Config 系统时钟配置
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 系统时钟配置
—————————————————————————————————————————————————————————————————————————————————*/
void SystemClock_Config(void);

#ifdef __cplusplus
}
#endif
#endif

