/** ——————————————————————————————————————————————————————————————————————————————
 * @brief log 打印配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property 
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef LOG_CONFIG_H
#define LOG_CONFIG_H

#include "SEGGER_RTT.h"

// 全局调试开关
#define LOG_ENABLE                 1


// 调试打印宏
#if LOG_ENABLE
    #define LOG_PRINT(module, fmt, ...) \
        do { \
            if (module) { \
                SEGGER_RTT_printf(0, fmt, ##__VA_ARGS__); \
            } \
        } while(0)
#else
    #define LOG_PRINT(module, fmt, ...) ((void)0)
#endif

#endif /* LOG_CONFIG_H */