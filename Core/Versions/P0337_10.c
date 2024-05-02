#include "P0337_10.h"

#include "Hs2DIn.h"
#include "Hs2DOut.h"
#include "Hs2BoostOut.h"
#include "Hs2DipSwitsch.h"
#include "Hs2TaskHelper.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define HS2A2_FW_VERSION_MAJOR 48
#define HS2A2_FW_VERSION_MINOR 25

#define HS2A3_FW_VERSION_MAJOR 37 // actually 337, but does not fit in uint8_t
#define HS2A3_FW_VERSION_MINOR 10

uint8_t P0048_25_GetVersionMajor()
{
    return HS2A2_FW_VERSION_MAJOR;
}

uint8_t P0048_25_GetVersionMinor()
{
    return HS2A2_FW_VERSION_MINOR;
}

#define mTIMER_GET_TMR0RUN (ubTimerFlag & 0x01)
#define mTIMER_GET_TMR1RUN (ubTimerFlag & 0x02)
#define mTIMER_GET_TMR2RUN (ubTimerFlag & 0x04)
#define mTIMER_GET_TMR3RUN (ubTimerFlag & 0x08)

#define mTIMER_SET_TMR0RUN (ubTimerFlag |= 0x01)
#define mTIMER_SET_TMR1RUN (ubTimerFlag |= 0x02)
#define mTIMER_SET_TMR2RUN (ubTimerFlag |= 0x04)
#define mTIMER_SET_TMR3RUN (ubTimerFlag |= 0x08)

#define mTIMER_CLR_TMR0RUN (ubTimerFlag &= ~0x01)
#define mTIMER_CLR_TMR1RUN (ubTimerFlag &= ~0x02)
#define mTIMER_CLR_TMR2RUN (ubTimerFlag &= ~0x04)
#define mTIMER_CLR_TMR3RUN (ubTimerFlag &= ~0x08)

#define BOOST_ACCU_FULL   30000
#define BOOST_CHARGE_PUMP 5
#define BOOST_ACCU_MIN    27500
#define BOOST_ONE_CHANNEL 625

#define mHS2_GET_HS2_FULL (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FULL (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FULL (ubHS2Flags &= ~0x01)

#define mHS2_GET_SELFTEST (ubHS2Flags & 0x02)
#define mHS2_SET_SELFTEST (ubHS2Flags |= 0x02)
#define mHS2_CLR_SELFTEST (ubHS2Flags &= ~0x02)

#define HS2_BOOST_REQ0 0x01
#define HS2_BOOST_REQ1 0x02
#define HS2_BOOST_REQ2 0x04
#define HS2_BOOST_REQ3 0x08

#define HS2_MAX_OBJECTS 0x08

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0 0x00
#define HS2_MODE_1 0x01
#define HS2_MODE_2 0x02
#define HS2_MODE_3 0x03
#define HS2_MODE_4 0x04
#define HS2_MODE_5 0x05
#define HS2_MODE_6 0x06
#define HS2_MODE_7 0x07
#define HS2_MODE_8 0x08

#define mHS2_GET_DIN0 (ubParm_DIN0 & 0x01)
#define mHS2_SET_DIN0 (ubParm_DIN0 |= 0x01)
#define mHS2_CLR_DIN0 (ubParm_DIN0 &= ~0x01)
#define mHS2_GET_DIN1 (ubParm_DIN0 & 0x02)
#define mHS2_SET_DIN1 (ubParm_DIN0 |= 0x02)
#define mHS2_CLR_DIN1 (ubParm_DIN0 &= ~0x02)
#define mHS2_GET_DIN2 (ubParm_DIN0 & 0x04)
#define mHS2_SET_DIN2 (ubParm_DIN0 |= 0x04)
#define mHS2_CLR_DIN2 (ubParm_DIN0 &= ~0x04)
#define mHS2_GET_DIN3 (ubParm_DIN0 & 0x08)
#define mHS2_SET_DIN3 (ubParm_DIN0 |= 0x08)
#define mHS2_CLR_DIN3 (ubParm_DIN0 &= ~0x08)
#define mHS2_GET_DIN4 (ubParm_DIN0 & 0x10)
#define mHS2_SET_DIN4 (ubParm_DIN0 |= 0x10)
#define mHS2_CLR_DIN4 (ubParm_DIN0 &= ~0x10)
#define mHS2_GET_DIN5 (ubParm_DIN0 & 0x20)
#define mHS2_SET_DIN5 (ubParm_DIN0 |= 0x20)
#define mHS2_CLR_DIN5 (ubParm_DIN0 &= ~0x20)

