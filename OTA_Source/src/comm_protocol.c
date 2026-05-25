/** ——————————————————————————————————————————————————————————————————————————————
 * @brief comm_protocol 通信协议处理
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  解析处理SOC发送的数据
—————————————————————————————————————————————————————————————————————————————————*/
#include "comm_protocol.h"
#include "mem_interface.h"
#include "app_manager.h"
#include "crc.h"
#include "cs32l010_starterkit.h"

#define PROTOCOL_LOG_ENABLE         0

#define HAL_DELAY_TIME_100MS       100
#define SYSTICK_INTERVAL_TIME      10000

#define COMM_RX_BUF_MAX_LEN        600 

#define CS32L010_BOOT_READ_SECTOR_LEN     (0x200)

uint8_t comm_cmd_intepreter(void);
uint16_t comm_checksum_cal(uint8_t *data, uint32_t len);
error_status_t comm_packet_check(comm_packet_t *packet);

#define COMM_CMD_NUM            (sizeof(cmd_table)/sizeof(cmd_table[1]))

bool comm_rx_data_erro_flag = false;
uint8_t  commstatus = 0;
uint16_t rx_counter = 0;
uint16_t tx_counter = 0;
uint32_t rx_data_erro_tmr = 0;
bool Flash_User_Boot_State_Flag = false;
static uint8_t comm_rx_buffer[COMM_RX_BUF_MAX_LEN] = {0};
static uint8_t comm_rx_erro_cnt = 0;
Boot_Satrt_App_Addr_u Flash_Read_Addr_Data;

extern uint8_t int_src_set[8];

comm_packet_t rx_packet = {0};
comm_packet_t tx_packet = {0};

