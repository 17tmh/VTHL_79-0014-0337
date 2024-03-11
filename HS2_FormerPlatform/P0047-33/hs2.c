/*********************************************************************
 *
 * Modul    : HS2.C
 * Autor    : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Hauptmodul für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Programmgerüst.
 *
 *********************************************************************
 */

// #fuses HS,NOWDT,NOPROTECT                   // Fuses o.k. ? Für Seriencode: PROTECT !
// #use delay(clock=20000000)

//

// #ifdef  CCS_PIC_C
// #define HLTYPE_LITTLE_ENDIAN 1              // Variablen: Low-High Byte Folge
// #endif

//

//
//

//*********************************************************************
//
//  Funktion    : void InitVariables( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Variablen.
//
//*********************************************************************
void HS2InitVariables()
{
    int8* ubPtr;
    int8  ubCnt;

    ubMcCycle = MC_CYCLE_BASIC; // MCYCLE Variablen Init
    ubMcState = MC_CYCLE_BASIC_LOCKED;

    ubTimer0           = 0; // TIMER Variablen Init
    ubTimer1           = 0;
    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubDIN0_OLD = 0;            // HS2 Variablen Init
    ubPtr      = &ubParm_CMD0; // 32 Bytes HOST parameter löschen
    ubCnt      = 32;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;   // Default: aus
    ubParm_PARM_BOOST = 4 * 5; // Default: 4 ms * 5 kHz

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    ubHS2Flags2  = 0;
    ubDilSwitch  = 0;

    for (ubCnt = 0; ubCnt < 50; ubCnt++)
    {
        ubBoostQueue[ubCnt] = 0;
    }

    ubBoostCounter  = 0;
    ubBoostsIn2s    = 0;
    uwNoBoostTime   = 0;
    ubQueuePrescale = 0;
    ubQueueIndex    = 0;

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
    mHS2_CLR_ENABLE_BOOSTER;   // Hier ausgeschaltet wegen Simulator Eingängen!!!
    ubParm_PARM_BOOST = 4 * 5; // 4 ms * 5 kHz
    ubParm_MODE       = ubDilSwitch;
    switch (ubParm_MODE)
    {
    case HS2_MODE_0: // MUT

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_2: // MOT

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_3: // ECO

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_4: // MOT OSC1

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_5: // MOT OSC2

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_6: // MOT OSC3

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_15: // Selbsttest

#ifdef selbsttest
        selftest();
#endif
        break;

    default:

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUSgeschaltet wegen Simulator Eingängen!!!
        break;
    }

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    return;
}

//*********************************************************************
//
//  Funktion    : void HS2ParmSet1( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 1 wird aktiviert
//
//
//*********************************************************************
void HS2ParmSet1(void)
{
    uwParm_POS1      = 1;
    uwParm_POS2      = 1;
    uwParm_POS5      = 1;
    uwParm_POS6      = 1;
    ubParm_PARM_OT1  = 1;
    ubParm_PARM_UT1  = 1;
    ubParm_PARM_OT2  = 1;
    ubParm_PARM_UT2  = 1;
    ubParm_UTREACHED = 1;
    return;
}

