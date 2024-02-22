#include "P0048_25.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
// #include "Hs2Booster.h"
#include "SwitchXBit.h"
#include "stm32g0xx_hal.h"
#include <stdint.h>
#include <stdbool.h>
// #include <assert.h>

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

/*********************************************************************
 *
 * Modul	: HS2.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Hauptmodul für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Programmgerüst.
 *
 *********************************************************************
 */
// Es folgen die globalen Variablen

static uint8_t ubParm_MODE;       // 01: Dil Switch
static uint8_t ubParm_DIN0;       // 02: Digitale Eingänge
static uint8_t ubParm_DOUT0;      // 03: Digitale Ausgänge (nur Rücklesen)
static uint8_t ubParm_BOOSTREQ;   // 04: BOOST Output
static uint8_t ubParm_PARM_BOOST; // 05: Boost Time in ms
// static uint16_t uwParm_RAMPOS;     // 06: Ana0
static uint8_t ubDIN0_OLD; // 08: Vorgänger für Flankenerkennung
static uint8_t ubHS2Flags;

static uint8_t ubDilSwitch;

static uint16_t uwBoostAccu;
#define BOOST_ACCU_FULL   30000
#define BOOST_CHARGE_PUMP 5
#define BOOST_ACCU_MIN    27500
#define BOOST_ONE_CHANNEL 625

#define mHS2_GET_HS2_FULL (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FULL (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FULL (ubHS2Flags &= ~0x01)

#define mHS2_GET_SELFTEST (ubHS2Flags & 0x02)
#define mHS2_SET_SELFTEST (ubHS2Flags |= 0x02)
#define mHS2_CLR_SELFTEST (ubHS2Flags &= ~0x02)

#define HS2_BOOST_REQ0 0x01 // 22.07.02/Bra
#define HS2_BOOST_REQ1 0x02 // 22.07.02/Bra
#define HS2_BOOST_REQ2 0x04 // 22.07.02/Bra
#define HS2_BOOST_REQ3 0x08 // 22.07.02/Bra

#define HS2_MAX_OBJECTS 0x08

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0 0x00
#define HS2_MODE_1 0x01
#define HS2_MODE_2 0x02
#define HS2_MODE_3 0x03
#define HS2_MODE_4 0x04
#define HS2_MODE_5 0x05
#define HS2_MODE_6 0x06
#define HS2_MODE_7 0x07
#define HS2_MODE_8 0x08

#define mHS2_GET_DIN0 (ubParm_DIN0 & 0x01)
#define mHS2_SET_DIN0 (ubParm_DIN0 |= 0x01)
#define mHS2_CLR_DIN0 (ubParm_DIN0 &= ~0x01)
#define mHS2_GET_DIN1 (ubParm_DIN0 & 0x02)
#define mHS2_SET_DIN1 (ubParm_DIN0 |= 0x02)
#define mHS2_CLR_DIN1 (ubParm_DIN0 &= ~0x02)
#define mHS2_GET_DIN2 (ubParm_DIN0 & 0x04)
#define mHS2_SET_DIN2 (ubParm_DIN0 |= 0x04)
#define mHS2_CLR_DIN2 (ubParm_DIN0 &= ~0x04)
#define mHS2_GET_DIN3 (ubParm_DIN0 & 0x08)
#define mHS2_SET_DIN3 (ubParm_DIN0 |= 0x08)
#define mHS2_CLR_DIN3 (ubParm_DIN0 &= ~0x08)
#define mHS2_GET_DIN4 (ubParm_DIN0 & 0x10)
#define mHS2_SET_DIN4 (ubParm_DIN0 |= 0x10)
#define mHS2_CLR_DIN4 (ubParm_DIN0 &= ~0x10)
#define mHS2_GET_DIN5 (ubParm_DIN0 & 0x20)
#define mHS2_SET_DIN5 (ubParm_DIN0 |= 0x20)
#define mHS2_CLR_DIN5 (ubParm_DIN0 &= ~0x20)

