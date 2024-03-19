#include "Hs2TestPins.h"
#include <stdbool.h>

static void Init();

void Hs2TestPins_Init()
{
    static bool IsInitialized;
    if (IsInitialized)
    {
        return;
    }

    Init();
    IsInitialized = true;
}

static void Init()
{
    __HAL_RCC_GPIOF_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOF, TEST0_Pin | TEST1_Pin, GPIO_PIN_RESET);

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin   = TEST0_Pin | TEST1_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);
}
