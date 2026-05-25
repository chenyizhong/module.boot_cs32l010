/** ——————————————————————————————————————————————————————————————————————————————
 * @brief uart 硬件配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  uart初始化、中断服务函数处理
—————————————————————————————————————————————————————————————————————————————————*/
#include "uart_config.h"

UART_HandleTypeDef Uart1_Handle = {0};
Uart_TxRx_Handle_t Uart_TxRx_Handle;
static volatile uint8_t uart_send_flag = 0; 

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       HAL_UART_ReloadInit 硬件配置初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： UART口配置
—————————————————————————————————————————————————————————————————————————————————*/
void HAL_UART_ReloadInit(void)
{
	GPIO_InitTypeDef Uart1_GPIO_Init = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE(); // GPIO时钟使能
    /**GPIO Configuration:    
    PD6     ------> UART0_RXD
    PD5     ------> UART0_TXD
    */
    Uart1_GPIO_Init.Pin = GPIO_PIN_1; // GPIO选择
    Uart1_GPIO_Init.Mode = GPIO_MODE_AF; // 复用功能
    Uart1_GPIO_Init.OpenDrain = GPIO_PUSHPULL;	// 推挽输出
    Uart1_GPIO_Init.Debounce.Enable = GPIO_DEBOUNCE_DISABLE; // 禁止输入去抖动
    Uart1_GPIO_Init.SlewRate = GPIO_SLEW_RATE_HIGH; // 电压转换速率
    Uart1_GPIO_Init.DrvStrength = GPIO_DRV_STRENGTH_HIGH; // 驱动强度
    Uart1_GPIO_Init.Pull = GPIO_PULLUP;// 上拉
    Uart1_GPIO_Init.Alternate = GPIO_AF7_UART1_RXD; // 端口复用
    HAL_GPIO_Init(GPIOA, &Uart1_GPIO_Init);
		
    Uart1_GPIO_Init.Pin = GPIO_PIN_2;
    Uart1_GPIO_Init.Mode = GPIO_MODE_AF;
    Uart1_GPIO_Init.Alternate = GPIO_AF7_UART1_TXD;
    HAL_GPIO_Init(GPIOA, &Uart1_GPIO_Init);		
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       Uart_Init 初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： UART 端口、波特率、校验位等配置
—————————————————————————————————————————————————————————————————————————————————*/
void Uart_Init(void)
{
    HAL_UART_ReloadInit();

    __HAL_RCC_UART1_CLK_ENABLE();	
    
	Uart1_Handle.Instance = UART1; // UART0 
	Uart1_Handle.Init.BaudRate = 115200; // 波特率
	Uart1_Handle.Init.BaudDouble = UART_BAUDDOUBLE_ENABLE;// 双波特率使能
	Uart1_Handle.Init.WordLength = UART_WORDLENGTH_8B; //数据长度
	Uart1_Handle.Init.Parity = UART_PARITY_NONE; // 无校验
	Uart1_Handle.Init.Mode = UART_MODE_TX_RX; // 接收和发送使能 

	HAL_UART_Init(&Uart1_Handle);
    __HAL_UART_ENABLE_IT(&Uart1_Handle, UART_IT_TC | UART_IT_RXNE);
    HAL_NVIC_EnableIRQ(UART1_IRQn);
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       HAL_UART_ErrorCallback UART错误中断回调函数
 * @param       huart UART配置句柄
 * @return      NA
 * @exception   NA
 * @property ： 
—————————————————————————————————————————————————————————————————————————————————*/
 void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	huart->RxState = HAL_UART_STATE_READY;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       comm_transmit_bytes 初始化
 * @param       data 发送数据
 * @param       len 发送数据长度
 * @return      NA
 * @exception   NA
 * @property ： 
—————————————————————————————————————————————————————————————————————————————————*/
void comm_transmit_bytes(uint8_t *data, uint32_t len)
{
    uint16_t i = 0;
    UART1->INTCLR |= UART_INTSR_TI;
    for(i=0;i<len;i++)
    {
        UART1->SBUF = data[i];
        uart_send_flag = 1;
        while(uart_send_flag);
    }     
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       UART1_IRQHandler UART中断回调函数
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 处理SOC发送的数据
—————————————————————————————————————————————————————————————————————————————————*/
void UART1_IRQHandler(void)
{
    if(UART1->INTSR&UART_INTSR_TI)
    {
        UART1->INTCLR |= UART_INTSR_TI;
        Uart1_Handle.gState = HAL_UART_STATE_READY;
        uart_send_flag = 0;
    }
    if(UART1->INTSR&UART_INTSR_RI)
    {
        UART1->INTCLR |= UART_INTSR_RI;
        comm_rx_callback(UART1->SBUF);
        Uart1_Handle.gState = HAL_UART_STATE_READY;
    }
}