#define mHS2_GET_DIN0_OLD (ubDIN0_OLD & 0x01)
#define mHS2_SET_DIN0_OLD (ubDIN0_OLD |= 0x01)
#define mHS2_CLR_DIN0_OLD (ubDIN0_OLD &= ~0x01)
#define mHS2_GET_DIN1_OLD (ubDIN0_OLD & 0x02)
#define mHS2_SET_DIN1_OLD (ubDIN0_OLD |= 0x02)
#define mHS2_CLR_DIN1_OLD (ubDIN0_OLD &= ~0x02)
#define mHS2_GET_DIN2_OLD (ubDIN0_OLD & 0x04)
#define mHS2_SET_DIN2_OLD (ubDIN0_OLD |= 0x04)
#define mHS2_CLR_DIN2_OLD (ubDIN0_OLD &= ~0x04)
#define mHS2_GET_DIN3_OLD (ubDIN0_OLD & 0x08)
#define mHS2_SET_DIN3_OLD (ubDIN0_OLD |= 0x08)
#define mHS2_CLR_DIN3_OLD (ubDIN0_OLD &= ~0x08)
#define mHS2_GET_DIN4_OLD (ubDIN0_OLD & 0x10)
#define mHS2_SET_DIN4_OLD (ubDIN0_OLD |= 0x10)
#define mHS2_CLR_DIN4_OLD (ubDIN0_OLD &= ~0x10)
#define mHS2_GET_DIN5_OLD (ubDIN0_OLD & 0x20)
#define mHS2_SET_DIN5_OLD (ubDIN0_OLD |= 0x20)
#define mHS2_CLR_DIN5_OLD (ubDIN0_OLD &= ~0x20)

#define mHS2_GET_DOUT0     (ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT0     (ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT0     (ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT1     (ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT1     (ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT1     (ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT2     (ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT2     (ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT2     (ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT3     (ubParm_DOUT0 & 0x08)
#define mHS2_SET_DOUT3     (ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT3     (ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT4     (ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT4     (ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT4     (ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT5     (ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT5     (ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT5     (ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT6     (ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT6     (ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT6     (ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT7     (ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT7     (ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT7     (ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL (ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT0;                                                                                \
    mHS2_CLR_DOUT1;                                                                                \
    mHS2_CLR_DOUT2;                                                                                \
    mHS2_CLR_DOUT3;                                                                                \
    mHS2_CLR_DOUT4;

#define mHS2_SET_ENABLE_BOOSTER (Hs2_BOOST_Disable())
#define mHS2_CLR_ENABLE_BOOSTER (Hs2_BOOST_Enable())

#define mHS2_GET_BOOSTREQ_0 (ubParm_BOOSTREQ & 0x01)
#define mHS2_SET_BOOSTREQ_0 (ubParm_BOOSTREQ |= 0x01)
#define mHS2_CLR_BOOSTREQ_0 (ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1 (ubParm_BOOSTREQ & 0x02)
#define mHS2_SET_BOOSTREQ_1 (ubParm_BOOSTREQ |= 0x02)
#define mHS2_CLR_BOOSTREQ_1 (ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2 (ubParm_BOOSTREQ & 0x04)
#define mHS2_SET_BOOSTREQ_2 (ubParm_BOOSTREQ |= 0x04)
#define mHS2_CLR_BOOSTREQ_2 (ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3 (ubParm_BOOSTREQ & 0x08)
#define mHS2_SET_BOOSTREQ_3 (ubParm_BOOSTREQ |= 0x08)
#define mHS2_CLR_BOOSTREQ_3 (ubParm_BOOSTREQ &= ~0x08)

#define mHS2_SET_BOOST_0 (Hs2_BOOST0_Set())
#define mHS2_CLR_BOOST_0 (Hs2_BOOST0_Reset())
#define mHS2_SET_BOOST_1 (Hs2_BOOST1_Set())
#define mHS2_CLR_BOOST_1 (Hs2_BOOST1_Reset())
#define mHS2_SET_BOOST_2 (Hs2_BOOST2_Set())
#define mHS2_CLR_BOOST_2 (Hs2_BOOST2_Reset())
#define mHS2_SET_BOOST_3 (Hs2_BOOST3_Set())
#define mHS2_CLR_BOOST_3 (Hs2_BOOST3_Reset())
// Port defines

