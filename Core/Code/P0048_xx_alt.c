#include "P0048_xx_alt.h"
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include "stm32g0xx_hal.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "Hs2Booster.h"
#include "Hs2DipSwitsch.h"
#include "Hs2Boost100V.h"
#include "Hs2TaskHelper.h"

#define P0048_xx_VERSION_MAJOR 48
#define P0048_24_VERSION_MINOR 25
#define P0048_03_VERSION_MINOR 3

typedef enum v_t_tag
{
    V25,
    V03,
} v_t;

#define DEFAULT_BOOST_TIME_MS 4
#define NUMBER_OF_BLINKS      3

enum
{
    HS2_MODE_0          = 0,
    HS2_MODE_1          = 1,
    HS2_MODE_2          = 2,
    HS2_MODE_3_SELFTEST = 3,
    HS2_MODE_4          = 4,
    HS2_MODE_5          = 5,
    HS2_MODE_6          = 6,
    HS2_MODE_7          = 7,
    HS2_MODE_8          = 8,
};

static void    Task_P0048_25_alt();
static void    Task_P0048_03_alt();

static uint8_t  GetMajorVersion_P0048_xx();
static void     Task(v_t version);
static void     InitFirmware(v_t version);
static void     InitHardware();
static uint32_t GetBoostTicks(uint8_t switchBits);
static void     StartupBlinky();

uint8_t GetMajorVersion_P0048_25_alt()
{
    return GetMajorVersion_P0048_xx();
}

uint8_t GetMinorVersion_P0048_25_alt()
{
    return P0048_24_VERSION_MINOR;
}

uint8_t GetMajorVersion_P0048_03_alt()
{
    return GetMajorVersion_P0048_xx();
}

uint8_t GetMinorVersion_P0048_03_alt()
{
    return P0048_03_VERSION_MINOR;
}

static uint8_t GetMajorVersion_P0048_xx()
{
    return P0048_xx_VERSION_MAJOR;
}

void P0048_25_main_alt()
{
    InitHardware();
    InitFirmware(V25);

    Hs2TaskHelper_Start(Task_P0048_25_alt);

    while(true)
    {;}
}

void P0048_03_main_alt()
{
    InitHardware();
    InitFirmware(V03);

    Hs2TaskHelper_Start(Task_P0048_03_alt);

    while(true)
    {;}
}

/* Call every 200us */
void Task_P0048_25_alt()
{
    Task(V25);
}

/* Call every 200us */
void Task_P0048_03_alt()
{
    Task(V03);
}

static void Task(v_t version)
{
    Hs2DIn_Update();
    switch (version)
    {
    case V25:
        Hs2BoosterRun(BOOSTERS_FOUR);
        break;
    case V03:
        Hs2BoosterRun(BOOSTERS_TWO);
        break;
    default:
        assert(0);
    }
    Hs2DOut_Update();
    Hs2Boost100V_Update();
}

static void InitFirmware(v_t version)
{
    Hs2_BOOST_Disable();
    uint32_t boostTicks;
    switch (version)
    {
    case V25:
        boostTicks = GetBoostTicks(4);
        Hs2BoosterInit(BOOSTERS_FOUR, boostTicks);
        break;
    case V03:
        boostTicks = GetBoostTicks(2);
        Hs2BoosterInit(BOOSTERS_TWO, boostTicks);
        break;
    default:
        assert(0);
    }
    StartupBlinky();
}

static void InitHardware()
{
    Hs2DipSwitch_Init();
    Hs2DIn_Init();
    Hs2DOut_Init();
    Hs2Boost100V_Init();
    Hs2TaskHelper_Init();
}

static uint32_t GetBoostTicks(uint8_t switchBits)
{
    uint8_t BoostTimeInMs = DEFAULT_BOOST_TIME_MS;

    switch (Hs2DipSwitch_GetValueXBit(switchBits))
    {
    case HS2_MODE_0:
        BoostTimeInMs = DEFAULT_BOOST_TIME_MS;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_1:
        BoostTimeInMs = 3;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_2:
        BoostTimeInMs = 5;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_3_SELFTEST:
        // not implemented
        break;
    case HS2_MODE_4:
        BoostTimeInMs = 6;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_5:
        BoostTimeInMs = 7;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_6:
        BoostTimeInMs = 8;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_7:
        BoostTimeInMs = 10;
        Hs2_BOOST_Enable();
        break;
    case HS2_MODE_8:
        BoostTimeInMs = 12;
        Hs2_BOOST_Enable();
        break;
    default:
        // stay disabled in all other cases
        break;
    }

    return BoostTimeInMs * 5;
}

static void StartupBlinky()
{
    for (uint8_t i = 0; i < NUMBER_OF_BLINKS; i++)
    {
        Hs2DOut_Set(5, LEVEL_HIGH);
        Hs2DOut_Update();
        HAL_Delay(250);
        Hs2DOut_Set(5, LEVEL_LOW);
        Hs2DOut_Update();
        HAL_Delay(250);
    }
}
