#include "P0047_10.h"

#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "Hs2Boost100V.h"
#include "SwitchXBit.h"
#include "Adc.h"
#include "Rs232.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "main.h"




#define HS2_FW_VERSION_MAJOR 47 // P0047
#define HS2_FW_VERSION_MINOR 10 // -10

uint8_t GetMajorVersion_P0047_10()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t GetMinorVersion_P0047_10()
{
    return HS2_FW_VERSION_MINOR;
}

// Add code from old HS2-Firmware here!

void Init_P0047_10()
{
}

void Loop_P0047_10()
{
}

void Task_P0047_10()
{
}
