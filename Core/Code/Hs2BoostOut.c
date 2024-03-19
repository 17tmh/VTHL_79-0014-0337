#include "Hs2BoostOut.h"
#include "stm32g0xx_hal.h"
#include "bitmask.h"
#include <assert.h>

static uint8_t Boost;

static void Init_BoostEnable();
static void Init_Boost();
static void Reset_BoostEnable();
static void Reset_Boost();

void Hs2BoostOut_Init()
{
    static bool IsInitialized;
    if (IsInitialized)
    {
        return;
    }

    Init_BoostEnable();
    Init_Boost();
    IsInitialized = true;
}

void Hs2BoostOut_Write(uint8_t boostNumber, bool value)
{
    assert(boostNumber <= BOOSTNUMBER_MAX);
    uint8_t mask = 1 << boostNumber;
    if (value == true)
    {
        Boost |= mask;
    }
    else
    {
        assert(value == false);
        Boost &= ~mask;
    }
}

void Hs2BoostOut_Update()
{
    if (Boost & BITMASK_00)
        Hs2BoostOut_BOOST0_SET();
    else
        Hs2BoostOut_BOOST0_RESET();

    if (Boost & BITMASK_01)
        Hs2BoostOut_BOOST1_SET();
    else
        Hs2BoostOut_BOOST1_RESET();

    if (Boost & BITMASK_02)
        Hs2BoostOut_BOOST2_SET();
    else
        Hs2BoostOut_BOOST2_RESET();

    if (Boost & BITMASK_03)
        Hs2BoostOut_BOOST3_SET();
    else
        Hs2BoostOut_BOOST3_RESET();
}

void Hs2BoostOut_Reset()
{
    Hs2BoostOut_Disable();

    Hs2BoostOut_BOOST0_RESET();
    Hs2BoostOut_BOOST1_RESET();
    Hs2BoostOut_BOOST2_RESET();
    Hs2BoostOut_BOOST3_RESET();
}

static void Init_BoostEnable()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    Reset_BoostEnable();

    GPIO_InitStruct.Pin   = N_ENABLEBOOST_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void Init_Boost()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    Reset_Boost();

    GPIO_InitStruct.Pin   = BOOST0_Pin | BOOST1_Pin | BOOST2_Pin | BOOST3_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void Reset_BoostEnable()
{
    Hs2BoostOut_Disable();
}

static void Reset_Boost()
{
    Hs2BoostOut_BOOST0_RESET();
    Hs2BoostOut_BOOST1_RESET();
    Hs2BoostOut_BOOST2_RESET();
    Hs2BoostOut_BOOST3_RESET();
}
