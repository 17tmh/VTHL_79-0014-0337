#include "Hs2DigitalOut.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

static uint8_t dOut;
static uint8_t boost;
// static bool    BoostIsEnabled;

static void init();
static void init_dout();
static void init_boost();
static void init_boostenable();

static void write_dOut();
static void write_boost();
// static void write_boostenable();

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
    write_boost();
    //    write_boostenable();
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

static void write_boost()
{
    if (boost & BITMASK_00)
        Hs2_BOOST0_Set();
    else
        Hs2_BOOST0_Reset();

    if (boost & BITMASK_01)
        Hs2_BOOST1_Set();
    else
        Hs2_BOOST1_Reset();

    if (boost & BITMASK_02)
        Hs2_BOOST2_Set();
    else
        Hs2_BOOST2_Reset();

    if (boost & BITMASK_03)
        Hs2_BOOST3_Set();
    else
        Hs2_BOOST3_Reset();
}

// static void write_boostenable()
//{
//     if (BoostIsEnabled)
//     {
//         HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, RESET);
//     }
//     else
//
//     {
//         HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, SET);
//     }
// }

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

void Hs2DOut_SetBoost(uint8_t boostNumber, Level_t level)
{
    assert(boostNumber <= BOOSTNUMBER_MAX);
    uint8_t mask = 1 << boostNumber;
    if (level == LEVEL_HIGH)
    {
        boost |= mask;
    }
    else
    {
        assert(level == LEVEL_LOW);
        boost &= ~mask;
    }
}

// void Hs2_BOOST_Enable()
//{
//     BoostIsEnabled = true;
// }
// void Hs2_BOOST_Disable()
//{
//     BoostIsEnabled = false;
// }

static void init()
{
    init_dout();
    init_boost();
    init_boostenable();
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

static void init_boost()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOB, BOOST0_Pin | BOOST1_Pin | BOOST2_Pin | BOOST3_Pin, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin   = BOOST0_Pin | BOOST1_Pin | BOOST2_Pin | BOOST3_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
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
