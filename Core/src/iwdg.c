/** ——————————————————————————————————————————————————————————————————————————————
 * @brief iwdg 看门狗功能
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property iwdg时钟配置和初始化
—————————————————————————————————————————————————————————————————————————————————*/
#include "main.h"

#define IWDG_REFRESH_RESET				0x02U
#define IWDG_TEST_TIME					0X1C71C			// time 3S=0X1C71C/38400,	LIRC=38.4K
#define IWDG_TEST_REFRESH_TIME	        0X0200  	  // 13.3ms
#define IWDG_TEST_MODE		            IWDG_REFRESH_RESET//IWDG_REFRESH_INTERRUPT//IWDG_REFRESH_DOG // 模式选择

IWDG_HandleTypeDef iwdg_test = {0};
FlagStatus iwdg_int = RESET;

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       IwdgClock_Config 看门狗时钟初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 
—————————————————————————————————————————————————————————————————————————————————*/
void IwdgClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};	
  
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LIRC;
    RCC_OscInitStruct.LIRCState = RCC_LIRC_ON;
    RCC_OscInitStruct.LIRCCalibrationValue = RCC_LIRCCALIBRATION_38K;
        
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
    }
    __HAL_RCC_IWDG_CLK_ENABLE();
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       Iwdg_call 看门狗中断回调
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 
—————————————————————————————————————————————————————————————————————————————————*/
void Iwdg_call(void)
{
	if(HAL_IWDG_Get_INT_Flag() != RESET)
	{
		HAL_IWDG_Clear_INT_Flag(); // 清除中断标志
		iwdg_int = SET;
	}
}

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       Iwdg_call 看门狗初始化
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 
—————————————————————————————————————————————————————————————————————————————————*/
void Iwdg_Init(void)
{
//		__HAL_RCC_IWDG_CLK_ENABLE();
	if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != true)
	{
	}
	else
	{
		// printf("Test IWDG RESET ,HAVE RESET!!!!\r\n");
		__HAL_RCC_CLEAR_RESET_FLAGS(RCC_FLAG_IWDGRST);
	}
		
	/*set init pa*/
	iwdg_test.Instance = IWDG;
	iwdg_test.Init.Reload = IWDG_TEST_TIME; // 周期时间
	
	#if (IWDG_TEST_MODE == IWDG_REFRESH_INTERRUPT)
		iwdg_test.Init.MaskINT = IWDG_UNMASK_INT; // IWDG中断不屏蔽 
		iwdg_test.Init.Mode = IWDG_MODE_INT; // IWDG计数溢出中断模式
		/* Set interrupt priority and turn on interrupt*/
		HAL_NVIC_SetPriority(IWDG_IRQn, PRIORITY_LOW);
		HAL_NVIC_EnableIRQ(IWDG_IRQn);
		printf("Enter Test IWDG Interrupt\r\n");
	#elif (IWDG_TEST_MODE == IWDG_REFRESH_RESET)
		iwdg_test.Init.MaskINT = IWDG_MASK_INT;	// IWDG中断被屏蔽 
		iwdg_test.Init.Mode = IWDG_MODE_RESET; // IWDG计数溢出复位模式 
		// printf("Enter Test IWDG RESET ,wait 5S\r\n");
		HAL_Delay(100);
	#else
	/*See feed the dog successfully or not, so turn on interrupt*/
	iwdg_test.Init.MaskINT = IWDG_UNMASK_INT;
	iwdg_test.Init.Mode =IWDG_MODE_INT;
	/* Set interrupt priority and turn on interrupt*/	
	HAL_NVIC_SetPriority(IWDG_IRQn, PRIORITY_LOW);
  	HAL_NVIC_EnableIRQ(IWDG_IRQn);
		printf("Enter Test IWDG refresh\r\n");
	#endif
	HAL_IWDG_Init(&iwdg_test);
}



