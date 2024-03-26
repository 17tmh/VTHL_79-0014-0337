#include "TestProcedures.h"
#include "Hs2DOut.h"
#include "Hs2DIn.h"
#include "Hs2DipSwitsch.h"
#include "Hs2BoostOut.h"
#include "Hs2Rs232.h"
#include "Hs2Adc.h"
#include "Hs2TaskHelper.h"
#include "stm32g0xx_hal.h"
#include <assert.h>

static void TestProcedures_DOUT_main();
static void TestProcedures_DIN_main();
static void TestProcedures_DIP_main();
static void TestProcedures_RS232_main();
static void TestProcedures_ADC_0V_main();
static void TestProcedures_ADC_10V_main();

static void FanucSimulator_main();

static void Task();
static void TestProcedures_TaskHelper_main();

static void ErrorLoop();
static void TestProcedures_ADC_main(bool errorWhenIsGreater, uint32_t threshold);
static void ChristmasTree(bool on);

static void Init();
static void StartVisulization();
// static void ErrorVisulization();

static void Toggle_DOUT0_OnOff(uint32_t time);
static void Toggle_DOUT1_OnOff(uint32_t time);
static void Toggle_DOUT2_OnOff(uint32_t time);
static void Toggle_DOUT3_OnOff(uint32_t time);
static void Toggle_DOUT4_OnOff(uint32_t time);
static void Toggle_DOUT5_OnOff(uint32_t time);
static void Toggle_DOUT6_OnOff(uint32_t time);
static void Toggle_DOUT7_OnOff(uint32_t time);

enum
{
    DOUT           = 0,
    DIN            = 1,
    DipSwitch      = 2,
    RS232          = 3,
    ADC_0V         = 4,
    ADC_10V        = 5,
    TaskHelper     = 6,
    FanucSimulator = 7,
};

void TestProcedures_main()
{
    Init();

    uint8_t testNumber = Hs2DipSwitch_GetValueXBit(4);

    StartVisulization();

    switch (testNumber)
    {
    case DOUT:
        TestProcedures_DOUT_main();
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
        ErrorLoop();
        break;
    }
}

static void Init()
{
    Hs2DIn_Init();
    Hs2DipSwitch_Init();

    Hs2DOut_Init();
    Hs2BoostOut_Init();

    Hs2Rs232_Init();
    Hs2Adc_Init();

    Hs2BoostOut_DISABLE();
}

static void StartVisulization()
{
    uint32_t NumberOfBlinks = 3;
    uint32_t time           = 100;

    for (uint32_t i = 0; i < NumberOfBlinks; i++)
    {
        Toggle_DOUT4_OnOff(time);
        Toggle_DOUT5_OnOff(time);
        Toggle_DOUT6_OnOff(time);
        Toggle_DOUT7_OnOff(time);
    }
}

// static void ErrorVisulization()
//{
//
// }

