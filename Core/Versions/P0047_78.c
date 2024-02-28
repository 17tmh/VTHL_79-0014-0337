#include "P0047_78.h"

#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "Hs2Boost100V.h"
#include "Hs2DipSwitsch.h"
#include "Adc.h"
#include "Rs232.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "main.h"

#define HS2_FW_VERSION_MAJOR 47
#define HS2_FW_VERSION_MINOR 78

uint8_t P0047_78_GetMajorVersion()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t P0047_78_GetMinorVersion()
{
    return HS2_FW_VERSION_MINOR;
}

// Add code from old HS2-Firmware here!

void P0047_78_main()
{
}

void Loop_P0047_78()
{
}

void Task_P0047_78()
{
}
