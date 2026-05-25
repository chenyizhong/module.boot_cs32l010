/** ——————————————————————————————————————————————————————————————————————————————
 * @brief mem_interface Flash区域操作
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  擦、写、读Flash区域
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __MEM_INTERFACE_H__
#define __MEM_INTERFACE_H__

#include "user_config.h"

#define MEM_APP_SECTOR_SIZE				    (512)
#define MEM_APP_START_ADDR				    ((uint32_t)0x08000000)
#define MEM_APP_END_ADDR				      ((uint32_t)0x08003DFF)

#define IAP_FLASH_1_BEGAIN_ADDR	      ((uint32_t)0x00003000)  // 中断向量表偏移地址，APP起始地址 12K 需要与ld文件中FLASH的LENGTH保持一致
#define IAP_FLASH_1_END_ADDR		      ((uint32_t)0x00009800)  // flash1 大小 26k

#define IAP_FLASH_2_BEGAIN_ADDR	      ((uint32_t)0x00009800)  // 中断向量表偏移地址，APP起始地址 12K 需要与ld文件中FLASH的LENGTH保持一致
#define IAP_FLASH_2_END_ADDR		      ((uint32_t)0x00010000)  // flash2 大小 26k

#define CS32L00F8_RAM_BEGAIN_ADDR     ((uint32_t)0x20000000)  // ram 起始地址
#define CS32L00F8_RAM_END_ADDR        ((uint32_t)0x20001000)  // ram 结束地址

// 判断当前地址是否在ram中
#define MEM_ADDR_IN_RAM(addr)			    (((addr) >= CS32L00F8_RAM_BEGAIN_ADDR) && ((addr) < CS32L00F8_RAM_END_ADDR))
// 判断当前地址是否在flash中
#define MEM_ADDR_IN_FLASH1(addr)		    (((addr) >= IAP_FLASH_1_BEGAIN_ADDR) && ((addr) < IAP_FLASH_1_END_ADDR))
#define MEM_ADDR_IN_FLASH2(addr)		    (((addr) >= IAP_FLASH_2_BEGAIN_ADDR) && ((addr) < IAP_FLASH_2_END_ADDR))
// 判断地址范围
#define MEM_ADDR_IN_RANGE(addr)		    (MEM_ADDR_IN_FLASH1(addr)) || (MEM_ADDR_IN_FLASH2(addr))

#define CS32L010_BOOT_ERASE_SECTOR_LEN      (uint32_t)(0x200)       // OTA 擦除区块 flash擦除以1K为单位


// 用户数据存储
typedef enum
{
  FLASH_ENTER_BOOT_STATE  = 0,        // 进入bootloader状态
  FLASH_OTA_COMMUNICATION_STATE = 1,  // FALSH OTA 升级通讯方式IIC或者UART
}mem_user_data_e;

// 用户数据存储
typedef enum
{
  FLASH_USER_BOOT_APP_TURN_ON  = 0x00, // 进入boot 开机方式
  FLASH_USER_BOOT_APP_JUMP1    = 0x01, // 进入boot APP跳转方式,从第一块区域进入
  FLASH_USER_BOOT_APP_JUMP2    = 0x02, // 进入boot APP跳转方式,从第二块区域进入
  FLASH_USER_BOOT_APP_NA       = 0xff, // 只有boot 运用
}mem_user_boot_data_e;

typedef enum
{
  FLASH_USER_BOOT_EXIT_OTA  = 0x00,   //退出OTA标志
  FLASH_USER_BOOT_START_OTA = 0x01,   //开始OTA标志
}mem_user_boot_ota_e;

// 用户数据存储
typedef enum
{
  FLASH_USER_BOOT_COMMUNICATION_UART  = 0x00,   //UART通信标志
  FLASH_USER_BOOT_COMMUNICATION_IIC   = 0x01,   //ICI通信标志
}mem_user_boot_communication_e;

typedef   ErrorStatus error_status_t;
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 			cs32l010 擦除 flash 块
 * @param addr 		擦除块地址
 * @return 			error_status_t 擦除状态
 * @exception 		NA
 * @property ：		cs32l010 擦除 flash 块
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_page_erase(uint32_t addr);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 			cs32l010 擦除 整个flash 块
 * @return 			NA
 * @exception 		NA
 * @property ：		cs32l010 擦除 整个flash 块
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_app_erase(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 			cs32l010 读取 flash 中的数据
 * @param addr 		读取地址 字节对齐 4 
 * @param data 		读取数据
 * @param len  		读取长度
 * @return 			error_status_t 读取状态
 * @exception 		NA
 * @property ：		cs32l010 读取 flash 中的数据
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_bytes_read(uint32_t addr, uint8_t* data, uint32_t len);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 			cs32l010 写入 flash 中的数据
 * @param addr 		写入地址 字节对齐 4 
 * @param data 		写入数据
 * @param len  		写入长度
 * @return 			error_status_t 写入状态
 * @exception 		NA
 * @property ：		cs32l010 写入 flash 中的数据
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_bytes_write(uint32_t addr, uint8_t* data, uint32_t len);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 					用户数据写入flash中
 * @param write_id  		写入数据id
 * @param data 				写入数据
 * @return error_status_t 	写入状态
 * @exception 				NA
 * @property ：				用户数据写入flash中
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboor_mi_user_data_write(mem_user_data_e write_id, uint8_t *data);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 					从flash中读取用户数据
 * @param write_id  		读取数据id
 * @param data 				读取数据
 * @return error_status_t 	读取状态
 * @exception 				NA
 * @property ：				从flash中读取用户数据
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboor_mi_user_data_read(mem_user_data_e read_id, uint8_t * data);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief 					从flash中读取用户数据Crc32校验
 * @param addr  		读取地址
 * @param data 				读取数据
 * @return error_status_t 	读取状态
 * @exception 				NA
 * @property ：				从flash中读取用户数据Crc32校验
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboor_mi_user_data_read_bin_crc32(uint32_t addr, uint8_t *data);

#endif 

