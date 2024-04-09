#include "TestProcedures.h"
#include "Hs2DOut.h"
#include "Hs2DIn.h"
#include "Hs2DipSwitsch.h"
#include "Hs2BoostOut.h"
#include "Hs2BoostReadyIn.h"
#include "Hs2Rs232.h"
#include "Hs2Adc.h"
#include "Hs2TaskHelper.h"
#include "stm32g0xx_hal.h"
#include <assert.h>

enum
{
    DOUT           = 0,
    BOOSTOUT       = 1,
    DIN            = 2,
    DipSwitch      = 3,
    RS232          = 4,
    ADC_0V         = 5,
    ADC_10V        = 6,
    TaskHelper     = 7,
    FanucSimulator = 8,
};

typedef enum FanucResult_tag
{
    Fanuc_Success,
    Fanuc_AckNotLow,
    Fanuc_AckNoRisingEdgeDetected,
} FanucResult;

static void Init();
static void StartVisulization();
static void ErrorVisulization();

static void TestProcedures_DOUT_main();
static void TestProcedures_BOOSTOUT_main();
static void TestProcedures_DIN_main();
static void TestProcedures_DIP_main();
static void TestProcedures_RS232_main();
static void TestProcedures_ADC_0V_main();
static void TestProcedures_ADC_10V_main();
static void TestProcedures_TaskHelper_main();

static void DOUT0_OnOffSequence(uint32_t time);
static void DOUT1_OnOffSequence(uint32_t time);
static void DOUT2_OnOffSequence(uint32_t time);
static void DOUT3_OnOffSequence(uint32_t time);
static void DOUT4_OnOffSequence(uint32_t time);
static void DOUT5_OnOffSequence(uint32_t time);
static void DOUT6_OnOffSequence(uint32_t time);
static void DOUT7_OnOffSequence(uint32_t time);

static void BOOST0_OnOffSequence(uint32_t time);
static void BOOST1_OnOffSequence(uint32_t time);
static void BOOST2_OnOffSequence(uint32_t time);
static void BOOST3_OnOffSequence(uint32_t time);

static bool ReceivedByteISentMyself(uint8_t data);

static bool AdcValuesAreGreaterThanThreshold(uint32_t threshold);
static bool AdcValuesAreLessThanThreshold(uint32_t threshold);

static void Task();

static void        FanucSimulator_main();
static FanucResult FanucSendTelegram(uint8_t LowByte, uint8_t HighByte, bool MakeError);
static void        REQ_SET();
static void        REQ_RESET();
static bool        ACK_GET();

void TestProcedures_main()
{
    Init();

    Hs2BoostOut_DISABLE();

    StartVisulization();

    uint8_t testNumber = Hs2DipSwitch_GetValueXBit(4);

    switch (testNumber)
    {
    case DOUT:
        TestProcedures_DOUT_main();
        break;
    case BOOSTOUT:
        TestProcedures_BOOSTOUT_main();
        break;
    case DIN:
        TestProcedures_DIN_main();
        break;
    case DipSwitch:
        TestProcedures_DIP_main();
        break;
    case RS232:
        TestProcedures_RS232_main();
        break;
    case ADC_0V:
        TestProcedures_ADC_0V_main();
        break;
    case ADC_10V:
        TestProcedures_ADC_10V_main();
        break;
    case TaskHelper:
        TestProcedures_TaskHelper_main();
        break;
    case FanucSimulator:
        FanucSimulator_main();
        break;
    default:
        assert(0);
        break;
    }

    while (true)
    {
        ErrorVisulization();
    }
}

static void Init()
{
    Hs2DIn_Init();
    Hs2DipSwitch_Init();
    Hs2BoostReadyIn_Init();

    Hs2DOut_Init();
    Hs2BoostOut_Init();

    Hs2Rs232_Init();
    Hs2Adc_Init();
}

static void StartVisulization()
{
    uint32_t NumberOfBlinks = 3;
    uint32_t time           = 20;

    for (uint32_t i = 0; i < NumberOfBlinks; i++)
    {
        DOUT4_OnOffSequence(time);
        DOUT5_OnOffSequence(time);
        DOUT6_OnOffSequence(time);
        DOUT7_OnOffSequence(time);
    }
}

static void ErrorVisulization()
{
    uint32_t time = 100;

    Hs2DOut_DOUT4_SET();
    Hs2DOut_DOUT5_SET();
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();

    HAL_Delay(time);

    Hs2DOut_DOUT4_RESET();
    Hs2DOut_DOUT5_RESET();
    Hs2DOut_DOUT6_SET();
    Hs2DOut_DOUT7_SET();

    HAL_Delay(time);

    Hs2DOut_DOUT4_RESET();
    Hs2DOut_DOUT5_RESET();
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();
}

static void TestProcedures_DOUT_main()
{
    uint32_t time = 200;

    while (true)
    {
        DOUT0_OnOffSequence(time);
        DOUT1_OnOffSequence(time);
        DOUT2_OnOffSequence(time);
        DOUT3_OnOffSequence(time);
        DOUT4_OnOffSequence(time);
        DOUT5_OnOffSequence(time);
        DOUT6_OnOffSequence(time);
        DOUT7_OnOffSequence(time);
    }
}

