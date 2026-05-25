/** ——————————————————————————————————————————————————————————————————————————————
 * @brief comm_protocol 通信协议处理
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property  解析处理SOC发送的数据
—————————————————————————————————————————————————————————————————————————————————*/
#ifndef __COMM_PROTOCOL_H__
#define __COMM_PROTOCOL_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "user_config.h"

#define COMM_PACKET_HEAD				        (0x51)
#define COMM_PAYLOAD_MAX_SIZE			      (512)	

/**  
  * @brief COMM status define
  */
#define COMM_RX_COMPLETED        		    (0x01)    //<! Communication reception completed
#define COMM_RX_INPROGRESS          	  (0x02)   	//<! Communication reception in progress
#define COMM_ERROR                      (0x04)   	//<! Error detected in communication


/**  
  * @brief COMM packet layer responses
  */
#define RESPONSE_PACKET_ACK				      (0x00)  	//<! Response ACK to correct packet
#define RESPONSE_PACKET_CMD_ERROR		    (0x10)  	//<! Incorrect header
#define RESPONSE_PACKET_HEAD_ERROR		  (0x11)  	//<! Incorrect header
#define RESPONSE_PACKET_CHECKSUM_ERROR	(0x12)  	//<! Packet checksum error
#define RESPONSE_PACKET_ZERO_ERROR   	  (0x13)  	//<! Packet size is zero
#define RESPONSE_PACKET_SIZE_ERROR		  (0x14)  	//<! Packet size is invalid
#define RESPONSE_PACKET_UNKNOWN_ERROR	  (0x15)  	//<! Error in protocol
	
/**  
  * @brief COMM command layer responses
  */
#define RESPONSE_CMD_SUCCESS			      (0x00)  	//<! Command operation success
#define RESPONSE_CMD_INVALID_CMD		    (0x01)  	//<! Invalid command
#define RESPONSE_CMD_INVALID_PARAM   	  (0x02)  	//<! Invalid command parameters
#define RESPONSE_CMD_NO_PERMISSION		  (0x03)  	//<! Permission denied, send correct password firstly.
#define RESPONSE_CMD_FAILED				      (0x04)  	//<! Command operation failed

/**  
  * @brief COMM command type
  */
#define NO_PROTECTED					          (0x00)
#define READ_PROTECED					          (0x01)
#define WIRTE_PROTECED					        (0x02)

#define SubBoard_OTA_CMD_START                  0x20
#define SubBoard_OTA_CMD_START_ACK              0x21
#define SubBoard_OTA_CMD_INDEX                  0x22
#define SubBoard_OTA_CMD_INDEX_ACK              0x23
#define SubBoard_OTA_CMD_LAST                   0x24
#define SubBoard_OTA_CMD_LAST_ACK               0x25
#define SubBoard_OTA_CMD_GET_VERSION            0x26
#define SubBoard_OTA_CMD_GET_VERSION_ACK        0x27

#define USER_BOOT_SAVE_DATA_BLOCK_ADDR          0x00002E00

#define RET_OK              		0   /*! Function returned OK */
#define RET_UNVALID_CMD     		1   /*! Unvalid command received */
#define RET_JUMP_TO_APP     		2   /*! Function exits and jump to application */

typedef struct
{
	uint8_t ack;    //响应标志
  uint8_t head;   //帧头
  uint8_t cmd;    //命令
  uint8_t index;  //包索引
	uint16_t len;   //长度
	uint8_t payload[COMM_PAYLOAD_MAX_SIZE]; //数据
	uint16_t checksum;  //校验值
}comm_packet_t;

typedef struct
{
    uint8_t code;   //命令
    uint8_t type;   //类型
    uint8_t (*pfunc)(void); //回调函数
}comm_cmd_t;

typedef enum
{
    COMM_OTA_WRITE_DATA_PACK = 0x24,    //写数据包命令
    COMM_OTA_WRITE_FINALLY_DATA_PACK,   //写最后一包数据包命令
    COMM_OTA_CMD_MAX
}COMM_OTA_CMD;

extern bool Flash_User_Boot_State_Flag;

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_process 通信数据处理
 * @param         NA
 * @return        uint8_t 通信状态  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t comm_process(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         cmd_write_memory 写Flash数据
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t cmd_write_memory(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         cmd_write_memory_finally 写最后一包Flash数据
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
uint8_t cmd_write_memory_finally(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_rx_callback 通信接收数据处理
 * @param         data 接收数据
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信接收数据处理
—————————————————————————————————————————————————————————————————————————————————*/
void comm_rx_callback(uint8_t data);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_para_init 通信参数初始化
 * @param         NA
 * @return        NA
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
void comm_para_init(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_rx_callback 通信接收数据处理
 * @param         data 接收数据
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信接收数据处理
—————————————————————————————————————————————————————————————————————————————————*/
void comm_rx_callback(uint8_t data);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_rx_data_erro_callback 通信接收错误数据处理
 * @param         NA 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  通信接收错误数据处理
—————————————————————————————————————————————————————————————————————————————————*/
void comm_rx_data_erro_callback(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         comm_copy_flash2_memory_to_flash1 拷贝数据
 * @param         NA
 * @return        NA  
 * @exception 	  NA
 * @property ：	  从flash2区域数据拷贝到flash1区域
—————————————————————————————————————————————————————————————————————————————————*/
void comm_copy_flash2_memory_to_flash1(void);
/** ——————————————————————————————————————————————————————————————————————————————
 * @brief         Jumpto_APP 跳转到App应用
 * @param         Jump_Addr 跳转App区域地址 
 * @return        NA  
 * @exception 	  NA
 * @property ：	  
—————————————————————————————————————————————————————————————————————————————————*/
void Jumpto_APP(uint8_t Jump_Addr);

#ifdef __cplusplus
}
#endif

#endif 

