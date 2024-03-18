#include "Hs2DigitalOut.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

static uint8_t dOut;

static void Init();

void Hs2DOut_Init()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        Init();
    }
}

void Hs2DOut_Update()
{
    if (dOut & BITMASK_00)
        Hs2_DOUT0_Set();
    else
        Hs2_DOUT0_Reset();

    if (dOut & BITMASK_01)
        Hs2_DOUT1_Set();
    else
        Hs2_DOUT1_Reset();

    if (dOut & BITMASK_02)
        Hs2_DOUT2_Set();
    else
        Hs2_DOUT2_Reset();

    if (dOut & BITMASK_03)
        Hs2_DOUT3_Set();
    else
        Hs2_DOUT3_Reset();

    if (dOut & BITMASK_04)
        Hs2_DOUT4_Set();
    else
        Hs2_DOUT4_Reset();

    if (dOut & BITMASK_05)
        Hs2_DOUT5_Set();
    else
        Hs2_DOUT5_Reset();

    if (dOut & BITMASK_06)
        Hs2_DOUT6_Set();
    else
        Hs2_DOUT6_Reset();

    if (dOut & BITMASK_07)
        Hs2_DOUT7_Set();
    else
        Hs2_DOUT7_Reset();
}

void Hs2DOut_Write(uint8_t outputNumber, Level_t level)
{
    assert(outputNumber <= OUTPUTNUMBER_MAX);
    uint8_t mask = 1 << outputNumber;
    if (level == LEVEL_HIGH)
    {
        dOut |= mask;
    }
    else
    {
        assert(level == LEVEL_LOW);
        dOut &= ~mask;
    }
}

void Hs2DOut_Reset()
{
    Hs2_DOUT0_Reset();
    Hs2_DOUT1_Reset();
    Hs2_DOUT2_Reset();
    Hs2_DOUT3_Reset();
    Hs2_DOUT4_Reset();
    Hs2_DOUT5_Reset();
    Hs2_DOUT6_Reset();
    Hs2_DOUT7_Reset();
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