//*********************************************************************
//
//  Funktion    : void HS2ParmSet2( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 2 wird aktiviert
//
//
//*********************************************************************
void HS2ParmSet2(void)
{
    ubParm_PARM_OT1  = 0;
    ubParm_PARM_UT1  = 0;
    ubParm_PARM_OT2  = 0;
    ubParm_PARM_UT2  = 0;
    ubParm_UTREACHED = 0;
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
void Hs2ReadDINs(void)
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
//  Funktion    : void Hs2WriteDOUTs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Ausgange entsprechend Processabbild setzen
//
//*********************************************************************
void Hs2WriteDOUTs(void)
{
    disable_interrupts(GLOBAL); // P0047-01/Bra

    if (ubParm_DOUT0 & 0x01)
        DOUT0 = 1;
    else
        DOUT0 = 0;

    if (ubParm_DOUT0 & 0x02)
        DOUT1 = 1;
    else
        DOUT1 = 0;

    if (ubParm_DOUT0 & 0x04)
        DOUT2 = 1;
    else
        DOUT2 = 0;

    if (ubParm_DOUT0 & 0x08)
        DOUT3 = 1;
    else
        DOUT3 = 0;

    if (ubParm_DOUT0 & 0x10)
        DOUT4 = 1;
    else
        DOUT4 = 0;

    if (ubParm_DOUT0 & 0x20)
        DOUT5 = 1;
    else
        DOUT5 = 0;

    if (ubParm_DOUT0 & 0x40)
        DOUT6 = 1;
    else
        DOUT6 = 0;

    if (ubParm_DOUT0 & 0x80)
        DOUT7 = 1;
    else
        DOUT7 = 0;

    enable_interrupts(GLOBAL); // P0047-01/Bra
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
void Hs2ReadAIN0(void)
{
    static int16 uwBuf[4];

    if (!adgo) // Wandlung beendet ?
    {
        uwBuf[3] = uwBuf[2]; // FIFO buffer - the hard way
        uwBuf[2] = uwBuf[1]; // ohne Pointer oder Zeiger
        uwBuf[1] = uwBuf[0];
        uwBuf[0] = ((int16)ADRESH) << 8;
        uwBuf[0] += (int16)ADRESL;
        adgo          = 1;                                         // Nächste Wandlung starten
        uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3]; // Gleitender Mittelwert
    }
}

//*********************************************************************
//
//  Funktion    : int8 Hs2GetSignal( void )
//  Parameter   : -
//  Return      : Signalbyte
//
//  Auswertung der Eingangssignale zur Übergabe an Maschienencyclen
//
//
//*********************************************************************

int8 Hs2GetSignal(void)
{
    int8 ubSig;

    ubSig = MC_SIGNAL_NOP; // Vorbelegen

    if (mHS2_GET_HS2_FLAG_SEEKFINISH) // Gerade fertig mit SEEK ?
    {
        mHS2_CLR_HS2_FLAG_SEEKFINISH; // o.k. -> wird jetzt berücksichtigt

        if (mHS2_GET_HS2_FLAG_PUNCHREQ // Währed SEEK ?
            && mHS2_GET_DIN_START1     // .. und steht noch an ?
        )
        {
            ubSig = MC_SIGNAL_PUNCH; // PUNCH wurde zwischenzeitlich angefordert
        }

        if (mHS2_GET_HS2_FLAG_FORMREQ // Während SEEK
            && mHS2_GET_DIN_START2    // .. und steht noch an ?
        )
        {
            ubSig = MC_SIGNAL_FORM; // FORM  wurde zwischenzeitlich angefordert
        }
    }

    if (mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2) // Hi auf START1 + START2
        return (MC_SIGNAL_NOP);                     // Ungültig

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD) // Punch
    {
        if (mHS2_GET_DIN_STEN)
        {
            switch (ubParm_MODE)
            {
            case 4:
            case 5:
            case 6:
                mHS2_SET_HS2_FLAG_START_OSC;
                ubSig = MC_SIGNAL_OSC_START;
                break;
            default:
                ubSig = MC_SIGNAL_PUNCH;    // Cylce Type 0: Punch
                mHS2_SET_HS2_FLAG_PUNCHREQ; // Request speichern
                break;
            }
        }
        else
        {
            return (MC_SIGNAL_NOP); // Ungültig
        }
    }

    if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START1_OLD) // Hi-Low auf START2
    {
        ubSig = MC_SIGNAL_OSC_STOP; // Cylce Type : Mark
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD) // Lo-Hi auf START2
    {
        if (mHS2_GET_DIN_STEN)
        {
            ubSig = MC_SIGNAL_FORM;    // Cylce Type : Mark
            mHS2_SET_HS2_FLAG_FORMREQ; // Request speichern
        }
        else
        {
            return (MC_SIGNAL_NOP); // Ungültig
        }
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD) // Hi-Low auf START2
    {
        ubSig = MC_SIGNAL_FORM_END; // Cylce Type : Mark
    }

    return ubSig;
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
void Hs2GenerateBoosterSignal(void)
{
    disable_interrupts(GLOBAL); // P0047-01/Bra

    if (!mTIMER_GET_TMR1RUN && ubParm_BOOSTREQ)
    {
        if (mHS2_GET_HS2_FLAG_NO_BOOST)
        {
            ubParm_BOOSTREQ = 0;
        }
        else
        {
            ubBoostCounter++;

            switch (ubParm_BOOSTREQ)
            {
            case HS2_BOOST_REQ0:

                mHS2_CLR_BOOSTREQ_0;
                BOOST0 = 1;
                break;

            case HS2_BOOST_REQ1:

                mHS2_CLR_BOOSTREQ_1;
                BOOST1 = 1;
                break;

            case HS2_BOOST_REQ2:

                mHS2_CLR_BOOSTREQ_2;
                BOOST2 = 1;
                break;

            case HS2_BOOST_REQ3:

                mHS2_CLR_BOOSTREQ_3;
                BOOST3 = 1;
                break;

            default:
                ubParm_BOOSTREQ = 0;
                break;
            }

            if (mHS2_GET_HS2_FLAG_ECO_BOOST)
            {
                ubTimer1 = HS2_BOOSTTIME_35;
                mHS2_CLR_HS2_FLAG_ECO_BOOST;
            }
            else
            {
                ubTimer1 = ubParm_PARM_BOOST;
            }
            mTIMER_SET_TMR1RUN;
        }
    }

    enable_interrupts(GLOBAL); // P0047-01/Bra
}

//--------------------------------------------------------------------------------
//
//  Funktion    : void HS2ParameterCheck( void )
//  Parameter   : Daten in ubParm_xxxx
//  Return      : 0 - O.k.
//                1 - Parameter Fehler
//
// Alle Positionen: 0..4095
// OT / UT Schaltabstände: > 0
// OT :! POS2
//
//--------------------------------------------------------------------------------
int8 HS2ParameterCheck()
{
    if (uwParm_POS1 == 0 || uwParm_POS1 >= 4096)
        return (1);
    if (uwParm_POS2 == 0 || uwParm_POS2 >= 4096)
        return (1);
    if (uwParm_POS5 == 0 || uwParm_POS5 >= 4096)
        return (1);
    if (uwParm_POS6 == 0 || uwParm_POS6 >= 4096)
        return (1);
    if (ubParm_PARM_OT1 == 0)
        return (1);
    if (ubParm_PARM_OT2 == 0)
        return (1);
    if (ubParm_PARM_UT1 == 0)
        return (1);
    if (ubParm_PARM_UT2 == 0)
        return (1);

    return (0);
}

//------------------------------ Ende:HS2.C -------------------------------------
