#include "SwitchXBit.h"
#include "BSWI_SwitchS1.h"
#include <assert.h>
#include <stdbool.h>

#define X_MAX 10

static uint16_t GetMaskWithXOnes(uint8_t x);

void SwitchXBit_init()
{
    static bool IsInitialized;
    if (!IsInitialized)
    {
        IsInitialized = true;
        BSWI_Init();
    }
}

uint16_t SwitchXBit_getValue(uint8_t x)
{
    assert(x <= X_MAX);
    return BSWI_ReadSwitchS1() & GetMaskWithXOnes(x);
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
