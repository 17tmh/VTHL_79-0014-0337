#include "P0337_00.h"

#include "Hs2DIn.h"
#include "Hs2DOut.h"
#include "Hs2BoostOut.h"
#include "Hs2DipSwitsch.h"
#include "Hs2Adc.h"
#include "Hs2Rs232.h"
#include "Hs2TaskHelper.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define HS2A2_FW_VERSION_MAJOR 53
#define HS2A2_FW_VERSION_MINOR 02

uint8_t P0337_00_GetVersionMajor()
{
    return HS2A2_FW_VERSION_MAJOR;
}

uint8_t P0337_00_GetVersionMinor()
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

#define mHS2_GET_HS2_FULL (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FULL (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FULL (ubHS2Flags &= ~0x01)

#define HS2_BOOST_REQ0 0x01
#define HS2_BOOST_REQ1 0x02
#define HS2_BOOST_REQ2 0x04
#define HS2_BOOST_REQ3 0x08

#define HS2_MAX_OBJECTS 0x08

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0  0x00
#define HS2_MODE_1  0x01
#define HS2_MODE_2  0x02
#define HS2_MODE_3  0x03
#define HS2_MODE_14 0x0E
#define HS2_MODE_15 0x0F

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

static uint8_t  ubTimer0 = 0;
static uint8_t  ubTimer1;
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

static void ResetVariables();

static void Hs2InitVariables();
static void Hs2InitParameters();
static void Hs2ReadDINs();
static void Hs2ReadAIN0();

static void    Selftest();
static uint8_t SelftestBoost01();
static uint8_t SelftestBoost23();
static uint8_t SelftestDout014();
static uint8_t SelftestDout235();
static uint8_t SelftestDout67Ana0();
static uint8_t SelftestComRS232();

static void SuccessSignal();
static void ErrorSignal();
static bool ExecuteTest(uint8_t (*test)());
static void DoubleHs2ReadDINs();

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
            Hs2BoostOut_BOOST0_RESET();
            Hs2BoostOut_BOOST1_RESET();
            Hs2BoostOut_BOOST2_RESET();
            Hs2BoostOut_BOOST3_RESET();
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
    ubTimer0           = 0;
    ubTimer1           = 0;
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
    switch (ubParm_MODE)
    {
    case HS2_MODE_0:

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

        ubParm_PARM_BOOST = 5 * 5;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_15:

        Selftest();
        break;

    default:

        mHS2_CLR_ENABLE_BOOSTER;
        break;
    }

    return;
}

static void Hs2ReadDINs()
{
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

static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    uwBuf[3] = uwBuf[2];
    uwBuf[2] = uwBuf[1];
    uwBuf[1] = uwBuf[0];
    uwBuf[0] = (uint16_t)Hs2Adc_GetAin0();

    uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];
}

static void Selftest()
{
    while (1)
    {
        if (!ExecuteTest(SelftestBoost01))
            break;

        if (!ExecuteTest(SelftestDout014))
            break;

        if (!ExecuteTest(SelftestBoost23))
            break;

        if (!ExecuteTest(SelftestDout235))
            break;

        if (mHS2_GET_HS2_FULL)
        {
            if (!ExecuteTest(SelftestDout67Ana0))
                break;

            if (!ExecuteTest(SelftestComRS232))
                break;
        }
    }
    while (1)
    {
        DoubleHs2ReadDINs();

        switch (ubDilSwitch)
        {
        case 1:
            ExecuteTest(SelftestBoost01);
            break;
        case 2:
            ExecuteTest(SelftestDout014);
            break;
        case 3:
            ExecuteTest(SelftestBoost23);
            break;
        case 4:
            ExecuteTest(SelftestDout235);
            break;
        case 5:
            if (mHS2_GET_HS2_FULL)
            {
                ExecuteTest(SelftestDout67Ana0);
            }
            break;
        case 6:
            if (mHS2_GET_HS2_FULL)
            {
                ExecuteTest(SelftestComRS232);
            }
            break;
        default:
            break;
        }
    }
}

static void DoubleHs2ReadDINs()
{
    uint8_t first;
    uint8_t second;

    do
    {
        Hs2ReadDINs();
        first = ubDilSwitch;
        HAL_Delay(50);
        Hs2ReadDINs();
        second = ubDilSwitch;
    } while (first != second);
}

