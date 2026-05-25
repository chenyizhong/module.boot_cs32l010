/** ——————————————————————————————————————————————————————————————————————————————
 * @brief mem_interface Flash区域操作
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  擦、写、读Flash区域
—————————————————————————————————————————————————————————————————————————————————*/
#include "mem_interface.h"

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_mi_page_erase 擦除Flash页区域
 * @param         addr 擦除Flash起始地址 
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_page_erase(uint32_t addr)
{
	error_status_t error;
	FLASH_EraseInitTypeDef 	sFlashEraseInit;
    uint32_t uiErrorPage;

	/* Flash page erase from FLASH_PROGRAM_ADDRESS_START to FLASH_PROGRAM_ADDRESS_END*/
	sFlashEraseInit.TypeErase = FLASH_TYPEERASE_PAGES;	
	sFlashEraseInit.PageAddress = addr; 
	sFlashEraseInit.NbPages	=  1;
	if(HAL_FLASH_Erase(&sFlashEraseInit, &uiErrorPage) != HAL_OK)
	{
        error = ERROR;
	}
	else
	{
		error = SUCCESS;
	}
	return error;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_mi_app_erase 擦除Flash App区域数据
 * @param         NA
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_app_erase(void)
{
    uint32_t addr;

    for (addr = MEM_APP_START_ADDR; addr < MEM_APP_END_ADDR; addr += MEM_APP_SECTOR_SIZE)
    {
        if(csboot_mi_page_erase(addr) != SUCCESS)
		{
			return ERROR;
		}
    }
	
	return SUCCESS;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_mi_bytes_read 读取Flash App区域数据
 * @param         addr	读取地址
 * @param         data	读取数据
 * @param         len	读取长度
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_bytes_read(uint32_t addr, uint8_t* data, uint32_t len)
{
	uint32_t i = 0;
	for(i = 0; i < len; i++)
	{
		data[i] = *((uint8_t*)addr);
		addr++;
	}
	return SUCCESS;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboot_mi_bytes_write 写Flash App区域数据
 * @param         addr	读取地址
 * @param         data	读取数据
 * @param         len	读取长度
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboot_mi_bytes_write(uint32_t addr, uint8_t* data, uint32_t len)
{	
	uint32_t i = 0;
	uint32_t word = 0;
	
	for(i = 0; i < len; i++)
	{	
		if(MEM_ADDR_IN_RAM(addr))			// ram
		{			
			*((uint8_t*)addr) = data[i];
		}
		else								// flash
		{
			if(i%4 == 0)	// flash - only support word program
			{
				word = ((uint32_t)data[i+3]<<24) | ((uint32_t)data[i+2]<<16) | 
					 ((uint32_t)data[i+1]<<8) | ((uint32_t)data[i]);

				if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, word) != HAL_OK)
				{
					return ERROR;
				}
			}
		}
		addr++;		
	}	
	return SUCCESS;
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboor_mi_user_data_write 用户写Flash App区域数据
 * @param         write_id	写id地址
 * @param         data	写数据
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboor_mi_user_data_write(mem_user_data_e write_id, uint8_t *data)
{
	return csboot_mi_bytes_write(IAP_FLASH_1_BEGAIN_ADDR - 4 - (write_id * 4), data, 4);
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboor_mi_user_data_read 用户读Flash App区域数据
 * @param         write_id	读id地址
 * @param         data	读取数据
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboor_mi_user_data_read(mem_user_data_e read_id, uint8_t *data)
{
	return csboot_mi_bytes_read(IAP_FLASH_1_BEGAIN_ADDR - 4 - (read_id * 4), data, 4);
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         csboor_mi_user_data_read_bin_crc32 用户读Flash 校验区域数据
 * @param         addr	读地址
 * @param         data	读取数据
 * @return        error_status_t  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
error_status_t csboor_mi_user_data_read_bin_crc32(uint32_t addr, uint8_t *data)
{
	return csboot_mi_bytes_read(addr - 4, data, 4);
}

