#include "Hs2Boost100V.h"
#include "stm32g0xx_hal.h"
#include "bitmask.h"
#include <assert.h>

#define PGOOD_Pin       GPIO_PIN_12
#define PGOOD_GPIO_Port GPIOA

static uint8_t boost;

static void Reset_BoostEnable();
static void Reset_Boost();
static void Init_BoostEnable();
static void Init_Boost();
static void Init_BoostIsReady();

void Hs2Boost100V_Init()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        Init_BoostEnable();
        Init_Boost();
        Init_BoostIsReady();
    }
}

bool Hs2Boost100V_IsReady()
{
    return (bool)HAL_GPIO_ReadPin(PGOOD_GPIO_Port, PGOOD_Pin);
}

void Hs2Boost100V_Write(uint8_t boostNumber, Level_t level)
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

void Hs2Boost100V_Update()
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

void Hs2Boost100V_Reset()
{
    Hs2_BOOST_Disable();

    Hs2_BOOST0_Reset();
    Hs2_BOOST1_Reset();
    Hs2_BOOST2_Reset();
    Hs2_BOOST3_Reset();
}

static void Reset_BoostEnable()
{
    Hs2_BOOST_Disable();
}

static void Reset_Boost()
{
    Hs2_BOOST0_Reset();
    Hs2_BOOST1_Reset();
    Hs2_BOOST2_Reset();
    Hs2_BOOST3_Reset();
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

static void Init_BoostIsReady()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin  = PGOOD_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}