static bool ExecuteTest(uint8_t (*test)())
{
    if (test() != 0)
    {
        ErrorSignal();
        return false;
    }

    SuccessSignal();
    return true;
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

    Hs2DOut_DOUT5_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2DIn_DIN2_GET() || Hs2DIn_DIN3_GET() || !Hs2DIn_DIN5_GET())
    {
        Hs2DOut_DOUT5_RESET();
        return 1;
    }
    Hs2DOut_DOUT5_RESET();

    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

#define ADC_MIN 0
#define ADC_MAX (1024 * 4)

#define TEST_TOLERANCE 100

#define TEST1_LIMIT_UPPER (((ADC_MAX - ADC_MIN) / 2) + TEST_TOLERANCE)
#define TEST1_LIMIT_LOWER (((ADC_MAX - ADC_MIN) / 2) - TEST_TOLERANCE)

#define TEST2_LIMIT_LOWER (ADC_MAX - TEST_TOLERANCE)

static uint8_t SelftestDout67Ana0()
{
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > TEST1_LIMIT_UPPER) || (uwParm_RAMPOS < TEST1_LIMIT_LOWER))
    {
        return 1;
    }
    Hs2DOut_DOUT6_SET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < TEST2_LIMIT_LOWER)
    {
        Hs2DOut_DOUT6_RESET();
        return 1;
    }
    Hs2DOut_DOUT6_RESET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > TEST1_LIMIT_UPPER) || (uwParm_RAMPOS < TEST1_LIMIT_LOWER))
    {
        return 1;
    }
    Hs2DOut_DOUT7_SET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < TEST2_LIMIT_LOWER)
    {
        Hs2DOut_DOUT7_RESET();
        return 1;
    }
    Hs2DOut_DOUT7_RESET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > TEST1_LIMIT_UPPER) || (uwParm_RAMPOS < TEST1_LIMIT_LOWER))
    {
        return 1;
    }

    return 0;
}

static uint8_t SendAndReceiveByte(uint8_t data);

static uint8_t SelftestComRS232(void)
{
    if (SendAndReceiveByte(0x55) == 1)
    {
        return 1;
    }

    if (SendAndReceiveByte(0xAA) == 1)
    {
        return 1;
    }

    return 0;
}

static uint8_t SendAndReceiveByte(uint8_t data)
{
    if (Hs2Rs232_TxHasByteToSend())
    {
        return 1;
    }
    Hs2Rs232_TxWriteDataRegister(data);

    uwTimer3 = 25; // 25ms warten
    mTIMER_SET_TMR3RUN;

    while (!Hs2Rs232_TxIsCompleted())
    {
        if (!mTIMER_GET_TMR3RUN)
        {
            return 1;
        }
    }

    uwTimer3 = 25; // 25ms warten
    mTIMER_SET_TMR3RUN;

    while (!Hs2Rs232_RxHasByteToRead())
    {
        if (!mTIMER_GET_TMR3RUN)
        {
            return 1;
        }
    }

    if (Hs2Rs232_RxReadDataRegister() != data)
    {
        return 1;
    }

    return 0;
}

static void SuccessSignal()
{
    Hs2DOut_DOUT6_SET();
    Hs2DOut_DOUT7_SET();
    HAL_Delay(50);
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();
    HAL_Delay(50);
}

static void ErrorSignal()
{
    Hs2DOut_DOUT6_SET();
    Hs2DOut_DOUT7_SET();
    HAL_Delay(500);
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();
    HAL_Delay(500);
}

static void Task()
{
    timer0_isr();
    Hs2Adc_Update();
}

static void InitCpu()
{
    Hs2DIn_Init();

    Hs2DipSwitch_Init();

    Hs2DOut_Init();
    Hs2DOut_Reset();

    Hs2BoostOut_Init();
    Hs2BoostOut_Reset();

    Hs2TaskHelper_Stop();
    Hs2TaskHelper_DeInit();

    Hs2Rs232_DeInit();
    Hs2Rs232_Init();

    Hs2Adc_DeInit();
    Hs2Adc_Init();

    Hs2TaskHelper_Init();
    Hs2TaskHelper_Start(Task);
}

static void local_main()
{
    uint8_t ubSignal;

    InitCpu();
    Hs2InitVariables();
    Hs2ReadDINs();
    Hs2InitParameters();

    for (uint32_t i = 0; i < 3; i++)
    {
        SuccessSignal();
    }

    if (ubDilSwitch == 0x0F)
    {
        mHS2_SET_HS2_FULL;
        Selftest();
    }
    if (ubDilSwitch == 0x0E)
    {
        Selftest();
    }

    UNUSED(ubSignal);
    UNUSED(ubParm_BOOSTREQ);
}

void P0337_00_main()
{
    local_main();
}
