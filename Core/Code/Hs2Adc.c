#include "Hs2Adc.h"
#include "stm32g0xx_hal.h"
#include "main.h"

static bool              IsInitialized;
static uint32_t          adcData[3];
static bool              isNew[3];
static ADC_HandleTypeDef hadc1;

static void     adc_calibrate();
static uint32_t Adc_RunSingleChannel();

void Hs2Adc_Init()
{
    if (!IsInitialized)
    {
        ADC_ChannelConfTypeDef sConfig = {0};

        /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number
         * of conversion)
         */
        hadc1.Instance                   = ADC1;
        hadc1.Init.ClockPrescaler        = ADC_CLOCK_SYNC_PCLK_DIV2;
        hadc1.Init.Resolution            = ADC_RESOLUTION_12B;
        hadc1.Init.DataAlign             = ADC_DATAALIGN_RIGHT;
        hadc1.Init.ScanConvMode          = ADC_SCAN_ENABLE;
        hadc1.Init.EOCSelection          = ADC_EOC_SINGLE_CONV;
        hadc1.Init.LowPowerAutoWait      = DISABLE;
        hadc1.Init.LowPowerAutoPowerOff  = DISABLE;
        hadc1.Init.ContinuousConvMode    = DISABLE;
        hadc1.Init.NbrOfConversion       = 3;
        hadc1.Init.DiscontinuousConvMode = ENABLE;
        hadc1.Init.ExternalTrigConv      = ADC_SOFTWARE_START;
        hadc1.Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_NONE;
        hadc1.Init.DMAContinuousRequests = DISABLE;
        hadc1.Init.Overrun               = ADC_OVR_DATA_PRESERVED;
        hadc1.Init.SamplingTimeCommon1   = ADC_SAMPLETIME_1CYCLE_5;
        hadc1.Init.SamplingTimeCommon2   = ADC_SAMPLETIME_1CYCLE_5;
        hadc1.Init.OversamplingMode      = DISABLE;
        hadc1.Init.TriggerFrequencyMode  = ADC_TRIGGER_FREQ_HIGH;
        if (HAL_ADC_Init(&hadc1) != HAL_OK)
        {
            Error_Handler();
        }

        /** Configure Regular Channel
         */
        sConfig.Channel      = ADC_CHANNEL_6;
        sConfig.Rank         = ADC_REGULAR_RANK_1;
        sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
        if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
        {
            Error_Handler();
        }

        /** Configure Regular Channel
         */
        sConfig.Channel = ADC_CHANNEL_7;
        sConfig.Rank    = ADC_REGULAR_RANK_2;
        if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
        {
            Error_Handler();
        }

        /** Configure Regular Channel
         */
        sConfig.Channel = ADC_CHANNEL_8;
        sConfig.Rank    = ADC_REGULAR_RANK_3;
        if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
        {
            Error_Handler();
        }

        adc_calibrate();

        IsInitialized = true;
    }
}

void Hs2Adc_DeInit()
{
    if (IsInitialized)
    {
        HAL_ADC_Stop(&hadc1);
        HAL_ADC_DeInit(&hadc1);
        IsInitialized = false;
    }
}

bool Hs2Adc_IsInitialized()
{
    return IsInitialized;
}

void Hs2Adc_Update()
{
    adcData[0] = Adc_RunSingleChannel();
    isNew[0]   = true;

    adcData[1] = Adc_RunSingleChannel();
    isNew[1]   = true;

    adcData[2] = Adc_RunSingleChannel();
    isNew[2]   = true;
}

uint32_t Hs2Adc_GetAin0()
{
    isNew[0] = false;
    return adcData[0];
}

uint32_t Hs2Adc_GetAin1()
{
    isNew[1] = false;
    return adcData[1];
}

uint32_t Hs2Adc_GetAin2()
{
    isNew[2] = false;
    return adcData[2];
}

bool Hs2Adc_Ain0IsNew()
{
    return isNew[0];
}

bool Hs2Adc_Ain1IsNew()
{
    return isNew[1];
}

bool Hs2Adc_Ain2IsNew()
{
    return isNew[2];
}

static void adc_calibrate()
{
    uint32_t CalibrationValue = 0;
    if (HAL_OK == HAL_ADCEx_Calibration_Start(&hadc1))
    {
        CalibrationValue = HAL_ADCEx_Calibration_GetValue(&hadc1);
    }
    UNUSED(CalibrationValue);
}

static uint32_t Adc_RunSingleChannel()
{
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        return HAL_ADC_GetValue(&hadc1);
    }

    return 0xFFFFFFFF;
}

/**
 * @brief ADC MSP Initialization
 * This function configures the hardware resources used in this example
 * @param hadc: ADC handle pointer
 * @retval None
 */
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    if (hadc->Instance == ADC1)
    {
        /* USER CODE BEGIN ADC1_MspInit 0 */

        /* USER CODE END ADC1_MspInit 0 */
        /* Peripheral clock enable */
        __HAL_RCC_ADC_CLK_ENABLE();

        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();
        /**ADC1 GPIO Configuration
        PA6     ------> ADC1_IN6
        PA7     ------> ADC1_IN7
        PB0     ------> ADC1_IN8
        */
        GPIO_InitStruct.Pin  = GPIO_PIN_6 | GPIO_PIN_7;
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

        GPIO_InitStruct.Pin  = GPIO_PIN_0;
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

        /* USER CODE BEGIN ADC1_MspInit 1 */

        /* USER CODE END ADC1_MspInit 1 */
    }
}

/**
 * @brief ADC MSP De-Initialization
 * This function freeze the hardware resources used in this example
 * @param hadc: ADC handle pointer
 * @retval None
 */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)
    {
        /* USER CODE BEGIN ADC1_MspDeInit 0 */

        /* USER CODE END ADC1_MspDeInit 0 */
        /* Peripheral clock disable */
        __HAL_RCC_ADC_CLK_DISABLE();

        /**ADC1 GPIO Configuration
        PA6     ------> ADC1_IN6
        PA7     ------> ADC1_IN7
        PB0     ------> ADC1_IN8
        */
        HAL_GPIO_DeInit(GPIOA, GPIO_PIN_6 | GPIO_PIN_7);

        HAL_GPIO_DeInit(GPIOB, GPIO_PIN_0);

        /* USER CODE BEGIN ADC1_MspDeInit 1 */

        /* USER CODE END ADC1_MspDeInit 1 */
    }
}
