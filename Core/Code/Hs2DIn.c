#include "Hs2DIn.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

#define INPUTNUMBER_MAX 5

static uint8_t dIn;
static uint8_t dInOld;

static bool    DInOld_IsHigh(uint8_t inputNumber);
static uint8_t ReadInput();
static void    Init();

void Hs2DIn_Init()
{
    static bool IsInitialized;
    if (IsInitialized)
    {
        return;
    }

    Init();
    IsInitialized = true;
}

void Hs2DIn_Update()
{
    dInOld = dIn;
    dIn    = ReadInput() & 0x3F;
}

bool Hs2DIn_IsHigh(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return dIn & (1 << inputNumber);
}

bool Hs2DIn_RisingEdgeDetected(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return !DInOld_IsHigh(inputNumber) && Hs2DIn_IsHigh(inputNumber);
}

bool Hs2DIn_FallingEdgeDetected(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return DInOld_IsHigh(inputNumber) && !Hs2DIn_IsHigh(inputNumber);
}

static bool DInOld_IsHigh(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return dInOld & (1 << inputNumber);
}

static uint8_t ReadInput()
{
    uint8_t result = 0;

    if (Hs2DIn_DIN0_GET())
        result |= BITMASK_00;
    else
        result &= ~BITMASK_00;

    if (Hs2DIn_DIN1_GET())
        result |= BITMASK_01;
    else
        result &= ~BITMASK_01;

    if (Hs2DIn_DIN2_GET())
        result |= BITMASK_02;
    else
        result &= ~BITMASK_02;

    if (Hs2DIn_DIN3_GET())
        result |= BITMASK_03;
    else
        result &= ~BITMASK_03;

    if (Hs2DIn_DIN4_GET())
        result |= BITMASK_04;
    else
        result &= ~BITMASK_04;

    if (Hs2DIn_DIN5_GET())
        result |= BITMASK_05;
    else
        result &= ~BITMASK_05;

    return result;
}

static void Init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin  = DIN0_Pin | DIN1_Pin | DIN2_Pin | DIN3_Pin | DIN4_Pin | DIN5_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}
