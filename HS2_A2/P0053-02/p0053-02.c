#include "../16F874.h"

#define uint8_t  int8
#define uint16_t int16

#define HS2_FW_VERSION_MAJOR 53
#define HS2_FW_VERSION_MINOR 02

#define DIN0_TMP porte0
#define DIN1_TMP porte1
#define DIN2_TMP porte2
#define DIN3_TMP porta4
#define DIN4_TMP porta5
#define DIN5_TMP portc0

#define DOUT0_TMP portd5
#define DOUT1_TMP portd4
#define DOUT2_TMP portd7
#define DOUT3_TMP portd6
#define DOUT4_TMP portb4
#define DOUT5_TMP portb5
#define DOUT6_TMP portd0
#define DOUT7_TMP portd1

#define ENBOOST    portd3
#define BOOST0_TMP portb2
#define BOOST1_TMP portb3
#define BOOST2_TMP portb1
#define BOOST3_TMP portb0

#define DIP_VAL1_TMP portc5
#define DIP_VAL2_TMP portc4
#define DIP_VAL4_TMP portc3
#define DIP_VAL8_TMP portc2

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

#define mHS2_SET_ENABLE_BOOSTER (ENBOOST = 0)
#define mHS2_CLR_ENABLE_BOOSTER (ENBOOST = 1)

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

uint8_t  ubTimer0 = 0;
uint8_t  ubTimer1;
uint16_t uwTimer2;
uint16_t uwTimer3;
uint16_t ubTimer1msPrescale;
uint8_t  ubTimerFlag;
uint8_t  ubParm_MODE;
uint8_t  ubParm_DIN0;
uint8_t  ubParm_DOUT0;
uint8_t  ubParm_BOOSTREQ;
uint8_t  ubParm_PARM_BOOST;
uint16_t uwParm_RAMPOS;
uint8_t  ubDIN0_OLD;
uint8_t  ubHS2Flags;
uint8_t  ubDilSwitch;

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

static void BlinkDOUT6_Slow();
static void BlinkDOUT6_Fast();
static void BlinkDOUT7();

static void Rs232InitTx();
static void Rs232Write(uint16_t input);
static void transform(uint16_t input, uint8_t* output);

static uint16_t counter0;
static uint16_t counter1;
static uint16_t counter2;

#int_timer0
void timer0_isr()
{
    set_timer0(0x12);
    enable_interrupts(INT_TIMER0);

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
            BOOST0_TMP = 0;
            BOOST1_TMP = 0;
            BOOST2_TMP = 0;
            BOOST3_TMP = 0;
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
    uint8_t* ubPtr;
    uint8_t  ubCnt;

    ubTimer0 = 0;
    ubTimer1 = 0;
    uwTimer2 = 0;
    uwTimer3 = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag = 0;

    ubDIN0_OLD = 0;
    ubPtr = &ubParm_MODE;
    ubCnt = HS2_MAX_OBJECTS;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;
    ubParm_PARM_BOOST = 4 * 5;

    ubDIN0_OLD = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags = 0;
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
    if (DIP_VAL1_TMP)
        (ubDilSwitch |= 0x01);
    else
        (ubDilSwitch &= ~0x01);

    if (DIP_VAL2_TMP)
        (ubDilSwitch |= 0x02);
    else
        (ubDilSwitch &= ~0x02);

    if (DIP_VAL4_TMP)
        (ubDilSwitch |= 0x04);
    else
        (ubDilSwitch &= ~0x04);

    if (DIP_VAL8_TMP)
        (ubDilSwitch |= 0x08);
    else
        (ubDilSwitch &= ~0x08);

    if (DIN0_TMP)
        (ubParm_DIN0 |= 0x01);
    else
        (ubParm_DIN0 &= ~0x01);

    if (DIN1_TMP)
        (ubParm_DIN0 |= 0x02);
    else
        (ubParm_DIN0 &= ~0x02);

    if (DIN2_TMP)
        (ubParm_DIN0 |= 0x04);
    else
        (ubParm_DIN0 &= ~0x04);

    if (DIN3_TMP)
        (ubParm_DIN0 |= 0x08);
    else
        (ubParm_DIN0 &= ~0x08);

    if (DIN4_TMP)
        (ubParm_DIN0 |= 0x10);
    else
        (ubParm_DIN0 &= ~0x10);

    if (DIN5_TMP)
        (ubParm_DIN0 |= 0x20);
    else
        (ubParm_DIN0 &= ~0x20);
}

