/*********************************************************************
 *
 * Modul    : HS2.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Hauptmodul f�r HS2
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

    ubTimer0           = 0; // TIMER Variablen Init
    ubTimer1           = 0;
    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubDIN0_OLD = 0;            // HS2 Variablen Init
    ubPtr      = &ubParm_MODE; // X Bytes HOST parameter l�schen
    ubCnt      = HS2_MAX_OBJECTS;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;   // Default: aus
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
void HS2InitParameters()
{
    switch (ubParm_MODE)
    {
    case HS2_MODE_0:

        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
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

        ubParm_PARM_BOOST = 5 * 5; // Boosttime: 5 ms * 5 kHz
        mHS2_SET_ENABLE_BOOSTER;   // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_15:

        Selftest();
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
//  Digitale Eing�nge lesen und im Processabbild abspeichern
//
//*********************************************************************
static void Hs2ReadDINs()
{
    // Dil-Switch einlesen
    if (SWITCH_BIT1)
        (ubDilSwitch |= 0x01);
    else
        (ubDilSwitch &= ~0x01);

    if (SWITCH_BIT2)
        (ubDilSwitch |= 0x02);
    else
        (ubDilSwitch &= ~0x02);

    if (SWITCH_BIT3)
        (ubDilSwitch |= 0x04);
    else
        (ubDilSwitch &= ~0x04);

    if (SWITCH_BIT4)
        (ubDilSwitch |= 0x08);
    else
        (ubDilSwitch &= ~0x08);

    // DINs einlesen

    if (DIN0)
        (ubParm_DIN0 |= 0x01);
    else
        (ubParm_DIN0 &= ~0x01);

    if (DIN1)
        (ubParm_DIN0 |= 0x02);
    else
        (ubParm_DIN0 &= ~0x02);

    if (DIN2)
        (ubParm_DIN0 |= 0x04);
    else
        (ubParm_DIN0 &= ~0x04);

    if (DIN3)
        (ubParm_DIN0 |= 0x08);
    else
        (ubParm_DIN0 &= ~0x08);

    if (DIN4)
        (ubParm_DIN0 |= 0x10);
    else
        (ubParm_DIN0 &= ~0x10);

    if (DIN5)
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
//  zur Verf�gung )
//
//*********************************************************************
#include "../Hs2ReadAIN0.h"
#include "../Hs2ReadAIN0.c"

//------------------------------ Ende:HS2.C -------------------------------------
