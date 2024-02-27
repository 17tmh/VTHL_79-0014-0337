#include "main.h"
#include "task_helper.h"
#include <assert.h>
#include <stddef.h>

#include "TestProcedures.h"

#include "P0047_10.h"
#include "P0047_33.h"
#include "P0047_44.h"
#include "P0047_55.h"
#include "P0047_78.h"
#include "P0047_89.h"
#include "P0048_03.h"
#include "P0048_25.h"
#include "P0053_02_old.h"
#include "P0048_xx_alt.h"

#define HS2_FW_VERSION 10

typedef enum Version_t_tag
{
    Empty        = 0, // Usage not yet determined
    P0047_10     = 1,
    P0047_33     = 2,
    P0047_44     = 3,
    P0047_55     = 4,
    P0047_78     = 5,
    P0047_89     = 6,
	P0048_03     = 7,
    P0048_25     = 8,
    P0053_02     = 9,  // Firmware for testing
    P0048_03_alt = 10,  // 2 channel booster with alternative code-design
    P0048_25_alt = 11, // 4 channel booster with alternative code-design
} Version_t;

static void SystemClock_Config(void);
static void SetVersion();

static void (*init)();
static void (*task)();
static void (*loop)();

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    InitTaskHelper();

    SetVersion();

    init();
    StartTask1(task);

    while (1)
    {
        loop();
    }
}

static void SetVersion()
{
    switch (HS2_FW_VERSION)
    {
    case Empty:
        init = TestProcedures_Init;
        task = NULL;
        loop = TestProcedures_Loop_DIP;
        break;
    case P0047_10:
        break;
    case P0047_33:
        break;
    case P0047_44:
        break;
    case P0047_55:
        break;
    case P0047_78:
        break;
    case P0047_89:
        break;
    case P0048_03:
        init = Init_P0048_03;
        task = Task_P0048_03;
        loop = Loop_P0048_03;
        break;
    case P0048_25:
        init = Init_P0048_25;
        task = Task_P0048_25;
        loop = Loop_P0048_25;
        break;
    case P0053_02:
        init = Init_P0053_02_old;
        task = Task_P0053_02_old;
        loop = Loop_P0053_02_old;
        break;
    case P0048_03_alt:
        init = Init_P0048_03_alt;
        task = Task_P0048_03_alt;
        loop = Loop_P0048_03_alt;
        break;
    case P0048_25_alt:
        init = Init_P0048_25_alt;
        task = Task_P0048_25_alt;
        loop = Loop_P0048_25_alt;
        break;
    default:
        assert(0);
        break;
    }
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Configure the main internal regulator output voltage
     */
    HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSIDiv              = RCC_HSI_DIV1;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM            = RCC_PLLM_DIV1;
    RCC_OscInitStruct.PLL.PLLN            = 8;
    RCC_OscInitStruct.PLL.PLLP            = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLR            = RCC_PLLR_DIV2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
}

#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t* file, uint32_t line)
{
    asm("bkpt");
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

void HAL_MspInit(void)
{
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();
}
