#include "Hs2DigitalOut.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

static uint8_t dOut;

static void init();
static void init_dout();
static void write_dOut();

void Hs2DOutInit()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        init();
    }
}

void Hs2DOutUpdate()
{
    write_dOut();
}

static void write_dOut()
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

void Hs2DOut_SetOutput(uint8_t outputNumber, Level_t level)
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

static void init()
{
    init_dout();
}

static void init_dout()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOB,
                      DOUT0_Pin | DOUT1_Pin | DOUT2_Pin | DOUT3_Pin | DOUT4_Pin | DOUT5_Pin |
                          DOUT6_Pin | DOUT7_Pin,
                      GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = DOUT0_Pin | DOUT1_Pin | DOUT2_Pin | DOUT3_Pin | DOUT4_Pin | DOUT5_Pin |
                          DOUT6_Pin | DOUT7_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
