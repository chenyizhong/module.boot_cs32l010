/** ——————————————————————————————————————————————————————————————————————————————
 * @brief crc 通信数据校验
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  校验SOC发送的数据
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __CRC_H__
#define __CRC_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "user_config.h"

#define CRC16_POLY   0x1021

uint16_t crc16_calculate(uint8_t *data, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif 