// static bool DIN0;
// static bool DIN1;
// static bool DIN2;
// static bool DIN3;
// static bool DIN4;
// static bool DIN5;

// static bool DOUT0;
// static bool DOUT1;
// static bool DOUT2;
// static bool DOUT3;
// static bool DOUT4;
// static bool DOUT5;
// static bool DOUT6;
// static bool DOUT7;

// static bool ENBOOST;
// static bool BOOST0;
// static bool BOOST1;
// static bool BOOST2;
// static bool BOOST3;

// static bool SWITCH_BIT1;
// static bool SWITCH_BIT2;
// static bool SWITCH_BIT3;
// static bool SWITCH_BIT4;

static void Hs2InitVariables(void);
static void HS2InitParameters(void);
static void Hs2GenerateBoosterSignal(void);
static void Hs2ReadDINs(void);
// static void Hs2ReadAIN0(void); // never called here!
static void Hs2WriteDOUTs(void);
static void Hs2ProcessDinDout(void);

//--------------------------------------------------------------------------------
//
// Modul	: Timer.H
// Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt	: Header für Timer Modul
//
// Datum    : 02.07.02/Hai (in Arbeit)
//
// Datum    : 31.07.02/Bra P0047-02
//
// Keine statischen Initialisierungen mehr.
// Variablen müssen explizit in "InitVariables" initialisiert werden !!!
//
//--------------------------------------------------------------------------------

#define mTIMER_GET_TMR0RUN (ubTimerFlag & 0x01)
#define mTIMER_GET_TMR1RUN (ubTimerFlag & 0x02)
#define mTIMER_GET_TMR2RUN (ubTimerFlag & 0x04)
#define mTIMER_GET_TMR3RUN (ubTimerFlag & 0x08)

#define mTIMER_SET_TMR0RUN (ubTimerFlag |= 0x01)
#define mTIMER_SET_TMR1RUN (ubTimerFlag |= 0x02)
#define mTIMER_SET_TMR2RUN (ubTimerFlag |= 0x04)
#define mTIMER_SET_TMR3RUN (ubTimerFlag |= 0x08)

#define mTIMER_CLR_TMR0RUN (ubTimerFlag &= ~0x01)
#define mTIMER_CLR_TMR1RUN (ubTimerFlag &= ~0x02)
#define mTIMER_CLR_TMR2RUN (ubTimerFlag &= ~0x04)
#define mTIMER_CLR_TMR3RUN (ubTimerFlag &= ~0x08)

static uint8_t  ubTimer0;
static uint8_t  ubTimer1;
static uint8_t  ubBoostTimer0;
static uint8_t  ubBoostTimer1;
static uint8_t  ubBoostTimer2;
static uint8_t  ubBoostTimer3;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag; // ubTimerFlag.0 = TMR0RUN
                             // ubTimerFlag.1 = TMR1RUN
                             // ubTimerFlag.2 = TMR2RUN
                             // ubTimerFlag.3 = TMR3RUN
                             // ubTimerFlag.4..7 = frei

//---------------------------- Ende: TIMER.C -----------------------------------------

/*********************************************************************
 *
 * Modul	: SELFTEST.H
 * Autor	: Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Deklarationen und Definitionen für Selftest.C
 *
 * Datum    : 13.08.02/Hai
 *
 *
 *********************************************************************
 */

static void    Selftest(void);
static uint8_t SelftestBoost01(void);
static uint8_t SelftestBoost23(void);
static uint8_t SelftestDout014(void);
static uint8_t SelftestDout235(void);

/*------------------------------ Ende: SELFTEST.H -------------------------------------*/

/*********************************************************************
 *
 * Modul    : HS2.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Hauptmodul für HS2
 *
 * Datum    : 22.10.02/Hai
 *
 *
 *********************************************************************
 */

