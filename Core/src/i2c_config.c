/** ——————————————————————————————————————————————————————————————————————————————
 * @brief i2c 硬件配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  i2c初始化、中断服务函数处理
—————————————————————————————————————————————————————————————————————————————————*/
#include "i2c_config.h"

#define IIC_LOG_ENABLE    0

I2C_HandleTypeDef lcb_i2c  = {0};

uint8_t tx_count = 0;
uint8_t rx_count = 0;
uint8_t int_src_set[8] = {0x51 ,0x23, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00};

bool I2c_RxData_Complete = false;

void I2C_IRQ_Config();
void tx_CRC_callback(uint8_t *data);

#define LCB_DEVICE_ADDRESS      0x51
#define UCB_COMMS_I2C_SPEED     100

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       HAL_I2C_ReloadInit 硬件配置初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： I2C口配置
—————————————————————————————————————————————————————————————————————————————————*/
void HAL_I2C_ReloadInit(void)
{
    __HAL_RCC_I2C_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef gpioi2c = {0};

    // SDA
    gpioi2c.Pin              = GPIO_PIN_1; // GPIO选择
	gpioi2c.Mode             = GPIO_MODE_AF; // 复用功能
	gpioi2c.OpenDrain        = GPIO_OPENDRAIN;  // 开漏输出
	gpioi2c.Debounce.Enable  = GPIO_DEBOUNCE_DISABLE; // 禁止输入去抖动
	gpioi2c.SlewRate         = GPIO_SLEW_RATE_HIGH; // 电压转换速率
	gpioi2c.DrvStrength      = GPIO_DRV_STRENGTH_HIGH; // 驱动强度
	gpioi2c.Pull             = GPIO_PULLUP; // 上拉
	gpioi2c.Alternate 		 = GPIO_AF4_I2C_SDA; // 端口复用
	HAL_GPIO_Init(GPIOA, &gpioi2c);
	
    // SCL
    gpioi2c.Pin              = GPIO_PIN_2; // GPIO选择
	gpioi2c.Mode             = GPIO_MODE_AF; // 复用功能
	gpioi2c.OpenDrain        = GPIO_OPENDRAIN;  // 开漏输出
	gpioi2c.Debounce.Enable  = GPIO_DEBOUNCE_DISABLE; // 禁止输入去抖动
	gpioi2c.SlewRate         = GPIO_SLEW_RATE_LOW; // 电压转换速率
	gpioi2c.DrvStrength      = GPIO_DRV_STRENGTH_LOW; // 驱动强度
	gpioi2c.Pull             = GPIO_PULLUP; // 上拉
	gpioi2c.Alternate 		 = GPIO_AF4_I2C_SCL; // 端口复用
	HAL_GPIO_Init(GPIOA, &gpioi2c);
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       I2C_Init 初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： I2C地址、从机模式、传输速率
—————————————————————————————————————————————————————————————————————————————————*/
void I2C_Init(void)
{
    HAL_I2C_ReloadInit();
    
    /*set init handle*/
    lcb_i2c.Instance    		= I2C;
    lcb_i2c.Init.master 		= I2C_MASTER_MODE_DISABLE; 	    // 主机模式禁止
    lcb_i2c.Init.slave  		= I2C_SLAVE_MODE_ENABLE;   	    // 从机模式使能
    lcb_i2c.Mode        		= HAL_I2C_MODE_SLAVE;      	    // 从机模式
    lcb_i2c.Init.slaveAddr 	    = (LCB_DEVICE_ADDRESS);         // 从机地址

    lcb_i2c.Init.broadack   	= I2C_BROAD_ACK_DISABLE; 	    // 广播地址应答禁止
    lcb_i2c.Init.speedclock 	= UCB_COMMS_I2C_SPEED;        	// I2C传输速率
    lcb_i2c.State           	= HAL_I2C_STATE_RESET;   	    // I2C状态重置

    HAL_I2C_Init(&lcb_i2c);
    I2C_IRQ_Config();
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       I2C_IRQ_Config 初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 中断配置
—————————————————————————————————————————————————————————————————————————————————*/
void I2C_IRQ_Config(void)
{
    HAL_NVIC_SetPriority(I2C_IRQn, PRIORITY_HIGHEST);
    HAL_NVIC_EnableIRQ(I2C_IRQn);
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       HAL_I2C_SlaveCallback I2C中断回调函数
 * @param       hi2c I2C配置句柄
 * @return      NA
 * @exception   NA
 * @property ： 处理SOC发送的数据
—————————————————————————————————————————————————————————————————————————————————*/
void HAL_I2C_SlaveCallback(I2C_HandleTypeDef *hi2c)
{
    uint32_t i2c_flag = 0XFF;
    uint8_t temp;

    LOG_PRINT(IIC_LOG_ENABLE, "I2C_IRQHandler\n");
    HAL_NVIC_DisableIRQ(I2C_IRQn);
    HAL_I2C_Wait_Flag(hi2c, &i2c_flag);

    switch (i2c_flag) {
        case I2C_FLAG_SLAVE_RX_SLAW_ACK:
            comm_para_init();
            break;
        case I2C_FLAG_SLAVE_RX_SDATA_ACK:
            temp = hi2c->Instance->DATA; 	
            LOG_PRINT(IIC_LOG_ENABLE, "I2C_FLAG_SLAVE_RX_SDATA_ACK: %d\n", temp);
            comm_rx_callback(temp);
            break;
        case I2C_FLAG_SLAVE_TX_SLAW_ACK: 	
            tx_count = 0;
            tx_CRC_callback(&temp);
            HAL_I2C_Send_Byte(hi2c, temp); 	
            break;
        case I2C_FLAG_SLAVE_TX_DATA_NOACK:
        case I2C_FLAG_SLAVE_TX_DATA_ACK: 	
            tx_CRC_callback(&temp);
            HAL_I2C_Send_Byte(hi2c, temp); 
            break;
        default:
            break;
    }
    i2c_flag = 0XFF;
    HAL_I2C_ACK_Config(hi2c, ENABLE);
    HAL_I2C_Clear_Interrupt_Flag(hi2c);
    NVIC_ClearPendingIRQ(I2C_IRQn);
    HAL_NVIC_EnableIRQ(I2C_IRQn);
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       tx_CRC_callback SOC主机读取回调
 * @param       hi2c I2C配置句柄
 * @return      NA
 * @exception   NA
 * @property ： 发送SOC数据
—————————————————————————————————————————————————————————————————————————————————*/
void tx_CRC_callback(uint8_t *data)
{
    if (tx_count < sizeof(int_src_set)) {
        *data = int_src_set[tx_count];
        tx_count++;
    } else {
        tx_count = 0;
    }
}


