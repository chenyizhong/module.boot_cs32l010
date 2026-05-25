/** ——————————————————————————————————————————————————————————————————————————————
 * @brief uart 硬件配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  uart初始化、中断服务函数处理
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __UART_CONFIG_H
#define __UART_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------Include-----------------------------------------*/
#include "main.h"

/* -------------------------------Define-----------------------------------------*/
#define UART0_RX_LEN                50

/* -------------------------------Struct-----------------------------------------*/
typedef struct
{
    bool Tx_Flag;
    bool Rx_Flag;
    bool Rx_Err_Flag;
    uint8_t Rx_data;
}Uart_TxRx_Handle_t;

/* -------------------------------Variable-----------------------------------------*/
extern UART_HandleTypeDef Uart1_Handle;
extern Uart_TxRx_Handle_t Uart_TxRx_Handle;

/* -------------------------------Functions----------------------------------------*/
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       Uart_Init 初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： UART 端口、波特率、校验位等配置
—————————————————————————————————————————————————————————————————————————————————*/
void Uart_Init(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       comm_transmit_bytes 初始化
 * @param       data 发送数据
 * @param       len 发送数据长度
 * @return      NA
 * @exception   NA
 * @property ： 
—————————————————————————————————————————————————————————————————————————————————*/
void comm_transmit_bytes(uint8_t *data, uint32_t len);

#ifdef __cplusplus
}
#endif
#endif

