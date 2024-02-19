#include "SwitchXBit.h"
#include <assert.h>
#include <stdbool.h>
#include "main.h"
#include "bitmask.h"

#define X_MAX 4

#define DIP_VAL1_Pin       GPIO_PIN_0
#define DIP_VAL1_GPIO_Port GPIOD
#define DIP_VAL2_Pin       GPIO_PIN_1
#define DIP_VAL2_GPIO_Port GPIOD
#define DIP_VAL4_Pin       GPIO_PIN_2
#define DIP_VAL4_GPIO_Port GPIOD
#define DIP_VAL8_Pin       GPIO_PIN_3
#define DIP_VAL8_GPIO_Port GPIOD

static uint16_t GetMaskWithXOnes(uint8_t x);

static void     init();
static uint16_t read();

void SwitchXBit_init()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        init();
    }
}

uint16_t SwitchXBit_getValue(uint8_t x)
{
    assert(x <= X_MAX);
    return read() & GetMaskWithXOnes(x);
}

static uint16_t GetMaskWithXOnes(uint8_t x)
{
#define UINT16_MAXONES 16
    assert(x <= UINT16_MAXONES);

    uint16_t result = 0;
    for (uint8_t i = 0; i < x; i++)
    {
        result = result | (1 << i);
    }
    return result;
}

static void init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOD_CLK_ENABLE();

    GPIO_InitStruct.Pin  = DIP_VAL1_Pin | DIP_VAL2_Pin | DIP_VAL4_Pin | DIP_VAL8_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

static uint16_t read()
{
    uint16_t result = 0;

    if (HAL_GPIO_ReadPin(DIP_VAL1_GPIO_Port, DIP_VAL1_Pin))
    {
        result |= BITMASK_00;
    }
    else
    {
        result &= ~BITMASK_00;
    }

    if (HAL_GPIO_ReadPin(DIP_VAL2_GPIO_Port, DIP_VAL2_Pin))
    {
        result |= BITMASK_01;
    }
    else
    {
        result &= ~BITMASK_01;
    }

    if (HAL_GPIO_ReadPin(DIP_VAL4_GPIO_Port, DIP_VAL4_Pin))
    {
        result |= BITMASK_02;
    }
    else
    {
        result &= ~BITMASK_02;
    }

    if (HAL_GPIO_ReadPin(DIP_VAL8_GPIO_Port, DIP_VAL8_Pin))
    {
        result |= BITMASK_03;
    }
    else
    {
        result &= ~BITMASK_03;
    }

    return result;
}