#define mHS2_GET_DIN0_OLD (ubDIN0_OLD & 0x01)
#define mHS2_SET_DIN0_OLD (ubDIN0_OLD |= 0x01)
#define mHS2_CLR_DIN0_OLD (ubDIN0_OLD &= ~0x01)
#define mHS2_GET_DIN1_OLD (ubDIN0_OLD & 0x02)
#define mHS2_SET_DIN1_OLD (ubDIN0_OLD |= 0x02)
#define mHS2_CLR_DIN1_OLD (ubDIN0_OLD &= ~0x02)
#define mHS2_GET_DIN2_OLD (ubDIN0_OLD & 0x04)
#define mHS2_SET_DIN2_OLD (ubDIN0_OLD |= 0x04)
#define mHS2_CLR_DIN2_OLD (ubDIN0_OLD &= ~0x04)
#define mHS2_GET_DIN3_OLD (ubDIN0_OLD & 0x08)
#define mHS2_SET_DIN3_OLD (ubDIN0_OLD |= 0x08)
#define mHS2_CLR_DIN3_OLD (ubDIN0_OLD &= ~0x08)
#define mHS2_GET_DIN4_OLD (ubDIN0_OLD & 0x10)
#define mHS2_SET_DIN4_OLD (ubDIN0_OLD |= 0x10)
#define mHS2_CLR_DIN4_OLD (ubDIN0_OLD &= ~0x10)
#define mHS2_GET_DIN5_OLD (ubDIN0_OLD & 0x20)
#define mHS2_SET_DIN5_OLD (ubDIN0_OLD |= 0x20)
#define mHS2_CLR_DIN5_OLD (ubDIN0_OLD &= ~0x20)

#define mHS2_GET_DOUT0     (ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT0     (ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT0     (ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT1     (ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT1     (ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT1     (ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT2     (ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT2     (ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT2     (ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT3     (ubParm_DOUT0 & 0x08)
#define mHS2_SET_DOUT3     (ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT3     (ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT4     (ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT4     (ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT4     (ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT5     (ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT5     (ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT5     (ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT6     (ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT6     (ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT6     (ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT7     (ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT7     (ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT7     (ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL (ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT0;                                                                                \
    mHS2_CLR_DOUT1;                                                                                \
    mHS2_CLR_DOUT2;                                                                                \
    mHS2_CLR_DOUT3;                                                                                \
    mHS2_CLR_DOUT4;

#define mHS2_SET_ENABLE_BOOSTER (Hs2BoostOut_ENABLE())
#define mHS2_CLR_ENABLE_BOOSTER (Hs2BoostOut_DISABLE())

#define mHS2_GET_BOOSTREQ_0 (ubParm_BOOSTREQ & 0x01)
#define mHS2_SET_BOOSTREQ_0 (ubParm_BOOSTREQ |= 0x01)
#define mHS2_CLR_BOOSTREQ_0 (ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1 (ubParm_BOOSTREQ & 0x02)
#define mHS2_SET_BOOSTREQ_1 (ubParm_BOOSTREQ |= 0x02)
#define mHS2_CLR_BOOSTREQ_1 (ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2 (ubParm_BOOSTREQ & 0x04)
#define mHS2_SET_BOOSTREQ_2 (ubParm_BOOSTREQ |= 0x04)
#define mHS2_CLR_BOOSTREQ_2 (ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3 (ubParm_BOOSTREQ & 0x08)
#define mHS2_SET_BOOSTREQ_3 (ubParm_BOOSTREQ |= 0x08)
#define mHS2_CLR_BOOSTREQ_3 (ubParm_BOOSTREQ &= ~0x08)

