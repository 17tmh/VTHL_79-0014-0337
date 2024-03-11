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

// #fuses HS,NOWDT,PROTECT                   // Fuses o.k. ? Für Seriencode: PROTECT !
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

    ubComCtrl = 0; // ASY232 Flags Init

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
    switch (ubParm_MODE)
    {
    case HS2_MODE_0: // HKL NG10, 20to Zylinder, 100 mm Poti

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_1: // HKL NG10, 20to Zylinder, 50 mm Poti

        HS2ParmSet2();           // Parametersatz Nr. 2
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_2: // HKL NG10, 30to Zylinder, 50 mm Poti

        HS2ParmSet3();           // Parametersatz Nr. 3
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_14: // HKL NG10, 20to Zylinder, 100 mm Poti

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;

    default:

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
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
//	Meßsystem: 100 % Hub = 100 mm
//
//*********************************************************************
void HS2ParmSet1(void)
{
    ubParm_PARM_OT1  = 64; // 1,6 mm
    ubParm_PARM_UT1  = 84; // 2,0 mm
    ubParm_PARM_OT2  = 26; // 0,6 mm
    ubParm_PARM_UT2  = 18; // 0,4 mm
    ubParm_UTREACHED = 60; // 1,0 mm = PARM_UT1 * 3/4  P0047-04/Bra

    uwParm_POS1  = 120; //  3 mm unter Anschlag
    uwParm_POS2  = 200; //  5 mm unter Anschlag
    uwParm_POS5  = 400; // 10 mm unter Anschlag
    uwParm_POS6  = 240; //  6 mm unter Anschlag
    ubParm_TIME2 = 100; // 100 ms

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
//	Meßsystem: 100 % Hub = 50 mm für 20t Antrieb
//
//*********************************************************************
void HS2ParmSet2(void)
{
    ubParm_PARM_OT1  = 131; // 1,6 mm
    ubParm_PARM_UT1  = 164; // 2,0 mm
    ubParm_PARM_OT2  = 49;  // 0,6 mm
    ubParm_PARM_UT2  = 33;  // 0,4 mm
    ubParm_UTREACHED = 120; // 1,0 mm = PARM_UT1 * 3/4  P0047-04/Bra

    uwParm_POS1  = 240; //  3 mm unter Anschlag
    uwParm_POS2  = 400; //  5 mm unter Anschlag
    uwParm_POS5  = 800; // 10 mm unter Anschlag
    uwParm_POS6  = 480; //  6 mm unter Anschlag
    ubParm_TIME2 = 100; // 100 ms

    return;
}

//*********************************************************************
//
//  Funktion    : void HS2ParmSet3( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 3 wird aktiviert
//
//	Meßsystem: 100 % Hub = 50 mm für 30t Antrieb
//
//*********************************************************************
void HS2ParmSet3(void)
{
    ubParm_PARM_OT1  = 90;  // 1,1 mm
    ubParm_PARM_UT1  = 123; // 1,5 mm
    ubParm_PARM_OT2  = 49;  // 0,6 mm
    ubParm_PARM_UT2  = 33;  // 0,4 mm
    ubParm_UTREACHED = 90;  // 1,1 mm = PARM_UT1 * 3/4  P0047-04/Bra

    uwParm_POS1  = 240; //  3 mm unter Anschlag
    uwParm_POS2  = 400; //  5 mm unter Anschlag
    uwParm_POS5  = 800; // 10 mm unter Anschlag
    uwParm_POS6  = 480; //  6 mm unter Anschlag
    ubParm_TIME2 = 100; // 100 ms

    return;
}

//*********************************************************************
//
//  Funktion    : int8 Hs2MessageHandler( void )
//  Parameter   : Zustand, 0 für normale Abarbeitung
//  Return      : Signal
//
//  Bearbeitung eingehender Kommandos
//
// 08.10.02/Bra - Initialisierung des Message Handers !
//
//*********************************************************************

int8 Hs2MessageHandler(int8 ubFlag)
{
    static int8 ubState = 0;
    int8        ubSignal;

    if (ubFlag == 1) // P0047-03: Initialisierung
        ubState = 0;

    ubSignal = MC_SIGNAL_NOP; // Vorbelegen

    switch (ubState) // Zustandsautomat für Message-Puffer
    {
    case HS2_MSG_INIT: // Empfang aktivieren

        mASY232_CLR_COM_CTRL;
        mASY232_SET_RX_FLAG;
        ubState = HS2_MSG_WAIT_REC;
        break;

    case HS2_MSG_WAIT_REC: // Auf RX Telegramm (4 Bytes) warten

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG)
            ubState = HS2_MSG_CHK_DATA;

        if (mASY232_GET_ERR_COM_FLAG)
            ubState = HS2_MSG_INIT;
        break;

    case HS2_MSG_CHK_DATA: // RX Telegramm Checksum prüfen

        if ((ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]) == ubComBuffer[3])
            ubState = HS2_MSG_PROCESS_DATA;
        else
            ubState = HS2_MSG_DATA_ERROR;

        break;

    case HS2_MSG_DATA_ERROR: // RX Telegramm mit falscher Checksum erhalten

        ubComBuffer[0] = HS2_ACK_ERROR;
        ubState        = HS2_MSG_TX_ACK;
        break;

    case HS2_MSG_PROCESS_DATA: // Gültiges TX Telegramm verarbeiten

        switch (ubComBuffer[0]) // Byte 0: ist der Command Request
        {
        case HS2_REQ_WRITE_1BYTE: // Schreibe 1 Byte

            // Bei aktivem zyklus werden nur Kommandos zugelassen
            //
            if (mHS2_GET_HS2_FLAG_ACK_BUSY && (ubComBuffer[1] > 0x02))
            {
                ubComBuffer[0] = HS2_ACK_BUSY; // Zugriff auf Variablen Zurückweisen
                ubState        = HS2_MSG_TX_ACK;
                break;
            }

            if (!Hs2WriteData()) // Schreiben ausführen
            {
                if (HS2ParameterCheck() == 0) // Wurden Parameter geändert ?
                    mHS2_SET_FLAG0_PARMOK;    // Parameter o.k.
                else
                    mHS2_CLR_FLAG0_PARMOK; // Parameter nicht o.k.

                if (ubComBuffer[1] == 0x00) // Kommando wird ausgelöst ?
                {
                    switch (ubComBuffer[2]) // CMD0 Kommando auswerten
                    {
                    case HS2_CMD_RESET: // Kommando: RESET

                        ubSignal = MC_SIGNAL_RESET;
                        break;

                    case HS2_CMD_HOME: // Kommando: HOME

                        ubSignal = MC_SIGNAL_HOME;
                        break;

                    case HS2_CMD_SEEK: // Kommando: SEEK

                        if (ubParm_PARM0 == 0)
                            ubSignal = MC_SIGNAL_SEEK_UD_POS1;
                        else if (ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_SEEK_UD_POS2;
                        else
                            ubSignal = MC_SIGNAL_NOP; // Fehlerbehandlung ???
                        break;

                    case HS2_CMD_PUNCH: // Kommando: PUNCH

                        ubSignal = MC_SIGNAL_PUNCH;
                        break;

                    case HS2_CMD_FORM: // Kommando: FORM

                        ubSignal = MC_SIGNAL_FORM;
                        break;

                    case HS2_CMD_WHEEL_ON: // Kommando: WHEEL ON

                        ubSignal = MC_SIGNAL_WHEEL_ON;
                        break;

                    case HS2_CMD_WHEEL_OFF: // Kommando: WHEEL OFF

                        ubSignal = MC_SIGNAL_WHEEL_OFF;
                        break;

                    case HS2_CMD_JOG: // Kommando: JOG

                        if (ubParm_PARM0 == 0)
                            ubSignal = MC_SIGNAL_JOG_STOP;
                        else if (ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_JOG_START;
                        else
                            ubSignal = MC_SIGNAL_NOP; // Fehlerbehandlung ???

                        break;

                    case HS2_CMD_GETDA: // Get Special Data

                        switch (ubParm_PARM0) // Welche Special Data ?
                        {
                        case HS2_CMD_GETDA_FWREV_MIN: // FW Revision low Byte

                            ubParm_SPC_DAT = HS2_FW_VERSION_MINOR;
                            break;

                        case HS2_CMD_GETDA_FWREV_MAJ: // FW Revision high Byte

                            ubParm_SPC_DAT = HS2_FW_VERSION_MAJOR;
                            break;

                        default: // Ungültige Anfrage !

                            ubComBuffer[0] = HS2_ACK_ERROR;
                            ubState        = HS2_MSG_TX_ACK;
                            break;
                        }
                        break;

                    default: // Unbekanntes Kommando

                        ubComBuffer[0] = HS2_ACK_ERROR;
                        ubState        = HS2_MSG_TX_ACK;
                        ubSignal       = MC_SIGNAL_NOP; // Ignorieren, Fehlerbehandlung ???
                        break;
                    }
                }
                ubComBuffer[0] = HS2_ACK_WRITE;
                ubState        = HS2_MSG_TX_ACK;
            }
            else
            {
                ubState = HS2_MSG_DATA_ERROR; // Falsche Datengröße/Konsistenz
            }

            break;

        case HS2_REQ_READ:

            if (!Hs2ReadData()) // Leseoperation durchführen
            {
                ubComBuffer[0] = HS2_ACK_RD1BYTE; // Ergebnis 'raus
                ubState        = HS2_MSG_TX_ACK;
            }
            else
            {
                ubState = HS2_MSG_DATA_ERROR; // Fehlgeschlagen
            }
            break;

        default:

            ubState = HS2_MSG_DATA_ERROR; // Unbekannter Command Request !!!
            break;
        }
        break;

    case HS2_MSG_TX_ACK: // Sendetelegramm vorbereiten

        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        ubState = HS2_MSG_WAIT_TX_ACK_OK;
        break;

    case HS2_MSG_WAIT_TX_ACK_OK: // Warten, bis TX Telegramm draußen ist

        if (!mASY232_GET_TX_FLAG)
            ubState = HS2_MSG_WAIT_REC;

    default:

        break;
    }

    // Reset Behandlung P0047-08
    if (ubSignal == MC_SIGNAL_RESET)
    {
        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        while (mASY232_GET_TX_FLAG) // Warte, bis Telegramm tatsächlich draußen ist
            ;
        ubState = HS2_MSG_WAIT_REC;
    }

    return (ubSignal); // Neues Signal oder NOP
}

//*********************************************************************
//
//  Funktion    : int8 Hs2WriteData( void )
//  Parameter   : -
//  Return      : 0 O.K. 1 Adresse wurde nicht gefunden
//
//  Datum in Objectliste eintragen
//
//*********************************************************************

int8 Hs2WriteData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;
    *(&ubParm_CMD0 + ubComBuffer[1]) = ubComBuffer[2];

    return 0;
}

//*********************************************************************
//
//  Funktion    : int8 Hs2ReadData( void )
//  Parameter   : -
//  Return      : 0 O.K. 1 Adresse wurde nicht gefunden
//
//  Datum aus Objectliste lesen
//
//  08.10.02/Bra:	Lesen von RAMPOS_LO/HI (0x0A/0x0B)
//			Bei Zugriff auf LO Byte wird HI Byte in SPC_DAT abgelegt
//			Zugriff auf HI Byte liest immer SPC_DAT
//
//*********************************************************************

int8 Hs2ReadData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;

    ubComBuffer[2] = *(&ubParm_CMD0 + ubComBuffer[1]); // Normaler READ

    if (ubComBuffer[1] == 0x0A) // Zugriff auf RAMPOS_LO ?
    {
        ubParm_SPC_DAT = (int8)(uwParm_RAMPOS >> 8); // RAMPOS_HI in SPC_DAT ablegen
    }
    else if (ubComBuffer[1] == 0x0B) // Zugriff auf RAMPOS_HI ?
    {
        ubComBuffer[2] = ubParm_SPC_DAT; // RAMPOS_HI war vorher in SPC_DAT abgelegt
    }

    return 0;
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
        (ubParm_MODE |= 0x01);
    else
        (ubParm_MODE &= ~0x01);

    if (SWITCH_BIT2)
        (ubParm_MODE |= 0x02);
    else
        (ubParm_MODE &= ~0x02);

    if (SWITCH_BIT3)
        (ubParm_MODE |= 0x04);
    else
        (ubParm_MODE &= ~0x04);

    if (SWITCH_BIT4)
        (ubParm_MODE |= 0x08);
    else
        (ubParm_MODE &= ~0x08);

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

    if (!adgo) // Wandlung beendet ? //#BIT    adgo      = ADCON0.2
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

        if (mHS2_GET_HS2_FLAG_FORMREQ     // FORM-req Während SEEK
            || mHS2_GET_HS2_FLAG_WHEELREQ // WHEEL-req Während SEEK
                   && mHS2_GET_DIN_START2 // .. und steht noch an ?
        )
        {
            mHS2_CLR_DIN_START2_OLD; // Somit wird START2 als Flanke erkannt,
                                     // falls es noch ansteht
        }
    }

    if (mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2) // Hi auf START1 + START2
        return (MC_SIGNAL_NOP);                     // Ungültig

    if (mHS2_GET_HS2_FLAG_SEEKPOS2REQ &&
        mHS2_GET_DIN_UDSEL) // SEEKPOS2 wurde angefordert und steht noch an
        ubSig = MC_SIGNAL_SEEK_UD_POS2;

    if (mHS2_GET_DIN_UDSEL && !mHS2_GET_DIN_UDSEL_OLD) // Lo-Hi auf UDSEL
    {
        ubSig = MC_SIGNAL_SEEK_UD_POS2;
        mHS2_SET_HS2_FLAG_SEEKPOS2REQ;
    }

    if (mHS2_GET_HS2_FLAG_SEEKPOS1REQ &&
        !mHS2_GET_DIN_UDSEL) // SEEKPOS1 wurde angefordert und steht noch an
        ubSig = MC_SIGNAL_SEEK_UD_POS1;

    if (!mHS2_GET_DIN_UDSEL && mHS2_GET_DIN_UDSEL_OLD) // Hi-Lo auf UDSEL
    {
        ubSig = MC_SIGNAL_SEEK_UD_POS1;
        mHS2_SET_HS2_FLAG_SEEKPOS1REQ;
    }

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD) // Punch
    {
        ubSig = MC_SIGNAL_PUNCH;    // Cylce Type 0: Punch
        mHS2_SET_HS2_FLAG_PUNCHREQ; // Request speichern
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD) // Lo-Hi auf START2
    {
        // P0047-07: WHEEL Mode für TIME2 (in UT) = 0

        if (ubParm_TIME2 == 0) // ubParm_TIME2 == 0 --> WHEEL
        {
            ubSig = MC_SIGNAL_WHEEL_ON; // Cylce Type : WHEEL
            mHS2_SET_HS2_FLAG_WHEELREQ; // Request speichern
        }
        else // ubParm_TIME2 >= 0 --> FORM
        {
            ubSig = MC_SIGNAL_FORM;    // Cylce Type : FORM
            mHS2_SET_HS2_FLAG_FORMREQ; // Request speichern
        }
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD) // Hi-Lo auf START2
    {
        // P0047-07: WHEEL Mode für TIME2 (in UT) = 0

        if (ubParm_TIME2 == 0) // ubParm_TIME2 == 0 --> WHEEL
        {
            ubSig = MC_SIGNAL_WHEEL_OFF; // Cylce Type : WHEEL
            mHS2_CLR_HS2_FLAG_WHEELREQ;  // Request speichern
        }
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
            ubParm_BOOSTREQ = 0; // Ungültiger Request -> alle löschen
            break;
        }
        ubTimer1 = ubParm_PARM_BOOST;
        mTIMER_SET_TMR1RUN;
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
//
// 15.10.03/Bra
//
// OT2 - OT1    min. 2 mm
// UT - OT2     min. 3 mm
// READY - OT2  min. 1 mm
// UT - READY   min. 1,5 mm
//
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

    switch (ubParm_MODE)
    {
    case HS2_MODE_1: // HKL, 20to, 50 mm Poti
    case HS2_MODE_2: // HKL, 30to, 50 mm Poti

        if (uwParm_POS2 - uwParm_POS1 < 160) // OT2 - OT1: Min 2 mm
            return (1);
        if (uwParm_POS5 - uwParm_POS2 < 240) // Hublänge: Min 3 mm
            return (1);
        if (uwParm_POS6 - uwParm_POS2 < 80) // Ready: Min 1 mm vor OT
            return (1);
        if (uwParm_POS5 - uwParm_POS6 < 120) // Ready: Min 1.5 mm über UT
            return (1);

        break;

    case HS2_MODE_0:  // HKL NG10, 20to Zylinder, 100 mm Poti
    case HS2_MODE_14: // HKL NG10, 20to Zylinder, 100 mm Poti

        if (uwParm_POS2 - uwParm_POS1 < 80) // OT2 - OT1: Min 2 mm
            return (1);
        if (uwParm_POS5 - uwParm_POS2 < 120) // Hublänge: Min 3 mm
            return (1);
        if (uwParm_POS6 - uwParm_POS2 < 40) // Ready: Min 1 mm vor OT
            return (1);
        if (uwParm_POS5 - uwParm_POS6 < 60) // Ready: Min 1.5 mm über UT
            return (1);

        break;

    default:

        break;
    }

    return (0);
}

//------------------------------ Ende:HS2.C -------------------------------------
