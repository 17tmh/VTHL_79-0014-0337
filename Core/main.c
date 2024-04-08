#include "main.h"
#include <assert.h>
#include <stddef.h>
#include <stdbool.h>

#include "TestProcedures.h"

#include "P0053_02.h"
#include "P0047_10.h"
#include "P0047_33.h"
#include "P0047_44.h"
#include "P0047_55.h"
#include "P0047_78.h"
#include "P0047_89.h"
#include "P0048_25.h"
#include "P0048_03.h"

#include "P0048_xx_alt.h"

#include "Error.h"
#include "stm32g0xx_hal.h"

#if HS2_FW_VERSION < 0 || HS2_FW_VERSION > 11
#error "HS2_FW_VERSION must be between 0 and 11"
#endif

typedef enum Version_t_tag
{
    TestProcedures = 0,
    P0053_02       = 1,
    P0047_10       = 2,
    P0047_33       = 3,
    P0047_44       = 4,
    P0047_55       = 5,
    P0047_78       = 6,
    P0047_89       = 7,
    P0048_25       = 8,
    P0048_03       = 9,
    P0048_25_alt   = 10, // 4 channel booster with alternative code-design
    P0048_03_alt   = 11, // 2 channel booster with alternative code-design
} Version_t;

static void SystemClock_Config(void);
static void SetVersion();

static uint8_t VersionMajor;
static uint8_t VersionMinor;

static void (*Version_main)();

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    SetVersion();
    Version_main();

    assert(false);
}

uint8_t GetVersionMajor()
{
    return VersionMajor;
}

uint8_t GetVersionMinor()
{
    return VersionMinor;
}

static void SetVersion()
{
    switch (HS2_FW_VERSION)
    {
    case TestProcedures:
        Version_main = TestProcedures_main;
        break;
    case P0053_02:
        Version_main = P0053_02_main;
        VersionMajor = P0053_02_GetVersionMajor();
        VersionMinor = P0053_02_GetVersionMinor();
        break;
    case P0047_10:
        Version_main = P0047_10_main;
        VersionMajor = P0047_10_GetVersionMajor();
        VersionMinor = P0047_10_GetVersionMinor();
        break;
    case P0047_33:
        Version_main = P0047_33_main;
        VersionMajor = P0047_33_GetVersionMajor();
        VersionMinor = P0047_33_GetVersionMinor();
        break;
    case P0047_44:
        Version_main = P0047_44_main;
        VersionMajor = P0047_44_GetVersionMajor();
        VersionMinor = P0047_44_GetVersionMinor();
        break;
    case P0047_55:
        Version_main = P0047_55_main;
        VersionMajor = P0047_55_GetVersionMajor();
        VersionMinor = P0047_55_GetVersionMinor();
        break;
    case P0047_78:
        Version_main = P0047_78_main;
        VersionMajor = P0047_78_GetVersionMajor();
        VersionMinor = P0047_78_GetVersionMinor();
        break;
    case P0047_89:
        Version_main = P0047_89_main;
        VersionMajor = P0047_89_GetVersionMajor();
        VersionMinor = P0047_89_GetVersionMinor();
        break;
    case P0048_25:
        Version_main = P0048_25_main;
        VersionMajor = P0048_25_GetVersionMajor();
        VersionMinor = P0048_25_GetVersionMinor();
        break;
    case P0048_03:
        Version_main = P0048_03_main;
        VersionMajor = P0048_03_GetVersionMajor();
        VersionMinor = P0048_03_GetVersionMinor();
        break;
    case P0048_25_alt:
        Version_main = P0048_25_main_alt;
        break;
    case P0048_03_alt:
        Version_main = P0048_03_main_alt;
        break;
    default:
        assert(false);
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

void HAL_MspInit(void)
{
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();
}
