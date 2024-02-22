#include "Hs2Boost100V.h"
#include "stm32g0xx_hal.h"

#define PGOOD_Pin       GPIO_PIN_12
#define PGOOD_GPIO_Port GPIOA

static void init_boostenable();

void Hs2Boost100V_Init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin  = PGOOD_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    init_boostenable();
}

bool Hs2Boost100V_IsReady()
{
    return (bool)HAL_GPIO_ReadPin(PGOOD_GPIO_Port, PGOOD_Pin);
}

static void init_boostenable()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    HAL_GPIO_WritePin(GPIOB, N_ENABLEBOOST_Pin, GPIO_PIN_SET); // inverted!

    GPIO_InitStruct.Pin   = N_ENABLEBOOST_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
