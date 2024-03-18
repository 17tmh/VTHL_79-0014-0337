#include "P0047_10.h"

#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "Hs2Boost100V.h"
#include "Hs2DipSwitsch.h"
#include "Hs2Adc.h"
#include "Hs2Rs232.h"
#include "Hs2TaskHelper.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "main.h"

#define HS2_FW_VERSION_MAJOR 47 // P0047
#define HS2_FW_VERSION_MINOR 10 // -10

uint8_t P0047_10_GetMajorVersion()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t P0047_10_GetMinorVersion()
{
    return HS2_FW_VERSION_MINOR;
}

// Add code from old HS2-Firmware here!

void P0047_10_main()
{
}
