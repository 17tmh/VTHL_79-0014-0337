#include "Test2.h"
#include "Hs2DigitalOut.h"
#include "Hs2DigitalIn.h"
#include "SwitchXBit.h"
#include "Hs2Boost100V.h"
#include "stm32g0xx_hal.h"
#include "Rs232.h"

static void ChristmasTree(bool on);

void test2_init()
{
    Hs2DOutInit();
    Hs2DInInit();
    SwitchXBit_init();
    Hs2Boost100V_Init();
    Rs232_Init();
}

void test2_task()
{
}

void test2_loop()
{
    static bool on = true;

    ChristmasTree(on);

    on = !on;
    HAL_Delay(200);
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

void test3_loop()
{
    uint32_t time = 200;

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

void test4_loop()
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

void test5_loop()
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

// Connect RX with TX via a simple cable for this test!
void test6_loop()
{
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
