
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief main 头文件
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property 通信方式配置、OTA升级处理
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "cs32l010_hal.h"
#include "cs32l010_it.h"

#include "stdbool.h"

#include "log_config.h"
#include "systemClock.h"
#include "i2c_config.h"
#include "uart_config.h"

#include "comm_protocol.h"
#include "app_manager.h"
#include "mem_interface.h"
#include "iwdg.h"

// TinyMCU跟SOC的通信方式
typedef enum
{
    UART_COMM_TYPE,
    IIC_COMM_TYPE,
}Boot_Communication_Type_e;

// 读取TinyMCU通信类型标志
typedef union 
{
    uint8_t Data[4];
    struct
    {
        uint8_t  Type;        //通信类型
        uint8_t  reserve[3];  //保留
    }Byte;
}Boot_OTA_Communication_Type_u;

// 读取TinyMCU App标志
typedef union 
{
    uint8_t Data[4];
    struct
    {
        uint8_t  App_Addr;      //App地址
        uint8_t  OTA_Flag;      //OTA标志
        uint8_t  reserve[2];    //保留
    }Byte;
}Boot_Satrt_App_Addr_u;

typedef struct 
{
    uint8_t Boot_Satrt_OTA_Addr_Cur;                            //当前Boot要OTA区域地址
    uint8_t Boot_Satrt_App_Addr_Cur;                            //当前Boot要App区域地址
    Boot_Satrt_App_Addr_u Boot_Satrt_App_Addr;                  //读取TinyMCU App数组
    Boot_OTA_Communication_Type_u Boot_OTA_Communication_Type;  //读取TinyMCU通信类型数组
}csboot_para_t;

extern csboot_para_t Csboot_Para;
extern Boot_Communication_Type_e Boot_Commu_Type;
#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

