/** ——————————————————————————————————————————————————————————————————————————————
 * @brief systemClock 系统时钟配置
 * @author WUSHENGWEN
 * @date 2025-6-13
 * @version V1.0.0
 * @property
—————————————————————————————————————————————————————————————————————————————————*/
#include "systemClock.h"

/** ——————————————————————————————————————————————————————————————————————————————
 * @brief       SystemClock_Config 系统时钟配置
 * @param       NA
 * @return      NA
 * @exception   NA
 * @property ： 系统时钟配置
—————————————————————————————————————————————————————————————————————————————————*/
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType       = RCC_OSCILLATORTYPE_HIRC;
    RCC_OscInitStruct.HIRCState            = RCC_HIRC_ON;
    RCC_OscInitStruct.HIRCCalibrationValue = RCC_HIRCCALIBRATION_24M;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    }

    /**Initializes the CPU, AHB and APB busses clocks
     */
    RCC_ClkInitStruct.ClockType     = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK;
    RCC_ClkInitStruct.SYSCLKSource  = RCC_SYSCLKSOURCE_HIRC;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APBCLKDivider = RCC_PCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct) != HAL_OK) {
    }
}