#define mHS2_SET_BOOST_0 (Hs2BoostOut_BOOST0_SET())
#define mHS2_CLR_BOOST_0 (Hs2BoostOut_BOOST0_RESET())
#define mHS2_SET_BOOST_1 (Hs2BoostOut_BOOST1_SET())
#define mHS2_CLR_BOOST_1 (Hs2BoostOut_BOOST1_RESET())
#define mHS2_SET_BOOST_2 (Hs2BoostOut_BOOST2_SET())
#define mHS2_CLR_BOOST_2 (Hs2BoostOut_BOOST2_RESET())
#define mHS2_SET_BOOST_3 (Hs2BoostOut_BOOST3_SET())
#define mHS2_CLR_BOOST_3 (Hs2BoostOut_BOOST3_RESET())

static uint8_t  ubTimer0;
static uint8_t  ubTimer1;
static uint8_t  ubBoostTimer0;
static uint8_t  ubBoostTimer1;
static uint8_t  ubBoostTimer2;
static uint8_t  ubBoostTimer3;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag;
static uint8_t  ubParm_MODE;
static uint8_t  ubParm_DIN0;
static uint8_t  ubParm_DOUT0;
static uint8_t  ubParm_BOOSTREQ;
static uint8_t  ubParm_PARM_BOOST;
static uint16_t uwParm_RAMPOS;
static uint8_t  ubDIN0_OLD;
static uint8_t  ubHS2Flags;
static uint8_t  ubDilSwitch;
static uint16_t uwBoostAccu;

static void ResetVariables();

static void Hs2InitVariables();
static void Hs2InitParameters();
static void Hs2GenerateBoosterSignal();
static void Hs2ReadDINs();
static void Hs2WriteDOUTs();
static void Hs2ProcessDinDout();

static void    Selftest();
static uint8_t SelftestBoost01();
static uint8_t SelftestBoost23();
static uint8_t SelftestDout014();
static uint8_t SelftestDout235();

static void ResetVariables()
{
    ubParm_MODE       = 0;
    ubParm_DIN0       = 0;
    ubParm_DOUT0      = 0;
    ubParm_BOOSTREQ   = 0;
    ubParm_PARM_BOOST = 0;
    uwParm_RAMPOS     = 0;
    ubDIN0_OLD        = 0;
}

static void timer0_isr()
{
    if (!mHS2_GET_SELFTEST)
    {
        Hs2ReadDINs();
        Hs2ProcessDinDout();
        Hs2GenerateBoosterSignal();
        Hs2WriteDOUTs();
    }

    if (mTIMER_GET_TMR0RUN)
    {
        if (ubTimer0)
            --ubTimer0;
        if (ubTimer0 == 0)
            mTIMER_CLR_TMR0RUN;
    }

    if (mTIMER_GET_TMR1RUN)
    {
        if (ubTimer1)
            --ubTimer1;
        if (ubTimer1 == 0)
        {
            mTIMER_CLR_TMR1RUN;
            if (mHS2_GET_SELFTEST)
            {
                mHS2_CLR_BOOST_0;
                mHS2_CLR_BOOST_1;

                mHS2_CLR_BOOST_2;
                mHS2_CLR_BOOST_3;
            }
        }
    }

    ++ubTimer1msPrescale;
    if (ubTimer1msPrescale >= 5)
    {
        ubTimer1msPrescale = 0;

        if (mTIMER_GET_TMR2RUN)
        {
            if (uwTimer2)
                --uwTimer2;
            if (uwTimer2 == 0)
                mTIMER_CLR_TMR2RUN;
        }

        if (mTIMER_GET_TMR3RUN)
        {
            if (uwTimer3)
                --uwTimer3;
            if (uwTimer3 == 0)
                mTIMER_CLR_TMR3RUN;
        }
    }
}