//*********************************************************************
//
//  Funktion    : void InitVariables( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Variablen.
//
//*********************************************************************
static void Hs2InitVariables()
{
    uint8_t* ubPtr;
    uint8_t  ubCnt;

    ubTimer0      = 0; // TIMER Variablen Init
    ubTimer1      = 0;
    ubBoostTimer0 = 0;
    ubBoostTimer1 = 0;
    ubBoostTimer2 = 0;
    ubBoostTimer3 = 0;

    uwBoostAccu = 0;

    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubDIN0_OLD = 0;            // HS2 Variablen Init
    ubPtr      = &ubParm_MODE; // X Bytes HOST parameter löschen
    ubCnt      = HS2_MAX_OBJECTS;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER; // Default: aus

    ubParm_PARM_BOOST = 4 * 5; // Default: 4 ms * 5 kHz

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    return;
}

//*********************************************************************
//
//  Funktion    : void InitParameters( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Maschinenparameter
//
//*********************************************************************
static void HS2InitParameters()
{
    ubParm_MODE = ubDilSwitch;

    switch (ubParm_MODE)
    {
    case HS2_MODE_0:

        ubParm_PARM_BOOST = 4 * 5; // Boosttime: 4 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_1:

        ubParm_PARM_BOOST = 3 * 5; // Boosttime: 3 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_2:

        ubParm_PARM_BOOST = 5 * 5; // Boosttime: 5 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_3:

        mHS2_SET_SELFTEST;
        Selftest();
        break;

    case HS2_MODE_4:

        ubParm_PARM_BOOST = 6 * 5; // Boosttime: 6 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_5:

        ubParm_PARM_BOOST = 7 * 5; // Boosttime: 7 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_6:

        ubParm_PARM_BOOST = 8 * 5; // Boosttime: 8 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_7:

        ubParm_PARM_BOOST = 10 * 5; // Boosttime: 10 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;    // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_8:

        ubParm_PARM_BOOST = 12 * 5; // Boosttime: 12 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;    // Hier EIN-geschaltet - default mode
        break;

    default:

        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void Hs2ReadDINs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Eingänge lesen und im Processabbild abspeichern
//
//*********************************************************************
static void Hs2ReadDINs(void)
{
    ubDIN0_OLD = ubParm_DIN0; // Vorgeschichte für Flankenerkennung

    // Dil-Switch einlesen
    if (Hs2_DIP_VAL1_Get())
        (ubDilSwitch |= 0x01);
    else
        (ubDilSwitch &= ~0x01);

    if (Hs2_DIP_VAL2_Get())
        (ubDilSwitch |= 0x02);
    else
        (ubDilSwitch &= ~0x02);

    if (Hs2_DIP_VAL4_Get())
        (ubDilSwitch |= 0x04);
    else
        (ubDilSwitch &= ~0x04);

    if (Hs2_DIP_VAL8_Get())
        (ubDilSwitch |= 0x08);
    else
        (ubDilSwitch &= ~0x08);

    // DINs einlesen

    if (Hs2_DIN0_Get())
        (ubParm_DIN0 |= 0x01);
    else
        (ubParm_DIN0 &= ~0x01);

    if (Hs2_DIN1_Get())
        (ubParm_DIN0 |= 0x02);
    else
        (ubParm_DIN0 &= ~0x02);

    if (Hs2_DIN2_Get())
        (ubParm_DIN0 |= 0x04);
    else
        (ubParm_DIN0 &= ~0x04);

    if (Hs2_DIN3_Get())
        (ubParm_DIN0 |= 0x08);
    else
        (ubParm_DIN0 &= ~0x08);

    if (Hs2_DIN4_Get())
        (ubParm_DIN0 |= 0x10);
    else
        (ubParm_DIN0 &= ~0x10);

    if (Hs2_DIN5_Get())
        (ubParm_DIN0 |= 0x20);
    else
        (ubParm_DIN0 &= ~0x20);
}

//*********************************************************************
//
//  Funktion    : void Hs2ReadAIN0( void )
//  Parameter   : -
//  Return      : -
//
//  Analogeingang AIN0 lesen ( neuer Wert steht nach 4 Aufrufen
//  zur Verfügung )
//
//*********************************************************************
// #include "../Hs2ReadAIN0.c"

//*********************************************************************
//
//  Funktion    : void Hs2WriteDOUTs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Ausgange entsprechend Processabbild setzen
//
//*********************************************************************
static void Hs2WriteDOUTs(void)
{
    if (ubParm_DOUT0 & 0x01)
        Hs2_DOUT0_Set();
    else
        Hs2_DOUT0_Reset();

    if (ubParm_DOUT0 & 0x02)
        Hs2_DOUT1_Set();
    else
        Hs2_DOUT1_Reset();

    if (ubParm_DOUT0 & 0x04)
        Hs2_DOUT2_Set();
    else
        Hs2_DOUT2_Reset();

    if (ubParm_DOUT0 & 0x08)
        Hs2_DOUT3_Set();
    else
        Hs2_DOUT3_Reset();

    if (ubParm_DOUT0 & 0x10)
        Hs2_DOUT4_Set();
    else
        Hs2_DOUT4_Reset();

    if (ubParm_DOUT0 & 0x20)
        Hs2_DOUT5_Set();
    else
        Hs2_DOUT5_Reset();

    if (ubParm_DOUT0 & 0x40)
        Hs2_DOUT6_Set();
    else
        Hs2_DOUT6_Reset();

    if (ubParm_DOUT0 & 0x80)
        Hs2_DOUT7_Set();
    else
        Hs2_DOUT7_Reset();
}

//*********************************************************************
//
//  Funktion    : void Hs2GenerateBoosterSignal( void )
//  Parameter   : -
//  Return      : -
//
//  Bearbeitung Boostanforderungen
//
//
//*********************************************************************
static void Hs2GenerateBoosterSignal(void)
{
    // Boosttimer bearbeiten
    if (ubBoostTimer0) // Läuft ?
    {
        --ubBoostTimer0; // Ja: zählen
        if (ubBoostTimer0 == 0)
        {
            mHS2_CLR_BOOST_0; // Boostausgang 0 löschen
        }
    }

    if (ubBoostTimer1) // Läuft ?
    {
        --ubBoostTimer1; // Ja: zählen
        if (ubBoostTimer1 == 0)
        {
            mHS2_CLR_BOOST_1; // Boostausgang 1 löschen
        }
    }

    if (ubBoostTimer2) // Läuft ?
    {
        --ubBoostTimer2; // Ja: zählen
        if (ubBoostTimer2 == 0)
        {
            mHS2_CLR_BOOST_2; // Boostausgang 2 löschen
        }
    }

    if (ubBoostTimer3) // Läuft ?
    {
        --ubBoostTimer3; // Ja: zählen
        if (ubBoostTimer3 == 0)
        {
            mHS2_CLR_BOOST_3; // Boostausgang 3 löschen
        }
    }

    //
    // Ladungspumpe akkumulieren
    //
    if (uwBoostAccu < BOOST_ACCU_FULL)
        uwBoostAccu += BOOST_CHARGE_PUMP;

    //
    // Boost Anforderung für Kanal 0 bearbeiten
    //
    if (mHS2_GET_BOOSTREQ_0)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN) // Nur, wenn Kondens. geügend voll
        {
            mHS2_SET_BOOST_0;                  // Boostausgang 0 setzen
            uwBoostAccu -= BOOST_ONE_CHANNEL;  // Entladung simulieren
            ubBoostTimer0 = ubParm_PARM_BOOST; // Timer mit Standard Boostzeit setzen ( 4ms )
        }
        mHS2_CLR_BOOSTREQ_0; // Anforderung wieder löschen
    }

    if (mHS2_GET_BOOSTREQ_1)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN) // Nur, wenn Kondens. geügend voll
        {
            mHS2_SET_BOOST_1;                  // Boostausgang 1 setzen
            uwBoostAccu -= BOOST_ONE_CHANNEL;  // Entladung simulieren
            ubBoostTimer1 = ubParm_PARM_BOOST; // Timer mit Standard Boostzeit setzen ( 4ms )
        }
        mHS2_CLR_BOOSTREQ_1; // Anforderung wieder löschen
    }

    if (mHS2_GET_BOOSTREQ_2)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN) // Nur, wenn Kondens. geügend voll
        {
            mHS2_SET_BOOST_2;                  // Boostausgang 2 setzen
            uwBoostAccu -= BOOST_ONE_CHANNEL;  // Entladung simulieren
            ubBoostTimer2 = ubParm_PARM_BOOST; // Timer mit Standard Boostzeit setzen ( 4ms )
        }
        mHS2_CLR_BOOSTREQ_2; // Anforderung wieder löschen
    }

    if (mHS2_GET_BOOSTREQ_3)
    {
        if (uwBoostAccu >= BOOST_ACCU_MIN) // Nur, wenn Kondens. geügend voll
        {
            mHS2_SET_BOOST_3;                  // Boostausgang 3 setzen
            uwBoostAccu -= BOOST_ONE_CHANNEL;  // Entladung simulieren
            ubBoostTimer3 = ubParm_PARM_BOOST; // Timer mit Standard Boostzeit setzen ( 4ms )
        }
        mHS2_CLR_BOOSTREQ_3; // Anforderung wieder löschen
    }
}

