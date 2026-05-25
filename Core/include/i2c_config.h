/** ——————————————————————————————————————————————————————————————————————————————
 * @brief i2c 硬件配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  i2c初始化、中断服务函数处理
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __IIC_CONFIG_H
#define __IIC_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif
/* -------------------------------Include-----------------------------------------*/
#include "main.h"

/* -------------------------------Variable-----------------------------------------*/
extern I2C_HandleTypeDef lcb_i2c;
extern bool I2c_RxData_Complete;
extern uint8_t int_src_set[8];

/* -------------------------------Functions----------------------------------------*/
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       I2C_Init 初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： I2C地址、从机模式、传输速率、中断配置
—————————————————————————————————————————————————————————————————————————————————*/
void I2C_Init(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       tx_CRC_callback SOC主机读取回调
 * @param       hi2c I2C配置句柄
 * @return      NA
 * @exception   NA
 * @property ： 发送SOC数据
—————————————————————————————————————————————————————————————————————————————————*/
void tx_CRC_callback(uint8_t *data);

#ifdef __cplusplus
}
#endif
#endif

