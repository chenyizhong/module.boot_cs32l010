/** ——————————————————————————————————————————————————————————————————————————————
 * @brief comm_interface
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property 
—————————————————————————————————————————————————————————————————————————————————*/
#include "comm_interface.h"
extern I2C_HandleTypeDef i2c_test;


__weak void comm_start_callback(void) 
{
    //__USED(data);
}


__weak void comm_rx_callback(uint8_t data) 
{
    //__USED(data);
}

__weak void comm_tx_callback(uint8_t *data) 
{
    //__USED(data);
}