//*********************************************************************
//
//  Funktion    : void Hs2ProcessDinDout( void )
//  Parameter   : -
//  Return      : -
//
//  Verarbeitung der Eingangssignale und setzen der Ausgänge
//
//
//*********************************************************************
static void Hs2ProcessDinDout(void)
{
    // Ausgang DOUT0 bearbeiten
    if (!mHS2_GET_DIN0_OLD && mHS2_GET_DIN0)
    {
        mHS2_SET_BOOSTREQ_0;
        mHS2_SET_DOUT0;
    }

    if (!mHS2_GET_DIN0)
    {
        mHS2_CLR_DOUT0;
        mHS2_CLR_BOOST_0;
    }
    // Ausgang DOUT1 bearbeiten
    if (!mHS2_GET_DIN1_OLD && mHS2_GET_DIN1)
    {
        mHS2_SET_BOOSTREQ_1;
        mHS2_SET_DOUT1;
    }

    if (!mHS2_GET_DIN1)
    {
        mHS2_CLR_DOUT1;
        mHS2_CLR_BOOST_1;
    }

    // Ausgang DOUT2 bearbeiten
    if (!mHS2_GET_DIN2_OLD && mHS2_GET_DIN2)
    {
        mHS2_SET_BOOSTREQ_2;
        mHS2_SET_DOUT2;
    }

    if (!mHS2_GET_DIN2)
    {
        mHS2_CLR_DOUT2;
        mHS2_CLR_BOOST_2;
    }
    // Ausgang DOUT3 bearbeiten
    if (!mHS2_GET_DIN3_OLD && mHS2_GET_DIN3)
    {
        mHS2_SET_BOOSTREQ_3;
        mHS2_SET_DOUT3;
    }

    if (!mHS2_GET_DIN3)
    {
        mHS2_CLR_DOUT3;
        mHS2_CLR_BOOST_3;
    }

    return;
}

