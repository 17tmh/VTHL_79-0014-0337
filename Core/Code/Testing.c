#include "Testing.h"
#include "stm32g0xx_hal.h"
#include "stopwatch_helper.h"

#define TEST0_Pin       GPIO_PIN_0
#define TEST0_GPIO_Port GPIOF
#define TEST1_Pin       GPIO_PIN_1
#define TEST1_GPIO_Port GPIOF

static stopwatch_t test_stopwatchFine1;
static stopwatch_t test_stopwatchCoarse1;

static void Pins_Init();

void Testing_Init()
{
    InitStopWatchHelper();
    Pins_Init();
}

void Testing_StartStopwatchFine1()
{
    StopwatchFineStart(&test_stopwatchFine1);
}

void Testing_StopStopwatchFine1()
{
    StopwatchFineStop(&test_stopwatchFine1);
}

void Testing_ResetStopwatchFine1()
{
    StopwatchFineReset(&test_stopwatchFine1);
}

void Testing_StartStopwatchCoarse1()
{
    StopwatchCoarseStart(&test_stopwatchCoarse1);
}

void Testing_StopStopwatchCoarse1()
{
    StopwatchCoarseStop(&test_stopwatchCoarse1);
}

void Testing_ResetStopwatchCoarse1()
{
    StopwatchCoarseReset(&test_stopwatchCoarse1);
}

void Testing_Pin0_Set()
{
    HAL_GPIO_WritePin(TEST0_GPIO_Port, TEST0_Pin, SET);
}
void Testing_Pin0_Reset()
{
    HAL_GPIO_WritePin(TEST0_GPIO_Port, TEST0_Pin, RESET);
}
void Testing_Pin0_Toggle()
{
    HAL_GPIO_TogglePin(TEST0_GPIO_Port, TEST0_Pin);
}

void Testing_Pin1_On()
{
    HAL_GPIO_WritePin(TEST1_GPIO_Port, TEST1_Pin, SET);
}
void Testing_Pin1_Off()
{
    HAL_GPIO_WritePin(TEST1_GPIO_Port, TEST1_Pin, RESET);
}
void Testing_Pin1_Toggle()
{
    HAL_GPIO_TogglePin(TEST1_GPIO_Port, TEST1_Pin);
}

static void Pins_Init()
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
