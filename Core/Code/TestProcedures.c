#include "TestProcedures.h"
#include "Hs2DigitalOut.h"
#include "Hs2DigitalIn.h"
#include "SwitchXBit.h"
#include "Hs2Boost100V.h"
#include "stm32g0xx_hal.h"
#include "Rs232.h"
#include "Adc.h"

static void ChristmasTree(bool on);

void TestProcedures_DOUT_main()
{
    Hs2DOut_Init();

    uint32_t time = 200;

    while (true)
    {
        HAL_Delay(time);
        Hs2_DOUT0_Toggle();
        HAL_Delay(time);
        Hs2_DOUT0_Toggle();

        HAL_Delay(time);
        Hs2_DOUT1_Toggle();
        HAL_Delay(time);
        Hs2_DOUT1_Toggle();

        HAL_Delay(time);
        Hs2_DOUT2_Toggle();
        HAL_Delay(time);
        Hs2_DOUT2_Toggle();

        HAL_Delay(time);
        Hs2_DOUT3_Toggle();
        HAL_Delay(time);
        Hs2_DOUT3_Toggle();

        HAL_Delay(time);
        Hs2_DOUT4_Toggle();
        HAL_Delay(time);
        Hs2_DOUT4_Toggle();

        HAL_Delay(time);
        Hs2_DOUT5_Toggle();
        HAL_Delay(time);
        Hs2_DOUT5_Toggle();

        HAL_Delay(time);
        Hs2_DOUT6_Toggle();
        HAL_Delay(time);
        Hs2_DOUT6_Toggle();

        HAL_Delay(time);
        Hs2_DOUT7_Toggle();
        HAL_Delay(time);
        Hs2_DOUT7_Toggle();
    }
}

void TestProcedures_DIN_main()
{
    Hs2DOut_Init();
    Hs2DIn_Init();

    while (true)
    {
        if (Hs2_DIN0_Get())
            Hs2_DOUT0_Set();
        else
            Hs2_DOUT0_Reset();

        if (Hs2_DIN1_Get())
            Hs2_DOUT1_Set();
        else
            Hs2_DOUT1_Reset();

        if (Hs2_DIN2_Get())
            Hs2_DOUT2_Set();
        else
            Hs2_DOUT2_Reset();

        if (Hs2_DIN3_Get())
            Hs2_DOUT3_Set();
        else
            Hs2_DOUT3_Reset();

        if (Hs2_DIN4_Get())
            Hs2_DOUT4_Set();
        else
            Hs2_DOUT4_Reset();

        if (Hs2_DIN5_Get())
            Hs2_DOUT5_Set();
        else
            Hs2_DOUT5_Reset();
    }
}

void TestProcedures_DIP_main()
{
    Hs2DOut_Init();
    SwitchXBit_Init();

    while (true)
    {
        if (Hs2_DIP_VAL1_Get())
            Hs2_DOUT2_Set();
        else
            Hs2_DOUT2_Reset();

        if (Hs2_DIP_VAL2_Get())
            Hs2_DOUT3_Set();
        else
            Hs2_DOUT3_Reset();

        if (Hs2_DIP_VAL4_Get())
            Hs2_DOUT4_Set();
        else
            Hs2_DOUT4_Reset();

        if (Hs2_DIP_VAL8_Get())
            Hs2_DOUT5_Set();
        else
            Hs2_DOUT5_Reset();
    }
}

// Connect RX with TX via a simple cable for this test!
void TestProcedures_RS232_main()
{
    Hs2DOut_Init();
    Rs232_Init();

    for (uint8_t data = 0;; data++)
    {
        if (Rs232_TxHasByteToSend())
            break;

        Rs232_TxWriteDataRegister(data);

        HAL_Delay(2);

        if (!Rs232_TxIsCompleted())
            break;

        HAL_Delay(2);

        if (Rs232_RxGotOverrun())
            break;

        if (!Rs232_RxHasByteToRead())
            break;

        if (Rs232_RxReadDataRegister() != data)
            break;

        Hs2_DOUT0_Toggle();
        HAL_Delay(20);
    }

    ChristmasTree(true);
    while (true)
    {
        ;
    }
}

static void TestProcedures_ADC_main(bool errorWhenIsGreater, uint32_t threshold)
{
    Hs2DOut_Init();
    Adc_Init();

    HAL_Delay(500); // Wait until the voltage is reached.

    while (true)
    {
        Adc_Run();

        if (errorWhenIsGreater)
        {
            if (Adc_GetAin0() > threshold)
                break;
            if (Adc_GetAin1() > threshold)
                break;
            if (Adc_GetAin2() > threshold)
                break;
        }
        else
        {
            if (Adc_GetAin0() < threshold)
                break;
            if (Adc_GetAin1() < threshold)
                break;
            if (Adc_GetAin2() < threshold)
                break;
        }

        Hs2_DOUT0_Toggle();
        HAL_Delay(20);
    }

    ChristmasTree(true);
    while (true)
    {
        ;
    }
}

// Connect AIN0, AIN1, AIN2 with 0V for this test!
void TestProcedures_ADC_0V_main()
{
    TestProcedures_ADC_main(true, 50);
}

// Connect AIN0, AIN1, AIN2 with 10V for this test!
void TestProcedures_ADC_10V_main()
{
    TestProcedures_ADC_main(false, 4050);
}

static void ChristmasTree(bool on)
{
    if (on)
    {
        Hs2_DOUT0_Set();
        Hs2_DOUT1_Set();
        Hs2_DOUT2_Set();
        Hs2_DOUT3_Set();
        Hs2_DOUT4_Set();
        Hs2_DOUT5_Set();
        Hs2_DOUT6_Set();
        Hs2_DOUT7_Set();
    }
    else
    {
        Hs2_DOUT0_Reset();
        Hs2_DOUT1_Reset();
        Hs2_DOUT2_Reset();
        Hs2_DOUT3_Reset();
        Hs2_DOUT4_Reset();
        Hs2_DOUT5_Reset();
        Hs2_DOUT6_Reset();
        Hs2_DOUT7_Reset();
    }
}