//------------------------------ Ende:HS2.C -------------------------------------

//------------------------------------------------------------------
//
// Modul    : TIMER.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Routienen für Zeitgennerierung
//
// Datum    : 02.07.02/Hai (in Arbeit)
//            Version für PIC16F874
//
// Datum    : 31.07.02/Bra P0047-02
//            Vernünftige Kommentare
//
//------------------------------------------------------------------

//------------------------------------------------------------------
//
//  Funktion    : void timer0_isr( void)
//  Parameter   : -
//  Return      : -
//
// Wird mit 5 kHz durch TIMER0 des PIC aufgerufen.
// 2 Kurzzeittimer 0,2 ms * 8 Bit
// 2 Langzeittimer 1,0 ms * 16 Bit
//
// Aufruf des RS-232 Handlers
//
//------------------------------------------------------------------

// Messung am 2023-02-13: Einstellung ist korrekt! Timer-ISR wird alle 200 us aufgerufen!

// #int_timer0
static void timer0_isr()
{
    // set_timer0(0x12);              // Reload Wert
    // enable_interrupts(INT_TIMER0); // Und INT wieder freigeben

    if (!mHS2_GET_SELFTEST)
    {
        Hs2ReadDINs();              // Digitale Eingänge lesen
        Hs2ProcessDinDout();        // Digitale Eingänge verarbeiten
        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
        Hs2WriteDOUTs();            // Digitale Ausgänge schreiben
    }

    if (mTIMER_GET_TMR0RUN) // 1. Kurzzeit-Timer
    {
        if (ubTimer0)           // Läuft ?
            --ubTimer0;         // Ja: zählen
        if (ubTimer0 == 0)      // Abgelaufen ?
            mTIMER_CLR_TMR0RUN; // Ja: Flag löschen
    }

    if (mTIMER_GET_TMR1RUN) // 2. Kurzzeit-Timer, löscht alle BOOSTER
    {
        if (ubTimer1)      // Läuft ?
            --ubTimer1;    // Ja: zählen
        if (ubTimer1 == 0) // Abgelaufen ?
        {
            mTIMER_CLR_TMR1RUN; // Ja: Flag löschen
            if (mHS2_GET_SELFTEST)
            {
                mHS2_CLR_BOOST_0;
                mHS2_CLR_BOOST_1;

                mHS2_CLR_BOOST_2;
                mHS2_CLR_BOOST_3;
            }
        }
    }

    ++ubTimer1msPrescale;        // Vorteiler für Langzeit-Timer: 1 ms
    if (ubTimer1msPrescale >= 5) // Vorteiler = 5
    {
        ubTimer1msPrescale = 0; // Neu aufziehen

        if (mTIMER_GET_TMR2RUN) // 1. Langzeit-Timer
        {
            if (uwTimer2)           // Läuft ?
                --uwTimer2;         // Ja: zählen
            if (uwTimer2 == 0)      // Abgelaufen ?
                mTIMER_CLR_TMR2RUN; // Ja: Flag löschen
        }

        if (mTIMER_GET_TMR3RUN) // 2. Langzeit-Timer
        {
            if (uwTimer3)           // Läuft ?
                --uwTimer3;         // Ja: zählen
            if (uwTimer3 == 0)      // Abgelaufen ?
                mTIMER_CLR_TMR3RUN; // Ja: Flag löschen
        }
    }
}

