#include "Hs2DigitalOut.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

#define DOUT0_Pin       GPIO_PIN_1
#define DOUT0_GPIO_Port GPIOB
#define DOUT1_Pin       GPIO_PIN_2
#define DOUT1_GPIO_Port GPIOB
#define DOUT2_Pin       GPIO_PIN_3
#define DOUT2_GPIO_Port GPIOB
#define DOUT3_Pin       GPIO_PIN_4
#define DOUT3_GPIO_Port GPIOB
#define DOUT4_Pin       GPIO_PIN_5
#define DOUT4_GPIO_Port GPIOB
#define DOUT5_Pin       GPIO_PIN_6
#define DOUT5_GPIO_Port GPIOB
#define DOUT6_Pin       GPIO_PIN_7
#define DOUT6_GPIO_Port GPIOB
#define DOUT7_Pin       GPIO_PIN_8
#define DOUT7_GPIO_Port GPIOB

#define BOOST0_Pin       GPIO_PIN_9
#define BOOST0_GPIO_Port GPIOB
#define BOOST1_Pin       GPIO_PIN_10
#define BOOST1_GPIO_Port GPIOB
#define BOOST2_Pin       GPIO_PIN_11
#define BOOST2_GPIO_Port GPIOB
#define BOOST3_Pin       GPIO_PIN_12
#define BOOST3_GPIO_Port GPIOB

#define N_ENABLEBOOST_Pin       GPIO_PIN_13
#define N_ENABLEBOOST_GPIO_Port GPIOB

static uint8_t dOut;
static uint8_t boost;
static bool    BoostIsEnabled;

static void init();
static void init_dout();
static void init_boost();
static void init_boostenable();

static void write_dOut();
static void write_boost();
static void write_boostenable();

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
    write_boostenable();
}

static void write_dOut()
{
    if (dOut & BITMASK_00)
    {
        HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, RESET);
    }

    if (dOut & BITMASK_01)
    {
        HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, RESET);
    }

    if (dOut & BITMASK_02)
    {
        HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, RESET);
    }

    if (dOut & BITMASK_03)
    {
        HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, RESET);
    }

    if (dOut & BITMASK_04)
    {
        HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, RESET);
    }

    if (dOut & BITMASK_05)
    {
        HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, RESET);
    }

    if (dOut & BITMASK_06)
    {
        HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, RESET);
    }

    if (dOut & BITMASK_07)
    {
        HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, RESET);
    }
}

static void write_boost()
{
    if (boost & BITMASK_00)
    {
        HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, RESET);
    }

    if (boost & BITMASK_01)
    {
        HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, RESET);
    }

    if (boost & BITMASK_02)
    {
        HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, RESET);
    }

    if (boost & BITMASK_03)
    {
        HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, SET);
    }
    else
    {
        HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, RESET);
    }
}

static void write_boostenable()
{
    if (BoostIsEnabled)
    {
        HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, RESET);
    }
    else

    {
        HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, SET);
    }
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

void Hs2DOut_BoostEnable()
{
    BoostIsEnabled = true;
}
void Hs2DOut_BoostDisable()
{
    BoostIsEnabled = false;
}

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
