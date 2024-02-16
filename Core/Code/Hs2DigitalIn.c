#include "Hs2DigitalIn.h"
#include <assert.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "main.h"

#define INPUTNUMBER_MAX 5

static uint8_t dIn;
static uint8_t dInOld;

static bool DInOld_IsHigh(uint8_t inputNumber);

static void init();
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
	dIn = ReadInput() & 0x3F;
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
}

static uint8_t ReadInput()
{
	assert(0);
}