//---------------- Ende: TIMER.C ----------------------------------------

/*********************************************************************
 *
 * Modul    : selftest.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Routienen für Selbsttest HS2
 *
 * Datum    : 24.10.02/Hai
 *
 *
 *********************************************************************
 */

//------------------------------------------------------------------
//
//  Funktion    : void Selftest( void )
//  Parameter   : -
//  Return      : -
//
//  Endlosschleife
//
//------------------------------------------------------------------

static void Selftest(void)
{
    while (1)
    {
        if (SelftestBoost01())
            break;
        if (SelftestDout014())
            break;

        if (SelftestBoost23())
            break;

        if (SelftestDout235())
            break;
    }
    while (1)
    {
        Hs2ReadDINs();
        switch (ubDilSwitch)
        {
        case 0:
            break;
        case 1:
            if (SelftestBoost01())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
        case 2:
            if (SelftestDout014())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;

        case 3:
            if (SelftestBoost23())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }

            break;
        case 4:
            if (SelftestDout235())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;

        default:
            break;
        }
    }
}

//------------------------------------------------------------------
//
//  Funktion    : uint8_t SelftestBoost01( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------

static uint8_t SelftestBoost01(void)
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (Hs2_DIN5_Get())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    Hs2_BOOST0_Set();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2_DIN5_Get())
    {
        Hs2_BOOST0_Reset();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2_DIN5_Get())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    Hs2_BOOST1_Set();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2_DIN5_Get())
    {
        Hs2_BOOST1_Reset();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : uint8_t SelftestBoost23( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------

static uint8_t SelftestBoost23(void)
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (Hs2_DIN5_Get())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    Hs2_BOOST2_Set();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2_DIN5_Get())
    {
        Hs2_BOOST2_Reset();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2_DIN5_Get())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    Hs2_BOOST3_Set();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2_DIN5_Get())
    {
        Hs2_BOOST3_Reset();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : uint8_t SelftestDout014( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------

static uint8_t SelftestDout014(void)
{
    if (Hs2_DIN0_Get() || Hs2_DIN1_Get() || Hs2_DIN4_Get())
    {
        return 1;
    }

    Hs2_DOUT0_Set();
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2_DIN0_Get() || Hs2_DIN1_Get() || Hs2_DIN4_Get())
    {
        Hs2_DOUT0_Reset();
        return 1;
    }

    Hs2_DOUT0_Reset();
    Hs2_DOUT1_Set();
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2_DIN0_Get() || !Hs2_DIN1_Get() || Hs2_DIN4_Get())
    {
        Hs2_DOUT1_Reset();
        return 1;
    }

    Hs2_DOUT1_Reset();

    Hs2_DOUT4_Set();
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2_DIN0_Get() || Hs2_DIN1_Get() || !Hs2_DIN4_Get())
    {
        Hs2_DOUT4_Reset();
        return 1;
    }

    Hs2_DOUT4_Reset();

    ubTimer0 = 20; // 20ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : uint8_t SelftestDout235( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------

