#include "Hs2DigitalIn.h"
#include <assert.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "main.h"
#include "bitmask.h"

#define INPUTNUMBER_MAX 5

#define DIN0_Pin       GPIO_PIN_0
#define DIN0_GPIO_Port GPIOA
#define DIN1_Pin       GPIO_PIN_1
#define DIN1_GPIO_Port GPIOA
#define DIN2_Pin       GPIO_PIN_2
#define DIN2_GPIO_Port GPIOA
#define DIN3_Pin       GPIO_PIN_3
#define DIN3_GPIO_Port GPIOA
#define DIN4_Pin       GPIO_PIN_4
#define DIN4_GPIO_Port GPIOA
#define DIN5_Pin       GPIO_PIN_5
#define DIN5_GPIO_Port GPIOA

static uint8_t dIn;
static uint8_t dInOld;

static bool DInOld_IsHigh(uint8_t inputNumber);

static void    init();
static uint8_t ReadInput();

void Hs2DInInit()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        init();
    }
}

void Hs2DInUpdate()
{
    dInOld = dIn;
    dIn    = ReadInput() & 0x3F;
}

bool Hs2DIn_IsHigh(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return dIn & (1 << inputNumber);
}

bool Hs2DIn_RisingEdgeDetected(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return !DInOld_IsHigh(inputNumber) && Hs2DIn_IsHigh(inputNumber);
}

bool Hs2DIn_FallingEdgeDetected(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return DInOld_IsHigh(inputNumber) && !Hs2DIn_IsHigh(inputNumber);
}

static bool DInOld_IsHigh(uint8_t inputNumber)
{
    assert(inputNumber <= INPUTNUMBER_MAX);
    return dInOld & (1 << inputNumber);
}

static void init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    /*Configure GPIO pins : DIN0_Pin DIN1_Pin DIN2_Pin DIN3_Pin
                             DIN4_Pin DIN5_Pin  */
    GPIO_InitStruct.Pin  = DIN0_Pin | DIN1_Pin | DIN2_Pin | DIN3_Pin | DIN4_Pin | DIN5_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

static uint8_t ReadInput()
{
    uint8_t result = 0;

    if (HAL_GPIO_ReadPin(DIN0_GPIO_Port, DIN0_Pin))
    {
        result |= BITMASK_00;
    }
    else
    {
        result &= ~BITMASK_00;
    }

    if (HAL_GPIO_ReadPin(DIN1_GPIO_Port, DIN1_Pin))
    {
        result |= BITMASK_01;
    }
    else
    {
        result &= ~BITMASK_01;
    }

    if (HAL_GPIO_ReadPin(DIN2_GPIO_Port, DIN2_Pin))
    {
        result |= BITMASK_02;
    }
    else
    {
        result &= ~BITMASK_02;
    }

    if (HAL_GPIO_ReadPin(DIN3_GPIO_Port, DIN3_Pin))
    {
        result |= BITMASK_03;
    }
    else
    {
        result &= ~BITMASK_03;
    }

    if (HAL_GPIO_ReadPin(DIN4_GPIO_Port, DIN4_Pin))
    {
        result |= BITMASK_04;
    }
    else
    {
        result &= ~BITMASK_04;
    }

    if (HAL_GPIO_ReadPin(DIN5_GPIO_Port, DIN5_Pin))
    {
        result |= BITMASK_05;
    }
    else
    {
        result &= ~BITMASK_05;
    }

    return result;
}