static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    if (!adgo)
    {
        counter1++;
        uwBuf[3] = uwBuf[2];
        uwBuf[2] = uwBuf[1];
        uwBuf[1] = uwBuf[0];
        uwBuf[0] = ((uint16_t)ADRESH) << 8;
        uwBuf[0] += (uint16_t)ADRESL;
        adgo = 1;
        uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];
    }
    else
    {
        counter2++;
    }
}

static void Selftest()
{
    while (1)
    {
        if (mHS2_GET_HS2_FULL)
        {
            if (SelftestDout67Ana0())
                break;
            if (SelftestComRS232())
                break;
        }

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

        case 5:
            if (mHS2_GET_HS2_FULL)
            {
                if (SelftestDout67Ana0())
                {
                    uwTimer3 = 1000;
                    mTIMER_SET_TMR3RUN;
                    while (mTIMER_GET_TMR3RUN)
                        ;
                }
            }
            break;
        case 6:
            if (mHS2_GET_HS2_FULL)
            {
                if (SelftestComRS232())
                {
                    uwTimer3 = 1000;
                    mTIMER_SET_TMR3RUN;
                    while (mTIMER_GET_TMR3RUN)
                        ;
                }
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

    if (DIN5_TMP)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    BOOST0_TMP = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5_TMP)
    {
        BOOST0_TMP = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN5_TMP)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    BOOST1_TMP = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5_TMP)
    {
        BOOST1_TMP = 0;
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

    if (DIN5_TMP)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    BOOST2_TMP = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5_TMP)
    {
        BOOST2_TMP = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN5_TMP)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    BOOST3_TMP = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5_TMP)
    {
        BOOST3_TMP = 0;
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
    if (DIN0_TMP || DIN1_TMP || DIN4_TMP)
    {
        return 1;
    }

    DOUT0_TMP = 1;
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN0_TMP || DIN1_TMP || DIN4_TMP)
    {
        DOUT0_TMP = 0;
        return 1;
    }

    DOUT0_TMP = 0;
    DOUT1_TMP = 1;
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN0_TMP || !DIN1_TMP || DIN4_TMP)
    {
        DOUT1_TMP = 0;
        return 1;
    }

    DOUT1_TMP = 0;
    DOUT4_TMP = 1;
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN0_TMP || DIN1_TMP || !DIN4_TMP)
    {
        DOUT4_TMP = 0;
        return 1;
    }

    DOUT4_TMP = 0;
    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static uint8_t SelftestDout235()
{
    if (DIN2_TMP || DIN3_TMP || DIN5_TMP)
    {
        return 1;
    }
    DOUT2_TMP = 1;
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (!DIN2_TMP || DIN3_TMP || DIN5_TMP)
    {
        DOUT2_TMP = 0;
        return 1;
    }
    DOUT2_TMP = 0;
    DOUT3_TMP = 1;
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (DIN2_TMP || !DIN3_TMP || DIN5_TMP)
    {
        DOUT3_TMP = 0;
        return 1;
    }
    DOUT3_TMP = 0;

    DOUT5_TMP = 1;
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (DIN2_TMP || DIN3_TMP || !DIN5_TMP)
    {
        DOUT5_TMP = 0;
        return 1;
    }
    DOUT5_TMP = 0;

    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static uint8_t SelftestDout67Ana0()
{
    counter0 = 0;
    counter1 = 0;
    counter2 = 0;

    DOUT6_TMP = 0;
    DOUT7_TMP = 0;
    uwParm_RAMPOS = 0;
    uwTimer3 = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        counter0++;
        Hs2ReadAIN0();
    }

    Rs232Write(counter0);
    Rs232Write(counter1);
    Rs232Write(counter2);
    Rs232Write(uwParm_RAMPOS);

    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        while (1)
        {
            BlinkDOUT6_Slow();
        }

        return 1;
    }
    else
    {
        while (1)
        {
            BlinkDOUT6_Fast();
        }
    }

    DOUT6_TMP = 1;
    uwParm_RAMPOS = 0;
    uwTimer3 = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < 3750)
    {
        DOUT6_TMP = 0;
        return 1;
    }
    DOUT6_TMP = 0;
    uwParm_RAMPOS = 0;
    uwTimer3 = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    DOUT7_TMP = 1;
    uwParm_RAMPOS = 0;
    uwTimer3 = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < 3750)
    {
        DOUT7_TMP = 0;
        return 1;
    }
    DOUT7_TMP = 0;
    uwParm_RAMPOS = 0;
    uwTimer3 = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }

    return 0;
}

