#include "P0048_25.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "Hs2Booster.h"
#include "SwitchXBit.h"
#include "stm32g0xx_hal.h"
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

#define HS2_FW_VERSION_MAJOR 48
#define HS2_FW_VERSION_MINOR 25

uint8_t New_GetMajorVersion_P0048_25()
{
	return HS2_FW_VERSION_MAJOR;
}

uint8_t New_GetMinorVersion_P0048_25()
{
	return HS2_FW_VERSION_MINOR;
}

void    New_Init_P0048_25()
{

}

void    New_Loop_P0048_25()
{

}

void    New_Task_P0048_25()
{

}