static void TestProcedures_BOOSTOUT_main()
{
    Hs2BoostOut_ENABLE();
    HAL_Delay(100);

    uint32_t time = 10;

    while (true)
    {
        if (!Hs2BoostReadyIn_IsReady())
        {
            ErrorVisulization();
        }
        else
        {
            BOOST0_OnOffSequence(time);
            HAL_Delay(200);
            BOOST1_OnOffSequence(time);
            HAL_Delay(200);
            BOOST2_OnOffSequence(time);
            HAL_Delay(200);
            BOOST3_OnOffSequence(time);
            HAL_Delay(200);
        }
    }
}

static void TestProcedures_DIN_main()
{
    while (true)
    {
        if (Hs2DIn_DIN0_GET())
            Hs2DOut_DOUT0_SET();
        else
            Hs2DOut_DOUT0_RESET();

        if (Hs2DIn_DIN1_GET())
            Hs2DOut_DOUT1_SET();
        else
            Hs2DOut_DOUT1_RESET();

        if (Hs2DIn_DIN2_GET())
            Hs2DOut_DOUT2_SET();
        else
            Hs2DOut_DOUT2_RESET();

        if (Hs2DIn_DIN3_GET())
            Hs2DOut_DOUT3_SET();
        else
            Hs2DOut_DOUT3_RESET();

        if (Hs2DIn_DIN4_GET())
            Hs2DOut_DOUT4_SET();
        else
            Hs2DOut_DOUT4_RESET();

        if (Hs2DIn_DIN5_GET())
            Hs2DOut_DOUT5_SET();
        else
            Hs2DOut_DOUT5_RESET();
    }
}

static void TestProcedures_DIP_main()
{
    while (true)
    {
        if (Hs2DipSwitch_DIPVAL1_GET())
            Hs2DOut_DOUT2_SET();
        else
            Hs2DOut_DOUT2_RESET();

        if (Hs2DipSwitch_DIPVAL2_GET())
            Hs2DOut_DOUT3_SET();
        else
            Hs2DOut_DOUT3_RESET();

        if (Hs2DipSwitch_DIPVAL4_GET())
            Hs2DOut_DOUT4_SET();
        else
            Hs2DOut_DOUT4_RESET();

        if (Hs2DipSwitch_DIPVAL8_GET())
            Hs2DOut_DOUT5_SET();
        else
            Hs2DOut_DOUT5_RESET();
    }
}

// Connect TX (X3-7) with RX (X3-8) via a simple cable for this test!
static void TestProcedures_RS232_main()
{
    uint8_t data = 0;

    while (true)
    {
        if (!ReceivedByteISentMyself(data))
        {
            ErrorVisulization();
        }
        else
        {
            Hs2DOut_DOUT4_TOGGLE();
        }

        data++;
        HAL_Delay(20);
    }
}

static bool ReceivedByteISentMyself(uint8_t data)
{
    if (Hs2Rs232_TxHasByteToSend())
        return false;

    Hs2Rs232_TxWriteDataRegister(data);

    HAL_Delay(2);

    if (!Hs2Rs232_TxIsCompleted())
        return false;

    HAL_Delay(2);

    if (Hs2Rs232_RxGotOverrun())
        return false;

    if (!Hs2Rs232_RxHasByteToRead())
        return false;

    if (Hs2Rs232_RxReadDataRegister() != data)
        return false;

    return true;
}

// Connect AIN0 (X3-2), AIN1 (X3-4), AIN2 (X3-5) with 0V (X3-1) for this test!
static void TestProcedures_ADC_0V_main()
{
    HAL_Delay(500); // Wait until the voltage is reached.

    while (true)
    {
        Hs2Adc_Update();
        if (AdcValuesAreLessThanThreshold(50))
        {
            Hs2DOut_DOUT4_TOGGLE();
        }
        else
        {
            ErrorVisulization();
        }

        HAL_Delay(20);
    }
}

// Connect AIN0 (X3-2), AIN1 (X3-4), AIN2 (X3-5) with 10V (X3-3) for this test!
static void TestProcedures_ADC_10V_main()
{
    HAL_Delay(500); // Wait until the voltage is reached.

    while (true)
    {
        Hs2Adc_Update();
        if (AdcValuesAreGreaterThanThreshold(4050))
        {
            Hs2DOut_DOUT4_TOGGLE();
        }
        else
        {
            ErrorVisulization();
        }

        HAL_Delay(20);
    }
}

static bool AdcValuesAreGreaterThanThreshold(uint32_t threshold)
{
    if (Hs2Adc_GetAin0() <= threshold)
        return false;
    if (Hs2Adc_GetAin1() <= threshold)
        return false;
    if (Hs2Adc_GetAin2() <= threshold)
        return false;
    return true;
}

