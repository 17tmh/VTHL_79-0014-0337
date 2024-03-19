#include "Hs2DipSwitsch.h"
#include <assert.h>
#include "main.h"
#include "bitmask.h"

#define X_MAX 4

static uint16_t GetMaskWithXOnes(uint8_t x);

static void     Init();
static uint16_t Read();

void Hs2DipSwitch_Init()
{
    static bool IsInitialized;
    if (IsInitialized)
    {
        return;
    }

    Init();
    IsInitialized = true;
}

uint16_t Hs2DipSwitch_GetValueXBit(uint8_t x)
{
    assert(x <= X_MAX);
    return Read() & GetMaskWithXOnes(x);
}

static uint16_t GetMaskWithXOnes(uint8_t x)
{
#define UINT16_MAXONES 16
    assert(x <= UINT16_MAXONES);

    uint16_t result = 0;
    for (uint8_t i = 0; i < x; i++)
    {
        result = result | (1 << i);
    }
    return result;
}

static void Init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOD_CLK_ENABLE();

    GPIO_InitStruct.Pin  = DIP_VAL1_Pin | DIP_VAL2_Pin | DIP_VAL4_Pin | DIP_VAL8_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

static uint16_t Read()
{
    uint16_t result = 0;

    if (Hs2DipSwitch_DIPVAL1_GET())
        result |= BITMASK_00;
    else
        result &= ~BITMASK_00;

    if (Hs2DipSwitch_DIPVAL2_GET())
        result |= BITMASK_01;
    else
        result &= ~BITMASK_01;

    if (Hs2DipSwitch_DIPVAL4_GET())
        result |= BITMASK_02;
    else
        result &= ~BITMASK_02;

    if (Hs2DipSwitch_DIPVAL8_GET())
        result |= BITMASK_03;
    else
        result &= ~BITMASK_03;

    return result;
}