static uint8_t SelftestComRS232()
{
    trisc6 = 0;
    trisc7 = 1;
    TXSTA = 0x22;
    RCSTA = 0x90;
    SPBRG = 0x0F;
    RCREG = 0;
    spen = 1;
    oerr = 0;
    ferr = 0;
    cren = 1;
    txen = 1;
    rcie = 0;
    rcif = 0;

    TXREG = 0x55;

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!trmt)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!rcif)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    if (RCREG != 0x55)
        return 1;

    TXREG = 0xAA;

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!trmt)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!rcif)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    if (RCREG != 0xAA)
        return 1;

    return 0;
}

static void InitCpu()
{
    output_d(0x08);
    output_b(0x00);
    setup_counters(RTCC_INTERNAL, RTCC_DIV_4);
    port_b_pullups(0);

    set_tris_a(0xFF);
    set_tris_b(0xC0);
    set_tris_c(0xFF);
    set_tris_d(0x00);
    set_tris_e(0x07);

    ADCON1 = 0x85;
    ADCON0 = 0x81;

    set_timer0(8);
    enable_interrupts(GLOBAL);
    enable_interrupts(INT_TIMER0);
}

#fuses HS, NOWDT, PROTECT, NOBROWNOUT, PUT, NOLVP
#use delay(clock = 20000000)
#reserve 0x6D
#reserve 0xEB : 0xF0
#zero_ram

void main()
{
    uint8_t ubSignal;
    uint8_t i;

    InitCpu();
    Hs2InitVariables();
    Hs2ReadDINs();
    Hs2InitParameters();

    for (i = 0; i < 2; i = i + 1)
    {
        DOUT2_TMP = 1;
        DELAY_MS(100);
        DOUT2_TMP = 0;
        DELAY_MS(100);
    }

    Rs232InitTx();
    Rs232Write(0xFFFF);

    if (ubDilSwitch == 0x0F)
    {
        mHS2_SET_HS2_FULL;
        Selftest();
    }
    if (ubDilSwitch == 0x0E)
    {
        Selftest();
    }
}

static void BlinkDOUT6_Slow()
{
    DOUT6_TMP = 1;
    DELAY_MS(250);
    DOUT6_TMP = 0;
    DELAY_MS(250);
}

static void BlinkDOUT6_Fast()
{
    DOUT6_TMP = 1;
    DELAY_MS(50);
    DOUT6_TMP = 0;
    DELAY_MS(50);
}

static void BlinkDOUT7()
{
    DOUT7_TMP = 1;
    DELAY_MS(250);
    DOUT7_TMP = 0;
    DELAY_MS(250);
}

static void Rs232InitTx()
{
    uint8_t data;
    data = 'v';

    RCSTA = 0x90; // 1001 0000
    trisc6 = 0;
    trisc7 = 1;

    // TRANSMIT STATUS AND CONTROL REGISTER
    TXSTA = 0x22; // 0010 0010

    SPBRG = 0x20; // 9600 Baud
}

static void Rs232Write(uint16_t input)
{
    uint8_t output[6]; // Room for 6 characters + null terminator
    uint8_t i;

    transform(input, output);

    for (i = 0; i < 7; i = i + 1)
    {
        while (TRMT == 0)
        {
            ;
        }
        TXREG = output[i];
    }
}

static void transform(uint16_t input, uint8_t* output)
{
    uint8_t digit1;
    uint8_t digit2;
    uint8_t digit3;
    uint8_t digit4;
    uint8_t digit5;

    if (input == 0xFFFF)
    {
        // Error handling: Input is max value
        output[0] = 'E';
        output[1] = 'R';
        output[2] = 'R';
        output[3] = ' ';
        output[4] = ' ';
        output[5] = '\n';
        return;
    }

    // Extracting individual digits
    digit1 = input / 10000;
    digit2 = (input / 1000) % 10;
    digit3 = (input / 100) % 10;
    digit4 = (input / 10) % 10;
    digit5 = input % 10;

    // Converting digits to ASCII by adding offset
    output[0] = digit1 + '0';
    output[1] = digit2 + '0';
    output[2] = digit3 + '0';
    output[3] = digit4 + '0';
    output[4] = digit5 + '0';

    output[5] = '\n';
}
