#include "Hs2BoostReadyIn.h"
#include "stm32g0xx_hal.h"

#define PGOOD_Pin       GPIO_PIN_12
#define PGOOD_GPIO_Port GPIOA

void Hs2BoostReadyIn_Init()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        GPIO_InitTypeDef GPIO_InitStruct = {0};

        __HAL_RCC_GPIOA_CLK_ENABLE();

        GPIO_InitStruct.Pin  = PGOOD_Pin;
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }

    IsInitialized = true;
}

bool Hs2BoostReadyIn_IsReady()
{
    return (bool)HAL_GPIO_ReadPin(PGOOD_GPIO_Port, PGOOD_Pin);
}
