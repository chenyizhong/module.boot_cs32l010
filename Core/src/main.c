/** ——————————————————————————————————————————————————————————————————————————————
 * @brief main 主函数
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property 通信方式配置、OTA升级处理
—————————————————————————————————————————————————————————————————————————————————*/
/* Includes ------------------------------------------------------------------*/
#include "main.h"

#define MAIN_LOG_ENABLE         0

csboot_para_t Csboot_Para;
Boot_Communication_Type_e Boot_Commu_Type = UART_COMM_TYPE;

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       main 主函数
 * @param       NA
 * @return      int
 * @exception   NA
 * @property ： 通信方式配置、OTA升级处理
—————————————————————————————————————————————————————————————————————————————————*/
int main(void)
{
    LOG_PRINT(MAIN_LOG_ENABLE, "APP Start \n");
    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();
    HAL_ResumeTick();
    /* Configure the system clock to HIRC 24MHz*/
    SystemClock_Config();
    // 看门狗初始化
    IwdgClock_Config();
	Iwdg_Init();

    // 读取MCU跟SOC通信方式标志
    csboor_mi_user_data_read(FLASH_OTA_COMMUNICATION_STATE, Csboot_Para.Boot_OTA_Communication_Type.Data);
    LOG_PRINT(MAIN_LOG_ENABLE, "Boot_OTA_Communication_Type %d \n", Csboot_Para.Boot_OTA_Communication_Type.Byte.Type);

    if (Csboot_Para.Boot_OTA_Communication_Type.Byte.Type == FLASH_USER_BOOT_COMMUNICATION_UART)
    {
        Uart_Init();
        Boot_Commu_Type = UART_COMM_TYPE;
        LOG_PRINT(MAIN_LOG_ENABLE, "UART INIT \n");
    }
    else if (Csboot_Para.Boot_OTA_Communication_Type.Byte.Type == FLASH_USER_BOOT_COMMUNICATION_IIC)
    {   
        I2C_Init();
        Boot_Commu_Type = IIC_COMM_TYPE;
        LOG_PRINT(MAIN_LOG_ENABLE, "I2C INIT \n");
    }   
    else
    {
        // 初次上电默认UART通信
        Csboot_Para.Boot_OTA_Communication_Type.Byte.Type = FLASH_USER_BOOT_COMMUNICATION_UART;
        Uart_Init();
        Boot_Commu_Type = UART_COMM_TYPE;
        LOG_PRINT(MAIN_LOG_ENABLE, "UART Default INIT \n");
    }

    // 读取MCU APP开始区域和OTA开始标志
    csboor_mi_user_data_read(FLASH_ENTER_BOOT_STATE, Csboot_Para.Boot_Satrt_App_Addr.Data);
    LOG_PRINT(MAIN_LOG_ENABLE, "Boot_Satrt_App_Addr.App_Addr %d \n", Csboot_Para.Boot_Satrt_App_Addr.Byte.App_Addr);
    LOG_PRINT(MAIN_LOG_ENABLE, "Boot_Satrt_App_Addr.OTA_Flag %d \n", Csboot_Para.Boot_Satrt_App_Addr.Byte.OTA_Flag);

    // 当从APP跳转到Boot后OTA处理过程
    if (Csboot_Para.Boot_Satrt_App_Addr.Byte.OTA_Flag == FLASH_USER_BOOT_START_OTA)
    {
        // 清除OTA开始标志
        csboot_mi_page_erase(USER_BOOT_SAVE_DATA_BLOCK_ADDR);
        Csboot_Para.Boot_Satrt_App_Addr.Byte.OTA_Flag = FLASH_USER_BOOT_EXIT_OTA;
        csboor_mi_user_data_write(FLASH_ENTER_BOOT_STATE, Csboot_Para.Boot_Satrt_App_Addr.Data);
        csboor_mi_user_data_write(FLASH_OTA_COMMUNICATION_STATE, Csboot_Para.Boot_OTA_Communication_Type.Data);

        if (Csboot_Para.Boot_Satrt_App_Addr.Byte.App_Addr == FLASH_USER_BOOT_APP_JUMP1)
        {
            for (int i = IAP_FLASH_2_BEGAIN_ADDR; i < IAP_FLASH_2_END_ADDR; i += CS32L010_BOOT_ERASE_SECTOR_LEN)
            {
                csboot_mi_page_erase(i);
            }
            Csboot_Para.Boot_Satrt_App_Addr_Cur = FLASH_USER_BOOT_APP_JUMP1;
            Csboot_Para.Boot_Satrt_OTA_Addr_Cur = FLASH_USER_BOOT_APP_JUMP2;
        }
    }
    else
    {
        // 校验APP区域bin文件内容是否正确
        if (csboot_app1_validate() != false) 
        {   
            Jumpto_APP(FLASH_USER_BOOT_APP_JUMP1);
        }
        else if (csboot_app2_validate() != false) 
        {   
            comm_copy_flash2_memory_to_flash1(); //将第二片区域拷贝到第一片区域
            NVIC_SystemReset(); //MCU重启
        }
        else
        {
            // APP区域程序校验错误时擦除该区域等待OTA
            for (int i = IAP_FLASH_1_BEGAIN_ADDR; i < IAP_FLASH_1_END_ADDR; i += CS32L010_BOOT_ERASE_SECTOR_LEN)
            {
                csboot_mi_page_erase(i);
            }

            for (int i = IAP_FLASH_2_BEGAIN_ADDR; i < IAP_FLASH_2_END_ADDR; i += CS32L010_BOOT_ERASE_SECTOR_LEN)
            {
                csboot_mi_page_erase(i);
            }
            Csboot_Para.Boot_Satrt_App_Addr_Cur = FLASH_USER_BOOT_APP_JUMP1;
            Csboot_Para.Boot_Satrt_OTA_Addr_Cur = FLASH_USER_BOOT_APP_JUMP2;
        }
    }

    hal_timeout_disable();

    while (1) 
    {
        comm_process();               // <! Polls and process command 轮询和进程命令

        // OTA升级过程中超时没有收到数据
        if (hal_is_timeout() == 1)
        {
            NVIC_SystemReset(); //MCU重启
        }
        // 当进行OTA升级时，判断接收数据是否正确，切换MCU通信方式，当在UART时收到错误数据，切换为IIC通信接收数据
        comm_rx_data_erro_callback();
        // 看门狗喂狗
        HAL_IWDG_Refresh(&iwdg_test);
    }
}