static uint8_t SelftestDout235(void)
{
    if (Hs2_DIN2_Get() || Hs2_DIN3_Get() || Hs2_DIN5_Get())
    {
        return 1;
    }
    Hs2_DOUT2_Set();
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (!Hs2_DIN2_Get() || Hs2_DIN3_Get() || Hs2_DIN5_Get())
    {
        Hs2_DOUT2_Reset();
        return 1;
    }
    Hs2_DOUT2_Reset();
    Hs2_DOUT3_Set();
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2_DIN2_Get() || !Hs2_DIN3_Get() || Hs2_DIN5_Get())
    {
        Hs2_DOUT3_Reset();
        return 1;
    }
    Hs2_DOUT3_Reset();
    ubTimer0 = 20; // 4ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

/*------------------------------ Ende: SELFTEST.C -------------------------------------*/

/*********************************************************************
 *
 * Modul    : Init.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Routiene zur Prozessor Initialisierung
 *
 * Datum    : 22.10.02/Hai
 *            Version für PIC16F874
 *
 *********************************************************************
 */

// static void HwInitPic16f877(void)
//{
//     // output_d(0x08);
//     // output_b(0x00);
//     // setup_counters(RTCC_INTERNAL, RTCC_DIV_4);
//     // port_b_pullups(0);
//
//     // set_tris_a(0xFF);
//     // set_tris_b(0xC0);
//     // set_tris_c(0xFF);
//     // set_tris_d(0x00);
//     // set_tris_e(0x07);
//
//     // ADCON1 = 0x06; // Eingänge alle DIN's
//
//     // set_timer0(12);
//     // enable_interrupts(GLOBAL);
//     // enable_interrupts(INT_TIMER0);
// }

//----------------------- Ende: INIT.C ----------------------------------------

void New_Init_P0048_25()
{
    uint8_t ubCount;

    //    HwInitPic16f877();   // Initialisierung Pic 16F874
    Hs2DInInit();
    Hs2DOutInit();
    SwitchXBit_init();

    Hs2InitVariables();  // Vorbelegen
    Hs2ReadDINs();       // Dip-Switch lesen
    HS2InitParameters(); // Für Parameter muß MODE schon eingelesen sein

    // Lebenszeichen
    for (ubCount = 0; ubCount < 3; ubCount++)
    {
        // 2023-02-13: Achtung, weil der Timer-Interrupt hier schon läfut, haut das mit den 250ms
        // nicht hin.
        //             Tatsächlich sind es ca. 330ms pro DELAY_MS(250).

        mHS2_SET_DOUT5;
        Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
                         //        DELAY_MS(250);
        HAL_Delay(250);
        mHS2_CLR_DOUT5;
        Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
                         //        DELAY_MS(250);
        HAL_Delay(250);
    }
}

void New_Loop_P0048_25()
{
    // empty
}

void New_Task_P0048_25()
{
    timer0_isr();
}