comm_cmd_t cmd_table[] =
{
    {0x22, NO_PROTECTED, cmd_write_memory},             //写入Flash数据
    {0x24, NO_PROTECTED, cmd_write_memory_finally},     //写入最后Flash
};

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_process 通信数据处理
 * @param         NA
 * @return        uint8_t 通信状态  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t comm_process(void)
{
    uint8_t ret = RET_UNVALID_CMD;

    if (commstatus & COMM_RX_COMPLETED)    	
    {
        rx_counter = 0;
		tx_counter = 0;
        commstatus = 0; 				
        ret = comm_cmd_intepreter();
    }
	
    return ret;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_cmd_intepreter 数据cmd处理函数
 * @param         NA
 * @return        uint8_t 通信状态  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t comm_cmd_intepreter(void)
{
	uint8_t i = 0;
    uint8_t ret = RET_UNVALID_CMD;
	
    for(i = 0; i < COMM_CMD_NUM; i++)
    {
        if(rx_packet.cmd == cmd_table[i].code)
        {
            ret = cmd_table[i].pfunc();                   
			break;
        }
    }

    if (Boot_Commu_Type == UART_COMM_TYPE)
    {
        comm_transmit_bytes(int_src_set, 8);
    }
	return ret;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_para_init 通信参数初始化
 * @param         NA
 * @return        NA
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
void comm_para_init(void)
{
    rx_counter = 0;
    tx_counter = 0;
    commstatus = 0;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_copy_flash2_memory_to_flash1 拷贝数据
 * @param         NA
 * @return        NA  
 * @exception 	  NA
 * @property ：	  从flash2区域数据拷贝到flash1区域
—————————————————————————————————————————————————————————————————————————————————*/
void comm_copy_flash2_memory_to_flash1(void)
{
    uint8_t FLASH1_Data[CS32L010_BOOT_READ_SECTOR_LEN] = {0};

    for (int i = IAP_FLASH_1_BEGAIN_ADDR; i < IAP_FLASH_1_END_ADDR; i += CS32L010_BOOT_ERASE_SECTOR_LEN)
    {
        csboot_mi_page_erase(i);
    }

    for (int i = 0; i < 52; i++)
    {
        csboot_mi_bytes_read(IAP_FLASH_2_BEGAIN_ADDR + (i*CS32L010_BOOT_READ_SECTOR_LEN), FLASH1_Data, CS32L010_BOOT_READ_SECTOR_LEN);
        csboot_mi_bytes_write(IAP_FLASH_1_BEGAIN_ADDR + (i*CS32L010_BOOT_READ_SECTOR_LEN), &FLASH1_Data[0], CS32L010_BOOT_READ_SECTOR_LEN);
    }
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_rx_callback 通信接收数据处理
 * @param         data 接收数据
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信接收数据处理
—————————————————————————————————————————————————————————————————————————————————*/
void comm_rx_callback(uint8_t data)
{
    comm_rx_buffer[rx_counter] = data;

    if (rx_counter == 0)			    
    {
        if (data != COMM_PACKET_HEAD)   
        {
            commstatus |= COMM_ERROR;   
            tx_packet.ack =  RESPONSE_PACKET_HEAD_ERROR;   
        }
        rx_packet.head = data;	
    }
    else if (rx_counter == 1)		    
    {
        if ((data < SubBoard_OTA_CMD_START) && (data >= SubBoard_OTA_CMD_GET_VERSION))
        {
            commstatus |= COMM_ERROR;   
            tx_packet.ack =  RESPONSE_PACKET_CMD_ERROR;     
        }
        rx_packet.cmd = data;           
    }
    else if (rx_counter == 2)		    
    {
        rx_packet.index = data;
    }           
    else if (rx_counter == 3)		    
    {
        rx_packet.len = data;     
    }
    else if (rx_counter == 4)		    
    {
        rx_packet.len |= (data << 8); 
    }
    else if (rx_counter < (rx_packet.len + 5))              
    {
        rx_packet.payload[rx_counter-5] = data;				
    }
    else if (rx_counter == (rx_packet.len + 5))             
    {
        rx_packet.checksum = data;	
    }
    else if (rx_counter == (rx_packet.len + 6))             
    {
        rx_packet.checksum += (data << 8);	
        /* Calculate checksum and compare with received */
        if (rx_packet.checksum == comm_checksum_cal(comm_rx_buffer, rx_packet.len + 5))
        {
            comm_rx_erro_cnt = 0;
            commstatus |= COMM_RX_COMPLETED;
        }
        else
        {
            commstatus |= COMM_ERROR;  
            tx_packet.ack =  RESPONSE_PACKET_CHECKSUM_ERROR;
        }
    }
    if (commstatus & COMM_ERROR)                            
    {
        uint16_t Crc16 = 0;

        if (rx_packet.cmd != SubBoard_OTA_CMD_GET_VERSION)
        {
            int_src_set[1] = rx_packet.cmd + 1;
            int_src_set[2] = rx_packet.index;
            int_src_set[5] = COMM_ERROR;
            Crc16 = comm_checksum_cal(int_src_set, 6);
            int_src_set[6] = (Crc16 & 0xFF00) >> 8;
            int_src_set[7] = Crc16 & 0xFF;
        }
        commstatus = 0;
		tx_packet.len = 0;
        rx_counter = 0;

        if (comm_rx_data_erro_flag == false)
        {
            comm_rx_data_erro_flag = true;
        }
        comm_rx_erro_cnt++;
        // LOG_PRINT(PROTOCOL_LOG_ENABLE, "commstatus COMM_ERROR %d\n", data);
    }
    else
    {
        rx_counter++;
    }
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_rx_data_erro_callback 通信接收错误数据处理
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信接收错误数据处理
—————————————————————————————————————————————————————————————————————————————————*/
void comm_rx_data_erro_callback(void)
{
    if (comm_rx_data_erro_flag == true)
    {
        if (++rx_data_erro_tmr > SYSTICK_INTERVAL_TIME)
        {
            rx_data_erro_tmr = 0;
            comm_rx_data_erro_flag = false;
            LOG_PRINT(PROTOCOL_LOG_ENABLE, "comm_rx_erro_cnt %d\n", comm_rx_erro_cnt);
            if (comm_rx_erro_cnt <= 25)
            {
                comm_rx_erro_cnt = 0;
                // 收到下面数据表示SOC通过IIC口发送的数据，boot要配置为IIC
                if (Boot_Commu_Type != IIC_COMM_TYPE)
                {
                    I2C_Init();
                    Boot_Commu_Type = IIC_COMM_TYPE;
                    Csboot_Para.Boot_OTA_Communication_Type.Byte.Type = FLASH_USER_BOOT_COMMUNICATION_IIC;
                    LOG_PRINT(PROTOCOL_LOG_ENABLE, "HAL_I2C_ReloadInit \n");
                }
            }
        }
    }
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_packet_check 通信数据包校验
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信数据包校验
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t comm_packet_check(comm_packet_t *packet)
{	
	error_status_t status = SUCCESS;

#if CSBOOT_CONFIG_CHECKSUM_LEVEL	!= 0

	uint16_t temp = comm_checksum_cal(packet->payload, packet->len);
	
	if(temp != packet->checksum)
	{
		status = ERROR;
	}
#endif	
	
	return status;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_checksum_cal 通信checksum校验
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信checksum校验
—————————————————————————————————————————————————————————————————————————————————*/
uint16_t comm_checksum_cal(uint8_t *data, uint32_t len)
{
	uint16_t checksum = 0;

#if CSBOOT_CONFIG_CHECKSUM_LEVEL	== 1	//<! sum check
	for(uint8_t i = 0; i < len; i++)
	{
	 	checksum += data[i];
	}
#elif CSBOOT_CONFIG_CHECKSUM_LEVEL	== 2	//<! crc16 check
	checksum = crc16_calculate(data, len);
#endif	
	
	return checksum;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         cmd_write_memory 写Flash数据
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t cmd_write_memory(void)
{
	uint16_t datalen = 0;	
    uint32_t addr = 0;
    uint16_t Crc16 = 0;

	if (Csboot_Para.Boot_Satrt_OTA_Addr_Cur == FLASH_USER_BOOT_APP_JUMP2)
    {
        datalen = rx_packet.len;		
        addr = (rx_packet.index * datalen)  +  IAP_FLASH_2_BEGAIN_ADDR;
    }

	if (MEM_ADDR_IN_RANGE(addr))
	{
        if(csboot_mi_bytes_write(addr, &rx_packet.payload[0], datalen) != SUCCESS) 
        {
            int_src_set[1] = SubBoard_OTA_CMD_INDEX_ACK;
            int_src_set[2] = rx_packet.index;
            int_src_set[5] = RESPONSE_CMD_FAILED;
            Crc16 = comm_checksum_cal(int_src_set, 6);
            int_src_set[6] = (Crc16 & 0xFF00) >> 8;
            int_src_set[7] = Crc16 & 0xFF;
        }
        else
        {
            int_src_set[1] = SubBoard_OTA_CMD_INDEX_ACK;
            int_src_set[2] = rx_packet.index;
            int_src_set[5] = RESPONSE_CMD_SUCCESS;
            Crc16 = comm_checksum_cal(int_src_set, 6);
            int_src_set[6] = (Crc16 & 0xFF00) >> 8;
            int_src_set[7] = Crc16 & 0xFF;
            hal_timeout_enable();               // 使能定时器超时
        }

	}
	else
	{
        int_src_set[1] = SubBoard_OTA_CMD_INDEX_ACK;
        int_src_set[2] = rx_packet.index;
		int_src_set[5] = RESPONSE_CMD_INVALID_PARAM;
        Crc16 = comm_checksum_cal(int_src_set, 6);
        int_src_set[6] = (Crc16 & 0xFF00) >> 8;
        int_src_set[7] = Crc16 & 0xFF;
	}
	
	return RET_OK;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         cmd_write_memory_finally 写最后一包Flash数据
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t cmd_write_memory_finally(void)
{
    uint16_t Crc16 = 0;	

    if (Boot_Commu_Type == IIC_COMM_TYPE)
    {
        int_src_set[1] = SubBoard_OTA_CMD_LAST_ACK;
        int_src_set[2] = rx_packet.index;
        int_src_set[5] = RESPONSE_CMD_SUCCESS;
        Crc16 = comm_checksum_cal(int_src_set, 6);
        int_src_set[6] = (Crc16 & 0xFF00) >> 8;
        int_src_set[7] = Crc16 & 0xFF;
    }
    else if (Boot_Commu_Type == UART_COMM_TYPE)   
    {
        int_src_set[1] = SubBoard_OTA_CMD_LAST_ACK;
        int_src_set[2] = rx_packet.index;
        int_src_set[5] = RESPONSE_CMD_SUCCESS;
        Crc16 = comm_checksum_cal(int_src_set, 6);
        int_src_set[6] = (Crc16 & 0xFF00) >> 8;
        int_src_set[7] = Crc16 & 0xFF;
        comm_transmit_bytes(int_src_set, 8);
    }

    comm_copy_flash2_memory_to_flash1();

    if (Csboot_Para.Boot_Satrt_App_Addr.Byte.App_Addr != FLASH_USER_BOOT_APP_JUMP1)
    {
        csboot_mi_page_erase(USER_BOOT_SAVE_DATA_BLOCK_ADDR);
        Csboot_Para.Boot_Satrt_App_Addr.Byte.App_Addr = FLASH_USER_BOOT_APP_JUMP1;
        Csboot_Para.Boot_Satrt_App_Addr.Byte.OTA_Flag = FLASH_USER_BOOT_EXIT_OTA;
        csboor_mi_user_data_write(FLASH_ENTER_BOOT_STATE, Csboot_Para.Boot_Satrt_App_Addr.Data);
        csboor_mi_user_data_write(FLASH_OTA_COMMUNICATION_STATE, Csboot_Para.Boot_OTA_Communication_Type.Data);
    }
    HAL_Delay(HAL_DELAY_TIME_100MS);
    NVIC_SystemReset();
    // Jumpto_APP(Csboot_Para.Boot_Satrt_OTA_Addr_Cur);
    return RET_OK;
}
 
void (*pIapFun)(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         Jumpto_APP 跳转到App应用
 * @param         Jump_Addr 跳转App区域地址 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
void Jumpto_APP(uint8_t Jump_Addr)
{
    int IapJumpAddr;
    int IapSpInitVal;
    
    hal_timeout_disable();
    HAL_NVIC_DisableIRQ(UART1_IRQn);  
    __HAL_RCC_GPIOA_CLK_DISABLE();
    __HAL_RCC_GPIOB_CLK_DISABLE();
    __HAL_RCC_GPIOC_CLK_DISABLE();
    __HAL_RCC_GPIOD_CLK_DISABLE();

    csboor_mi_user_data_read(FLASH_ENTER_BOOT_STATE, Flash_Read_Addr_Data.Data);

    if (Flash_Read_Addr_Data.Byte.App_Addr != Jump_Addr) 
    {
        csboot_mi_page_erase(USER_BOOT_SAVE_DATA_BLOCK_ADDR);
        Csboot_Para.Boot_Satrt_App_Addr.Byte.App_Addr = Jump_Addr;
        Csboot_Para.Boot_Satrt_App_Addr.Byte.OTA_Flag = FLASH_USER_BOOT_EXIT_OTA;
        csboor_mi_user_data_write(FLASH_ENTER_BOOT_STATE, Csboot_Para.Boot_Satrt_App_Addr.Data);
        csboor_mi_user_data_write(FLASH_OTA_COMMUNICATION_STATE, Csboot_Para.Boot_OTA_Communication_Type.Data);
    }

    IapSpInitVal = *(int *)IAP_FLASH_1_BEGAIN_ADDR;
    IapJumpAddr = *(int *)(IAP_FLASH_1_BEGAIN_ADDR + 4);

    __set_MSP (IapSpInitVal);
    pIapFun = (void (*)(void))IapJumpAddr;
    (*pIapFun) ();
}

