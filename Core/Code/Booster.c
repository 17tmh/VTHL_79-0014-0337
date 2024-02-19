#include "Booster.h"
#include <assert.h>
#include <stdlib.h>

#define CAPACITOR_FULL  30000
#define CAPACITOR_PUMP  5
#define CAPACITOR_MIN   27500
#define CAPACITOR_BOOST 625

static uint32_t boostTicks;
static uint32_t capacitorLevel;

static bool CapacitorCanBoost();

void BoosterCapacitorPump()
{
    if (capacitorLevel < CAPACITOR_FULL)
        capacitorLevel += CAPACITOR_PUMP;
}

void BoosterSetTicks(uint32_t ticks)
{
    boostTicks = ticks;
}

void BoosterInit(Booster_t* me, bool (*Input_IsHigh)(), bool (*Input_RisingEdgeDetected)(),
                 void (*SetBooster)(BoosterLevel_t level))
{
    assert(me != NULL);
    assert(Input_IsHigh != NULL);
    assert(Input_RisingEdgeDetected != NULL);
    assert(SetBooster != NULL);

    me->State                    = BOOSTER_LOW;
    me->Counter                  = 0;
    me->Input_IsHigh             = Input_IsHigh;
    me->Input_RisingEdgeDetected = Input_RisingEdgeDetected;
    me->SetBooster               = SetBooster;
}

void BoosterRun(Booster_t* me)
{
    switch (me->State)
    {
    case BOOSTER_LOW:
        if (me->Input_RisingEdgeDetected())
        {
            if (CapacitorCanBoost())
            {
                me->State   = BOOSTER_BOOST;
                me->Counter = boostTicks;
                capacitorLevel -= CAPACITOR_BOOST;
            }
            else
            {
                me->State = BOOSTER_BASE;
            }
        }
        break;
    case BOOSTER_BASE:
        if (!me->Input_IsHigh())
        {
            me->State = BOOSTER_LOW;
        }
        break;
    case BOOSTER_BOOST:
        if (!me->Input_IsHigh())
        {
            me->State = BOOSTER_LOW;
        }
        else
        {
            me->Counter--;
            if (me->Counter == 0)
            {
                me->State = BOOSTER_BASE;
            }
        }
        break;
    default:
        assert(0);
    }

    me->SetBooster(me->State);
}

static bool CapacitorCanBoost()
{
    return capacitorLevel >= CAPACITOR_MIN;
}