static void TestProcedures_DOUT_main()
{
    uint32_t time = 200;

    while (true)
    {
        Toggle_DOUT0_OnOff(time);
        Toggle_DOUT1_OnOff(time);
        Toggle_DOUT2_OnOff(time);
        Toggle_DOUT3_OnOff(time);
        Toggle_DOUT4_OnOff(time);
        Toggle_DOUT5_OnOff(time);
        Toggle_DOUT6_OnOff(time);
        Toggle_DOUT7_OnOff(time);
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

// Connect RX with TX via a simple cable for this test!
static void TestProcedures_RS232_main()
{
    for (uint8_t data = 0;; data++)
    {
        if (Hs2Rs232_TxHasByteToSend())
            break;

        Hs2Rs232_TxWriteDataRegister(data);

        HAL_Delay(2);

        if (!Hs2Rs232_TxIsCompleted())
            break;

        HAL_Delay(2);

        if (Hs2Rs232_RxGotOverrun())
            break;

        if (!Hs2Rs232_RxHasByteToRead())
            break;

        if (Hs2Rs232_RxReadDataRegister() != data)
            break;

        Hs2DOut_DOUT0_TOGGLE();
        HAL_Delay(20);
    }

    ErrorLoop();
}

// Connect AIN0, AIN1, AIN2 with 0V for this test!
static void TestProcedures_ADC_0V_main()
{
    TestProcedures_ADC_main(true, 50);
}

// Connect AIN0, AIN1, AIN2 with 10V for this test!
static void TestProcedures_ADC_10V_main()
{
    TestProcedures_ADC_main(false, 4050);
}

static void TestProcedures_ADC_main(bool errorWhenIsGreater, uint32_t threshold)
{
    HAL_Delay(500); // Wait until the voltage is reached.

    while (true)
    {
        Hs2Adc_Update();

        if (errorWhenIsGreater)
        {
            if (Hs2Adc_GetAin0() > threshold)
                break;
            if (Hs2Adc_GetAin1() > threshold)
                break;
            if (Hs2Adc_GetAin2() > threshold)
                break;
        }
        else
        {
            if (Hs2Adc_GetAin0() < threshold)
                break;
            if (Hs2Adc_GetAin1() < threshold)
                break;
            if (Hs2Adc_GetAin2() < threshold)
                break;
        }

        Hs2DOut_DOUT0_TOGGLE();
        HAL_Delay(20);
    }

    ErrorLoop();
}

static void ErrorLoop()
{
    bool on = true;

    while (true)
    {
        ChristmasTree(on);
        on = !on;
        HAL_Delay(250);
    }
}

static void ChristmasTree(bool on)
{
    if (on)
    {
        Hs2DOut_DOUT0_SET();
        Hs2DOut_DOUT1_SET();
        Hs2DOut_DOUT2_SET();
        Hs2DOut_DOUT3_SET();
        Hs2DOut_DOUT4_SET();
        Hs2DOut_DOUT5_SET();
        Hs2DOut_DOUT6_SET();
        Hs2DOut_DOUT7_SET();
    }
    else
    {
        Hs2DOut_DOUT0_RESET();
        Hs2DOut_DOUT1_RESET();
        Hs2DOut_DOUT2_RESET();
        Hs2DOut_DOUT3_RESET();
        Hs2DOut_DOUT4_RESET();
        Hs2DOut_DOUT5_RESET();
        Hs2DOut_DOUT6_RESET();
        Hs2DOut_DOUT7_RESET();
    }
}

static void Task()
{
    static uint32_t counter;
    counter++;

    if (counter == 500) // 500*0.2ms = 100ms
    {
        counter = 0;
        Hs2DOut_DOUT0_TOGGLE();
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
    Hs2DOut_DOUT2_TOGGLE();
    HAL_Delay(2000);

    Hs2DOut_DOUT2_TOGGLE();
    Hs2TaskHelper_Init();
    Hs2TaskHelper_Start(Task);

    while (true)
    {
        Hs2DOut_DOUT1_TOGGLE();
        HAL_Delay(1000);
    }
}

static void FanucSimulator_main()
{
    assert(0);
}

static void Toggle_DOUT0_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT0_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT0_TOGGLE();
}

static void Toggle_DOUT1_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT1_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT1_TOGGLE();
}

static void Toggle_DOUT2_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT2_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT2_TOGGLE();
}

static void Toggle_DOUT3_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT3_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT3_TOGGLE();
}

static void Toggle_DOUT4_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT4_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT4_TOGGLE();
}

static void Toggle_DOUT5_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT5_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT5_TOGGLE();
}

static void Toggle_DOUT6_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT6_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT6_TOGGLE();
}

static void Toggle_DOUT7_OnOff(uint32_t time)
{
    HAL_Delay(time);
    Hs2DOut_DOUT7_TOGGLE();
    HAL_Delay(time);
    Hs2DOut_DOUT7_TOGGLE();
}
