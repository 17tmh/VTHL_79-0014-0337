#include "P0047_55.h"

#include "Hs2DIn.h"
#include "Hs2DOut.h"
#include "Hs2BoostOut.h"
#include "Hs2DipSwitsch.h"
#include "Hs2Adc.h"
#include "Hs2Rs232.h"
#include "Hs2TaskHelper.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define HS2_FW_VERSION_MAJOR 47
#define HS2_FW_VERSION_MINOR 55

uint8_t P0047_55_GetVersionMajor()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t P0047_55_GetVersionMinor()
{
    return HS2_FW_VERSION_MINOR;
}

// Add code from old HS2-Firmware here!

void P0047_55_main()
{
}