static void Hs2InitVariables()
{
    ubTimer0      = 0;
    ubTimer1      = 0;
    ubBoostTimer0 = 0;
    ubBoostTimer1 = 0;
    ubBoostTimer2 = 0;
    ubBoostTimer3 = 0;

    uwBoostAccu = 0;

    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubDIN0_OLD = 0;

    ResetVariables();

    mHS2_CLR_ENABLE_BOOSTER;

    ubParm_PARM_BOOST = 4 * 5;

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    return;
}

static void Hs2InitParameters()
{
    ubParm_MODE = ubDilSwitch;

    switch (ubParm_MODE)
    {
    case HS2_MODE_0:

        ubParm_PARM_BOOST = 4 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_1:

        ubParm_PARM_BOOST = 3 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_2:

        ubParm_PARM_BOOST = 5 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_3:

        mHS2_SET_SELFTEST;
        Selftest();
        break;

    case HS2_MODE_4:

        ubParm_PARM_BOOST = 6 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_5:

        ubParm_PARM_BOOST = 7 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_6:

        ubParm_PARM_BOOST = 8 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_7:

        ubParm_PARM_BOOST = 10 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_8:

        ubParm_PARM_BOOST = 12 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    default:

        mHS2_CLR_ENABLE_BOOSTER;
        break;
    }

    return;
}

static void Hs2ReadDINs()
{
    ubDIN0_OLD = ubParm_DIN0;

    if (Hs2DipSwitch_DIPVAL1_GET())
        (ubDilSwitch |= 0x01);
    else
        (ubDilSwitch &= ~0x01);

    if (Hs2DipSwitch_DIPVAL2_GET())
        (ubDilSwitch |= 0x02);
    else
        (ubDilSwitch &= ~0x02);

    if (Hs2DipSwitch_DIPVAL4_GET())
        (ubDilSwitch |= 0x04);
    else
        (ubDilSwitch &= ~0x04);

    if (Hs2DipSwitch_DIPVAL8_GET())
        (ubDilSwitch |= 0x08);
    else
        (ubDilSwitch &= ~0x08);

    if (Hs2DIn_DIN0_GET())
        (ubParm_DIN0 |= 0x01);
    else
        (ubParm_DIN0 &= ~0x01);

    if (Hs2DIn_DIN1_GET())
        (ubParm_DIN0 |= 0x02);
    else
        (ubParm_DIN0 &= ~0x02);

    if (Hs2DIn_DIN2_GET())
        (ubParm_DIN0 |= 0x04);
    else
        (ubParm_DIN0 &= ~0x04);

    if (Hs2DIn_DIN3_GET())
        (ubParm_DIN0 |= 0x08);
    else
        (ubParm_DIN0 &= ~0x08);

    if (Hs2DIn_DIN4_GET())
        (ubParm_DIN0 |= 0x10);
    else
        (ubParm_DIN0 &= ~0x10);

    if (Hs2DIn_DIN5_GET())
        (ubParm_DIN0 |= 0x20);
    else
        (ubParm_DIN0 &= ~0x20);
}

static void Hs2WriteDOUTs()
{
    if (ubParm_DOUT0 & 0x01)
        Hs2DOut_DOUT0_SET();
    else
        Hs2DOut_DOUT0_RESET();

    if (ubParm_DOUT0 & 0x02)
        Hs2DOut_DOUT1_SET();
    else
        Hs2DOut_DOUT1_RESET();

    if (ubParm_DOUT0 & 0x04)
        Hs2DOut_DOUT2_SET();
    else
        Hs2DOut_DOUT2_RESET();

    if (ubParm_DOUT0 & 0x08)
        Hs2DOut_DOUT3_SET();
    else
        Hs2DOut_DOUT3_RESET();

    if (ubParm_DOUT0 & 0x10)
        Hs2DOut_DOUT4_SET();
    else
        Hs2DOut_DOUT4_RESET();

    if (ubParm_DOUT0 & 0x20)
        Hs2DOut_DOUT5_SET();
    else
        Hs2DOut_DOUT5_RESET();

    if (ubParm_DOUT0 & 0x40)
        Hs2DOut_DOUT6_SET();
    else
        Hs2DOut_DOUT6_RESET();

    if (ubParm_DOUT0 & 0x80)
        Hs2DOut_DOUT7_SET();
    else
        Hs2DOut_DOUT7_RESET();
}

