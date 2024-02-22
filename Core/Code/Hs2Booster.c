#include "Hs2Booster.h"
#include "Booster.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "Hs2Boost100V.h"
#include <assert.h>

static Booster_t booster0;
static Booster_t booster1;
static Booster_t booster2;
static Booster_t booster3;

static bool Input_RisingEdgeDetected0();
static bool Input_RisingEdgeDetected1();
static bool Input_RisingEdgeDetected2();
static bool Input_RisingEdgeDetected3();

static bool Input_IsHigh0();
static bool Input_IsHigh1();
static bool Input_IsHigh2();
static bool Input_IsHigh3();

static void SetBooster0(BoosterLevel_t level);
static void SetBooster1(BoosterLevel_t level);
static void SetBooster2(BoosterLevel_t level);
static void SetBooster3(BoosterLevel_t level);
static void SetBoosterThreeWays(uint8_t boostNumber, BoosterLevel_t level);

void Hs2BoosterInit(BoosterNumber_t number, uint32_t ticks)
{
    BoosterSetTicks(ticks);

    switch (number)
    {
    case BOOSTERS_TWO:
        BoosterInit(&booster0, Input_IsHigh0, Input_RisingEdgeDetected0, SetBooster0);
        BoosterInit(&booster1, Input_IsHigh1, Input_RisingEdgeDetected1, SetBooster1);
        break;
    case BOOSTERS_FOUR:
        BoosterInit(&booster0, Input_IsHigh0, Input_RisingEdgeDetected0, SetBooster0);
        BoosterInit(&booster1, Input_IsHigh1, Input_RisingEdgeDetected1, SetBooster1);
        BoosterInit(&booster2, Input_IsHigh2, Input_RisingEdgeDetected2, SetBooster2);
        BoosterInit(&booster3, Input_IsHigh3, Input_RisingEdgeDetected3, SetBooster3);
        break;
    default:
        break;
    }
}

void Hs2BoosterRun(BoosterNumber_t number)
{
    BoosterCapacitorPump();

    switch (number)
    {
    case BOOSTERS_TWO:
        BoosterRun(&booster0);
        BoosterRun(&booster1);
        break;
    case BOOSTERS_FOUR:
        BoosterRun(&booster0);
        BoosterRun(&booster1);
        BoosterRun(&booster2);
        BoosterRun(&booster3);
    default:
        break;
    }
}

static bool Input_RisingEdgeDetected0()
{
    return Hs2DIn_RisingEdgeDetected(0);
}

static bool Input_RisingEdgeDetected1()
{
    return Hs2DIn_RisingEdgeDetected(1);
}

static bool Input_RisingEdgeDetected2()
{
    return Hs2DIn_RisingEdgeDetected(2);
}

static bool Input_RisingEdgeDetected3()
{
    return Hs2DIn_RisingEdgeDetected(3);
}

static bool Input_IsHigh0()
{
    return Hs2DIn_IsHigh(0);
}

static bool Input_IsHigh1()
{
    return Hs2DIn_IsHigh(1);
}

static bool Input_IsHigh2()
{
    return Hs2DIn_IsHigh(2);
}

static bool Input_IsHigh3()
{
    return Hs2DIn_IsHigh(3);
}

static void SetBooster0(BoosterLevel_t level)
{
    SetBoosterThreeWays(0, level);
}

static void SetBooster1(BoosterLevel_t level)
{
    SetBoosterThreeWays(1, level);
}

static void SetBooster2(BoosterLevel_t level)
{
    SetBoosterThreeWays(2, level);
}

static void SetBooster3(BoosterLevel_t level)
{
    SetBoosterThreeWays(3, level);
}

static void SetBoosterThreeWays(uint8_t boostNumber, BoosterLevel_t level)
{
    assert(boostNumber <= BOOSTNUMBER_MAX);
    switch (level)
    {
    case BOOSTER_LOW:
        Hs2DOut_SetOutput(boostNumber, LEVEL_LOW);
        Hs2DOut_SetBoost(boostNumber, LEVEL_LOW);
        break;
    case BOOSTER_BASE:
        Hs2DOut_SetOutput(boostNumber, LEVEL_HIGH);
        Hs2DOut_SetBoost(boostNumber, LEVEL_LOW);
        break;
    case BOOSTER_BOOST:
        Hs2DOut_SetOutput(boostNumber, LEVEL_HIGH);
        Hs2DOut_SetBoost(boostNumber, LEVEL_HIGH);
        break;
    default:
        assert(0);
    }
}
