#include "Hs2DigitalIn.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

#define INPUTNUMBER_MAX 5

static uint8_t dIn;
static uint8_t dInOld;

static bool DInOld_IsHigh(uint8_t inputNumber);

static void    init();
static uint8_t ReadInput();

void Hs2DIn_Init()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        init();
    }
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

static void init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    /*Configure GPIO pins : DIN0_Pin DIN1_Pin DIN2_Pin DIN3_Pin
                             DIN4_Pin DIN5_Pin  */
    GPIO_InitStruct.Pin  = DIN0_Pin | DIN1_Pin | DIN2_Pin | DIN3_Pin | DIN4_Pin | DIN5_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

static uint8_t ReadInput()
{
    uint8_t result = 0;

    if (Hs2_DIN0_Get())
        result |= BITMASK_00;
    else
        result &= ~BITMASK_00;

    if (Hs2_DIN1_Get())
        result |= BITMASK_01;
    else
        result &= ~BITMASK_01;

    if (Hs2_DIN2_Get())
        result |= BITMASK_02;
    else
        result &= ~BITMASK_02;

    if (Hs2_DIN3_Get())
        result |= BITMASK_03;
    else
        result &= ~BITMASK_03;

    if (Hs2_DIN4_Get())
        result |= BITMASK_04;
    else
        result &= ~BITMASK_04;

    if (Hs2_DIN5_Get())
        result |= BITMASK_05;
    else
        result &= ~BITMASK_05;

    return result;
}