static void Hs2GenerateBoosterSignal()
{
    if (ubBoostTimer0)
    {
        --ubBoostTimer0;
        if (ubBoostTimer0 == 0)
        {
            mHS2_CLR_BOOST_0;
        }
    }

    if (ubBoostTimer1)
    {
        --ubBoostTimer1;
        if (ubBoostTimer1 == 0)
        {
            mHS2_CLR_BOOST_1;
        }
    }

    if (ubBoostTimer2)
    {
        --ubBoostTimer2;
        if (ubBoostTimer2 == 0)
        {
            mHS2_CLR_BOOST_2;
        }
    }

    if (ubBoostTimer3)
    {
        --ubBoostTimer3;
        if (ubBoostTimer3 == 0)
        {
            mHS2_CLR_BOOST_3;
        }
    }

    if (uwBoostAccu < BOOST_ACCU_FULL)
        uwBoostAccu += BOOST_CHARGE_PUMP;

    if (mHS2_GET_BOOSTREQ_0)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN)
        {
            mHS2_SET_BOOST_0;
            uwBoostAccu -= BOOST_ONE_CHANNEL;
            ubBoostTimer0 = ubParm_PARM_BOOST;
        }
        mHS2_CLR_BOOSTREQ_0;
    }

    if (mHS2_GET_BOOSTREQ_1)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN)
        {
            mHS2_SET_BOOST_1;
            uwBoostAccu -= BOOST_ONE_CHANNEL;
            ubBoostTimer1 = ubParm_PARM_BOOST;
        }
        mHS2_CLR_BOOSTREQ_1;
    }

    if (mHS2_GET_BOOSTREQ_2)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN)
        {
            mHS2_SET_BOOST_2;
            uwBoostAccu -= BOOST_ONE_CHANNEL;
            ubBoostTimer2 = ubParm_PARM_BOOST;
        }
        mHS2_CLR_BOOSTREQ_2;
    }

    if (mHS2_GET_BOOSTREQ_3)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN)
        {
            mHS2_SET_BOOST_3;
            uwBoostAccu -= BOOST_ONE_CHANNEL;
            ubBoostTimer3 = ubParm_PARM_BOOST;
        }
        mHS2_CLR_BOOSTREQ_3;
    }
}

static void Hs2ProcessDinDout()
{
    if (!mHS2_GET_DIN0_OLD && mHS2_GET_DIN0)
    {
        mHS2_SET_BOOSTREQ_0;
        mHS2_SET_DOUT0;
    }

    if (!mHS2_GET_DIN0)
    {
        mHS2_CLR_DOUT0;
        mHS2_CLR_BOOST_0;
    }

    if (!mHS2_GET_DIN1_OLD && mHS2_GET_DIN1)
    {
        mHS2_SET_BOOSTREQ_1;
        mHS2_SET_DOUT1;
    }

    if (!mHS2_GET_DIN1)
    {
        mHS2_CLR_DOUT1;
        mHS2_CLR_BOOST_1;
    }

    if (!mHS2_GET_DIN2_OLD && mHS2_GET_DIN2)
    {
        mHS2_SET_BOOSTREQ_2;
        mHS2_SET_DOUT2;
    }

    if (!mHS2_GET_DIN2)
    {
        mHS2_CLR_DOUT2;
        mHS2_CLR_BOOST_2;
    }

    if (!mHS2_GET_DIN3_OLD && mHS2_GET_DIN3)
    {
        mHS2_SET_BOOSTREQ_3;
        mHS2_SET_DOUT3;
    }

    if (!mHS2_GET_DIN3)
    {
        mHS2_CLR_DOUT3;
        mHS2_CLR_BOOST_3;
    }

    return;
}