static bool AdcValuesAreLessThanThreshold(uint32_t threshold)
{
    if (Hs2Adc_GetAin0() >= threshold)
        return false;
    if (Hs2Adc_GetAin1() >= threshold)
        return false;
    if (Hs2Adc_GetAin2() >= threshold)
        return false;
    return true;
}

static void Task()
{
    static uint32_t counter;
    counter++;

    if (counter == 500) // 500*0.2ms = 100ms
    {
        counter = 0;
        Hs2DOut_DOUT4_TOGGLE();
    }
}

static void TestProcedures_TaskHelper_main()
{
    Hs2TaskHelper_Init();
    assert(Hs2TaskHelper_IsInitialized());
    Hs2TaskHelper_Start(Task);
    assert(Hs2TaskHelper_IsRunning());
    HAL_Delay(2000);

    Hs2TaskHelper_DeInit();
    assert(!Hs2TaskHelper_IsInitialized());
    assert(!Hs2TaskHelper_IsRunning());
    Hs2DOut_DOUT5_TOGGLE();
    HAL_Delay(2000);

    Hs2TaskHelper_Init();
    Hs2TaskHelper_Start(Task);

    while (true)
    {
        Hs2DOut_DOUT5_TOGGLE();
        HAL_Delay(500);
    }
}

/*
 * Fanuc protocol documentation: 79-0000-0007-14-MAN10GB.pdf
 *
 * RS232: TX of this HS2-A3    --> RX    of HS2-Ax with Fanuc-Interface (DUT)
 * REQ:   DOUT0 of this HS2-A3 --> DIN0  of HS2-Ax with Fanuc-Interface (DUT)
 * ACK:   DIN0  of this HS2-A3 --> DOUT7 of HS2-Ax with Fanuc-Interface (DUT)
 */
static void FanucSimulator_main()
{
#define TELEGRAMSIZE 5

    HAL_Delay(3000);

    while (true)
    {
        bool MakeError = Hs2DIn_DIN1_GET();
        if (FanucSendTelegram(0x01, 0x00, MakeError) != Fanuc_Success)
        {
            ErrorVisulization();
        }

        HAL_Delay(50);
    }
}

static FanucResult FanucSendTelegram(uint8_t LowByte, uint8_t HighByte, bool MakeError)
{
    REQ_SET();
    HAL_Delay(5);
    REQ_RESET();

    if (ACK_GET())
    {
        return Fanuc_AckNotLow;
    }

    uint8_t telegram[TELEGRAMSIZE];

    telegram[0] = 0x00;
    telegram[1] = 0x00;
    telegram[2] = HighByte;
    telegram[3] = LowByte;
    telegram[4] = 0x0A;

    Hs2Rs232_TransmitData(telegram, TELEGRAMSIZE);
    if (MakeError)
    {
        telegram[3]++;
    }
    Hs2Rs232_TransmitData(telegram, TELEGRAMSIZE);

    uint32_t start = HAL_GetTick();
    while (HAL_GetTick() < start + 5)
    {
        if (ACK_GET())
        {
            return Fanuc_Success;
        }
    }

    return Fanuc_AckNoRisingEdgeDetected;
}

static void REQ_SET()
{
    Hs2DOut_DOUT0_SET();
}

static void REQ_RESET()
{
    Hs2DOut_DOUT0_RESET();
}

static bool ACK_GET()
{
    return Hs2DIn_DIN0_GET();
}

static void DOUT0_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT0_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT0_RESET();
    HAL_Delay(time);
}

static void DOUT1_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT1_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT1_RESET();
    HAL_Delay(time);
}

static void DOUT2_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT2_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT2_RESET();
    HAL_Delay(time);
}

static void DOUT3_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT3_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT3_RESET();
    HAL_Delay(time);
}

static void DOUT4_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT4_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT4_RESET();
    HAL_Delay(time);
}

static void DOUT5_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT5_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT5_RESET();
    HAL_Delay(time);
}

static void DOUT6_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT6_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT6_RESET();
    HAL_Delay(time);
}

static void DOUT7_OnOffSequence(uint32_t time)
{
    Hs2DOut_DOUT7_SET();
    HAL_Delay(time);
    Hs2DOut_DOUT7_RESET();
    HAL_Delay(time);
}

static void BOOST0_OnOffSequence(uint32_t time)
{
    Hs2BoostOut_BOOST0_SET();
    HAL_Delay(time);
    Hs2BoostOut_BOOST0_RESET();
    HAL_Delay(time);
}

static void BOOST1_OnOffSequence(uint32_t time)
{
    Hs2BoostOut_BOOST1_SET();
    HAL_Delay(time);
    Hs2BoostOut_BOOST1_RESET();
    HAL_Delay(time);
}

static void BOOST2_OnOffSequence(uint32_t time)
{
    Hs2BoostOut_BOOST2_SET();
    HAL_Delay(time);
    Hs2BoostOut_BOOST2_RESET();
    HAL_Delay(time);
}

static void BOOST3_OnOffSequence(uint32_t time)
{
    Hs2BoostOut_BOOST3_SET();
    HAL_Delay(time);
    Hs2BoostOut_BOOST3_RESET();
    HAL_Delay(time);
}
