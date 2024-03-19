#include "Hs2DOut.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

static uint8_t DOut;

static void Init();

void Hs2DOut_Init()
{
    static bool IsInitialized;
    if (IsInitialized)
    {
        return;
    }

    Init();
    IsInitialized = true;
}

void Hs2DOut_Update()
{
    if (DOut & BITMASK_00)
        Hs2DOut_DOUT0_SET();
    else
        Hs2DOut_DOUT0_RESET();

    if (DOut & BITMASK_01)
        Hs2DOut_DOUT1_SET();
    else
        Hs2DOut_DOUT1_RESET();

    if (DOut & BITMASK_02)
        Hs2DOut_DOUT2_SET();
    else
        Hs2DOut_DOUT2_RESET();

    if (DOut & BITMASK_03)
        Hs2DOut_DOUT3_SET();
    else
        Hs2DOut_DOUT3_RESET();

    if (DOut & BITMASK_04)
        Hs2DOut_DOUT4_SET();
    else
        Hs2DOut_DOUT4_RESET();

    if (DOut & BITMASK_05)
        Hs2DOut_DOUT5_SET();
    else
        Hs2DOut_DOUT5_RESET();

    if (DOut & BITMASK_06)
        Hs2DOut_DOUT6_SET();
    else
        Hs2DOut_DOUT6_RESET();

    if (DOut & BITMASK_07)
        Hs2DOut_DOUT7_SET();
    else
        Hs2DOut_DOUT7_RESET();
}

void Hs2DOut_Write(uint8_t outputNumber, bool value)
{
    assert(outputNumber <= OUTPUTNUMBER_MAX);
    uint8_t mask = 1 << outputNumber;
    if (value == true)
    {
        DOut |= mask;
    }
    else
    {
        assert(value == false);
        DOut &= ~mask;
    }
}

void Hs2DOut_Reset()
{
    Hs2DOut_DOUT0_RESET();
    Hs2DOut_DOUT1_RESET();
    Hs2DOut_DOUT2_RESET();
    Hs2DOut_DOUT3_RESET();
    Hs2DOut_DOUT4_RESET();
    Hs2DOut_DOUT5_RESET();
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();
}

static void Init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    Hs2DOut_Reset();

    GPIO_InitStruct.Pin = DOUT0_Pin | DOUT1_Pin | DOUT2_Pin | DOUT3_Pin | DOUT4_Pin | DOUT5_Pin |
                          DOUT6_Pin | DOUT7_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