static void Selftest()
{
    while (1)
    {
        if (SelftestBoost01())
            break;
        if (SelftestDout014())
            break;

        if (SelftestBoost23())
            break;

        if (SelftestDout235())
            break;
    }
    while (1)
    {
        Hs2ReadDINs();
        switch (ubDilSwitch)
        {
        case 0:
            break;
        case 1:
            if (SelftestBoost01())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
        case 2:
            if (SelftestDout014())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;

        case 3:
            if (SelftestBoost23())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }

            break;
        case 4:
            if (SelftestDout235())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;

        default:
            break;
        }
    }
}

static uint8_t SelftestBoost01()
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    Hs2BoostOut_BOOST0_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST0_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    Hs2BoostOut_BOOST1_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST1_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static uint8_t SelftestBoost23()
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    Hs2BoostOut_BOOST2_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST2_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    Hs2BoostOut_BOOST3_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST3_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static uint8_t SelftestDout014()
{
    if (Hs2DIn_DIN0_GET() || Hs2DIn_DIN1_GET() || Hs2DIn_DIN4_GET())
    {
        return 1;
    }

    Hs2DOut_DOUT0_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN0_GET() || Hs2DIn_DIN1_GET() || Hs2DIn_DIN4_GET())
    {
        Hs2DOut_DOUT0_RESET();
        return 1;
    }

    Hs2DOut_DOUT0_RESET();
    Hs2DOut_DOUT1_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2DIn_DIN0_GET() || !Hs2DIn_DIN1_GET() || Hs2DIn_DIN4_GET())
    {
        Hs2DOut_DOUT1_RESET();
        return 1;
    }

    Hs2DOut_DOUT1_RESET();

    Hs2DOut_DOUT4_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2DIn_DIN0_GET() || Hs2DIn_DIN1_GET() || !Hs2DIn_DIN4_GET())
    {
        Hs2DOut_DOUT4_RESET();
        return 1;
    }

    Hs2DOut_DOUT4_RESET();

    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static uint8_t SelftestDout235()
{
    if (Hs2DIn_DIN2_GET() || Hs2DIn_DIN3_GET() || Hs2DIn_DIN5_GET())
    {
        return 1;
    }
    Hs2DOut_DOUT2_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (!Hs2DIn_DIN2_GET() || Hs2DIn_DIN3_GET() || Hs2DIn_DIN5_GET())
    {
        Hs2DOut_DOUT2_RESET();
        return 1;
    }
    Hs2DOut_DOUT2_RESET();
    Hs2DOut_DOUT3_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2DIn_DIN2_GET() || !Hs2DIn_DIN3_GET() || Hs2DIn_DIN5_GET())
    {
        Hs2DOut_DOUT3_RESET();
        return 1;
    }
    Hs2DOut_DOUT3_RESET();
    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static void Task()
{
    timer0_isr();
}

static void InitCpu()
{
    Hs2DIn_Init();

    Hs2DipSwitch_Init();

    Hs2DOut_Init();
    Hs2DOut_Reset();

    Hs2BoostOut_Init();
    Hs2BoostOut_Reset();

    Hs2TaskHelper_Init();
    Hs2TaskHelper_Start(Task);
}

static void local_main()
{
    uint8_t ubCount;

    InitCpu();
    Hs2InitVariables();
    Hs2ReadDINs();
    Hs2InitParameters();

    for (ubCount = 0; ubCount < 3; ubCount++)
    {
        mHS2_SET_DOUT5;
        Hs2WriteDOUTs();
        HAL_Delay(250);
        mHS2_CLR_DOUT5;
        Hs2WriteDOUTs();
        HAL_Delay(250);
    }

    while (1)
    {
    };

    UNUSED(uwParm_RAMPOS);
}

void P0048_25_main()
{
    local_main();
}
