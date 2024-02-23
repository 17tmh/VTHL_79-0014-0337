#include "Testing.h"
#include "stm32g0xx_hal.h"
#include "stopwatch_helper.h"

#define TEST0_Pin       GPIO_PIN_0
#define TEST0_GPIO_Port GPIOF
#define TEST1_Pin       GPIO_PIN_1
#define TEST1_GPIO_Port GPIOF

static stopwatch_t test_stopwatchFine1;
static stopwatch_t test_stopwatchCoarse1;

static void TestPins_Init();

void Testing_Init()
{
    InitStopWatchHelper();
    TestPins_Init();
}

void test_StartStopwatchFine1()
{
    StopwatchFineStart(&test_stopwatchFine1);
}

void test_StopStopwatchFine1()
{
    StopwatchFineStop(&test_stopwatchFine1);
}

void test_ResetStopwatchFine1()
{
    StopwatchFineReset(&test_stopwatchFine1);
}

void test_StartStopwatchCoarse1()
{
    StopwatchCoarseStart(&test_stopwatchCoarse1);
}

void test_StopStopwatchCoarse1()
{
    StopwatchCoarseStop(&test_stopwatchCoarse1);
}

void test_ResetStopwatchCoarse1()
{
    StopwatchCoarseReset(&test_stopwatchCoarse1);
}

void test_pin0_on()
{
    HAL_GPIO_WritePin(TEST0_GPIO_Port, TEST0_Pin, SET);
}
void test_pin0_off()
{
    HAL_GPIO_WritePin(TEST0_GPIO_Port, TEST0_Pin, RESET);
}
void test_pin0_toggle()
{
    HAL_GPIO_TogglePin(TEST0_GPIO_Port, TEST0_Pin);
}

void test_pin1_on()
{
    HAL_GPIO_WritePin(TEST1_GPIO_Port, TEST1_Pin, SET);
}
void test_pin1_off()
{
    HAL_GPIO_WritePin(TEST1_GPIO_Port, TEST1_Pin, RESET);
}
void test_pin1_toggle()
{
    HAL_GPIO_TogglePin(TEST1_GPIO_Port, TEST1_Pin);
}

static void TestPins_Init()
{
    __HAL_RCC_GPIOF_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOF, TEST0_Pin | TEST1_Pin, GPIO_PIN_RESET);

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin   = TEST0_Pin | TEST1_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);
}
