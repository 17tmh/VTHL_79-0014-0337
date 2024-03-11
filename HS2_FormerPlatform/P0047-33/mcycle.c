/*********************************************************************
 *
 * Modul        : MCYCLE.C
 * Autor        : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt       : State Machines für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Version zum Test der PIC-C Compiler Eigenschaften
 *
 *********************************************************************
 */

static void McycleStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_LOCK: // LOCK Signal

        mHS2_CLR_DOUT0_ALL;
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;

    case MC_SIGNAL_UNLOCK: // UNLOCK Signal

        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;
    default:

        break;
    } // Ende der globalen Signalverarbeitung

    switch (ubMcCycle) // Zustandsautomat
    {
    case MC_CYCLE_BASIC: // BASIC: kein Zyklus aktiv

        McycleBasicStateMachine(ubSignal);
        break;

    case MC_CYCLE_HOME: // HOME: Referenzfahrt läuft

        break;

    case MC_CYCLE_SEEK: // SEEK: POS1/2 wird angefahren

        break;

    case MC_CYCLE_PUNCH: // PUNCH: Stanzzyklus läuft

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM: // FORM: Prägezyklus läuft

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_JOG:

        break;

    case MC_CYCLE_OSC1:
        McycleOszillate1Statemachine(ubSignal);
        break;

    case MC_CYCLE_OSC2:
        McycleOszillate2Statemachine(ubSignal);
        break;

    case MC_CYCLE_OSC3:
        McycleOszillate3Statemachine(ubSignal);
        break;
    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;
    } // Ende des Zustandsautomaten

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleBasicStateMachine( uint8_t ubSignal )
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft, wenn kein Maschinenzyklus (PUNCH, FORM, etc)
// aktiv ist.
//
//*********************************************************************
static void McycleBasicStateMachine(uint8_t ubSignal)
{
    if (ubMcCycle != MC_CYCLE_BASIC) // Durch globales Signal geändert ?
        return;

    switch (ubMcState) // Zustands-Automat
    {
    case MC_CYCLE_BASIC_LOCKED: // Alles aus

        mHS2_CLR_DOUT0_ALL;
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;
        switch (ubParm_STATUS1)
        {
        case 11:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 12:
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 13:
            mHS2_SET_DOUT_SCODE_0;
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 14:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 21:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 22:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 51:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 52:
            mHS2_SET_DOUT_SCODE_1;
            break;
        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_UNLOCKED: // Alles aus

        mHS2_CLR_DOUT0_VALVES;
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;
        mHS2_CLR_DOUT_SCODE_0;
        mHS2_CLR_DOUT_SCODE_1;
        if (mHS2_GET_FLAG0_PARMOK) // Unlocked
        {
            mHS2_SET_DOUT_NOERROR;               // Fehlerbit löschen !
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Dann bei guten parameter auch READY
        }
        break;

    case MC_CYCLE_BASIC_READY: // Signalauswertung wenn ready

        switch (ubSignal)
        {
        case MC_SIGNAL_PUNCH:

            mMC_SET_STATE(MC_STATE_PUNCH); // PUNCH starten
            break;

        case MC_SIGNAL_FORM:

            mMC_SET_STATE(MC_STATE_FORM); // FORM starten
            break;

        case MC_SIGNAL_OSC_START:

            switch (ubParm_MODE)
            {
            case 4:
                mMC_SET_STATE(MC_STATE_OSC1); // Oszillieren 1 starten
                break;
            case 5:
                mMC_SET_STATE(MC_STATE_OSC2); // Oszillieren 2 starten
                break;
            case 6:
                mMC_SET_STATE(MC_STATE_OSC3); // Oszillieren 3 starten
                break;
            default:
                break;
            }
            break;

        default:

            break;
        }

        if (ubParm_MODE == 4 || ubParm_MODE == 5 || ubParm_MODE == 6)
        {
            if (!mHS2_GET_HS2_FLAG_NO_BOOST)
            {
                mHS2_SET_DOUT_NOERROR;
            }
        }
        // READY erzeugen: ------------------------------------------------
        //
        //  - Parameter müssen gut sein
        //  - Stößel muß in OT sein
        //

        if (mHS2_GET_FLAG0_PARMOK) // Wenn parameter gültig ?
        {
            if (mHS2_GET_DIN_OT) // Stössel oben
            {
                mHS2_CLR_DOUT_L2_UP;
                if (mHS2_GET_MODE_ECO && mHS2_GET_HS2_FLAG_OTCORR)
                {
                    mHS2_CLR_HS2_FLAG_OTCORR;
                    mHS2_SET_HS2_FLAG_ECO_BOOST;
                    mHS2_SET_BOOSTREQ_0; // und Schnellerregen
                }
                mHS2_SET_FLAG0_HOMEOK;               // Erfolg merken
                mHS2_SET_STATUS1(HS2_STATUS1_NOERR); // Status
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_SET_DOUT_L2_UP;
                mHS2_SET_HS2_FLAG_OTCORR;
                mHS2_CLR_DOUT_READY;
            }
        }

        break;

    default: // Ungültiger Zustand !!!

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Im Zweifel alles Aus
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    } // Ende des Zustands-Automat

    return;
}

//*********************************************************************
//
//  Funktion    : void McyclePunchStateMachine(  uint8_t ubSignal )
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines PUNCH Zyklus.
//
//*********************************************************************
static void McyclePunchStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_PUNCH_START0:

        mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
        mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
            return;
        }

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_HS2_FLAG_ACK_BUSY;       // Busy Flag setzen
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH); // Neuer Status
        mHS2_CLR_DOUT_READY;              // Zyklus aktiv
        mHS2_CLR_DOUT_SCODE_0;            // Zylinder in OT
        mHS2_CLR_DOUT_SCODE_1;
        mHS2_SET_DOUT_L1_DOWN; // Zylinder ausfahren
        mHS2_SET_BOOSTREQ_0;   // und Schnellerregen
        uwTimer2 = 10;         // Zeitverzögerung für Vorerregung Stössel UP 10ms
        mTIMER_SET_TMR2RUN;    // Timer starten
        uwTimer3 = 5000;       // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;    // Timer starten
        mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT); // Nächster Zustand
        break;

    case MC_CYCLE_PUNCH_START1_WAIT:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_SCODE_0; // Zylinder nicht in OT
        }
        if (!mTIMER_GET_TMR2RUN) // Wartezeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
        }
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_SCODE_0;            // Zylinder nicht in OT
            mHS2_SET_DOUT_L2_UP;              // L2 UP vorerregen
            mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OTOT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UT:

        if (mHS2_GET_DIN_UT) // UT erreicht ?
        {
            mHS2_SET_DOUT_RAM_UT;  // Signal Ram in UT
            mHS2_SET_DOUT_SCODE_1; // Zylinder in UT
            if (mHS2_GET_MODE_MOT || mHS2_GET_MODE_ECO)
            {
                mHS2_CLR_DOUT_L1_DOWN; // L1 aus ( hoch )
                mHS2_SET_BOOSTREQ_1;   // und Schnellerregen
            }
            mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (!mHS2_GET_DIN_UT) // UT verlassen ?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder hat UT verlassen
            if (mHS2_GET_MODE_MUT)
            {
                mHS2_CLR_DOUT_L1_DOWN; // L1 stromlos
                uwTimer2 = 5;          // Zeitverzögerung für Abschaltung L2
                mTIMER_SET_TMR2RUN;    // Timer starten
            }
            if (mHS2_GET_MODE_MOT)
            {
                mHS2_CLR_DOUT_L2_UP; // L2 stromlos
            }
            mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UTUT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_READY:

        if (!mTIMER_GET_TMR2RUN && mHS2_GET_MODE_MUT) // Wartezeit abgelaufen?
        {
            mHS2_CLR_DOUT_L2_UP; // L2 stromlos
        }

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_HS2_FLAG_ECO_BOOST;
                mHS2_SET_BOOSTREQ_0; // und Schnellerregen
            }
            mHS2_CLR_DOUT_RAM_UT;       // Mit Ready Signal RAM In UT löschen
            mHS2_CLR_DOUT_L2_UP;        // L2 stromlos
            mHS2_CLR_DOUT_SCODE_1;      // Zylinder wieder in OT
            mHS2_CLR_HS2_FLAG_PUNCHREQ; // Request Flag löschen
            mHS2_SET_DOUT_READY;        // Ready ausgeben
            mHS2_CLR_DOUT0_VALVES;      // Alles aus
        }
        if (mHS2_GET_DOUT_READY)
        {
            if (ubSignal == MC_SIGNAL_PUNCH) // Sofortiger Neustart?
            {
                mMC_SET_STATE(MC_STATE_PUNCH); // Gleich wieder starten
            }
            else
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK); // Status
                mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nicht mehr Busy
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Neuer Status
                mTIMER_CLR_TMR3RUN;                     // TIMER wieder freigeben
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
        }
        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DOUT_READY) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_TIMEOUT:

        // STATUS1 wurde bereits gesetzt, je nach Ursache !
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR; // Fehler !
        mHS2_CLR_FLAG0_HOMEOK; // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR; // Fehler !
        mHS2_CLR_FLAG0_HOMEOK; // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleFormStateMachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines FORM Zyklus.
//
//*********************************************************************
static void McycleFormStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_FORM_START0:

        mHS2_CLR_HS2_FLAG_FORMREQ;               // Request Flag löschen
        mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;      // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_FORM); // Status = Prägen
        mHS2_CLR_DOUT0_VALVES;           // Alle Ventile aus
        mHS2_CLR_DOUT_READY;             // Zyklus aktiv
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        uwTimer3 = 5000;                   // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_FORM_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_FORM_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_SCODE_0;           // Zylinder nicht in OT
            mMC_SET_STATE(MC_STATE_FORM_UT); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OTOT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);          // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (ubSignal == MC_SIGNAL_FORM_END)
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder zurück nach OT
            mHS2_SET_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN; // Spule Down stromlos
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_DOUT_L2_UP; // Spule Up bestromen
                mHS2_SET_BOOSTREQ_1; // und Schnellerregen
            }
            uwTimer3 = 5000;                 // Timeoutcounter vorbelegen 5000 ms Global 5s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UP); // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            mHS2_CLR_DOUT0_VALVES; // Ausgänge aus
            mHS2_CLR_DOUT_SCODE_1; // Zylinder zurück nach OT
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_HS2_FLAG_ECO_BOOST;
                mHS2_SET_BOOSTREQ_0; // und Schnellerregen
            }
            mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);          // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_READY:

        mHS2_SET_DOUT_READY;             // Ready ausgeben
        mHS2_CLR_HS2_FLAG_FORMREQ;       // Request Flag löschen
        mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);          // Fehler
        }
        break;

    case MC_CYCLE_FORM_OT:

        if (ubSignal == MC_SIGNAL_FORM) // Neustart?
        {
            ubMcState = MC_CYCLE_FORM_START0; // Ja, gleich wieder starten
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK); // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
        }
        break;

    case MC_CYCLE_FORM_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleHomeStateMachine( ubSignal );
//  Parameter   : Signal von Ausen
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung des Referenzfahrens
//
//*********************************************************************
static void McycleHomeStateMachine(uint8_t ubSignal)
{
    return;
}

//*********************************************************************
//
//  Funktion    : void McycleSeekStateMachine( uint8_t ubSignal )
//  Parameter   : Signal
//  Return      : -
//  Aktion      : SEEK kommando ausführen
//
//  OT Controlle + Korrektur
//
//*********************************************************************
static void McycleSeekStateMachine(uint8_t ubSignal)
{
    return;
}
//*********************************************************************
//
//  Funktion    : void McycleJogStateMachine( ubSignal );
//  Parameter   : Externe Signale
//  Return      : -
//
// Diese State Machine läuft zum Joggen.
//
//*********************************************************************
static void McycleJogStateMachine(uint8_t ubSignal)
{
    return;
}

//*********************************************************************
//
//  Funktion    : void McycleOszillate1Statemachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines Oszi1 Zyklus.
//
//*********************************************************************
void McycleOszillate1Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        if (!mHS2_GET_DOUT_L2_UP)
        {
            mHS2_SET_DOUT_L2_UP; // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1; // und Schnellerregen
        }
        uwTimer3 = 1000;    // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN; // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC1_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC1_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;      // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_OSC1); // Status = Oszillieren 1
        mHS2_CLR_DOUT0_VALVES;           // Alle Ventile aus
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC1_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_OSC1_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_CLR_DOUT_READY;   // Ready nichtmehr ausgeben
            mHS2_SET_DOUT_SCODE_0; // Zylinder nicht in OT
            mHS2_CLR_DOUT_L1_DOWN;
            mHS2_SET_DOUT_L2_UP;             // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1;             // und Schnellerregen
            uwTimer3 = 1000;                 // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC1_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC1_UP:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_SET_DOUT_READY;   // Ready ausgeben
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L2_UP; // Spule Up Stromlos
            mHS2_SET_DOUT_L1_DOWN;
            mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
            uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC1_DOWN); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC1_END:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;               // Spule Down Stromlos
            mHS2_CLR_DOUT_L2_UP;                 // Spule Up Stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;          // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                  // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Zurück
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT) // Timeout OT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC1_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleOszillate2Statemachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines Oszi2 Zyklus.
// Es wird nur der DOWN Ausgang bedient DOUT_L1_DOWN
//
//*********************************************************************
void McycleOszillate2Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        uwTimer3 = 1000;    // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN; // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC2_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC2_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;      // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_OSC2); // Status = Oszillieren 1
        mHS2_CLR_DOUT0_VALVES;           // Alle Ventile aus
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC2_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_OSC2_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_CLR_DOUT_READY;   // Ready nichtmehr ausgeben
            mHS2_SET_DOUT_SCODE_0; // Zylinder nicht in OT
            mHS2_CLR_DOUT_L1_DOWN;
            uwTimer3 = 1000;                 // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC2_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC2_UP:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_SET_DOUT_READY;   // Ready ausgeben
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_SET_DOUT_L1_DOWN;
            mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
            uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC2_DOWN); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC2_END:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;               // Spule Down Stromlos
            mHS2_CLR_DOUT_L2_UP;                 // Spule Up Stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;          // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                  // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Zurück
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT) // Timeout OT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC2_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleOszillate3Statemachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines Oszi3 Zyklus.
// Es wird nur der UP Ausgang bedient DOUT_L2_UP
//
//*********************************************************************
void McycleOszillate3Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        if (!mHS2_GET_DOUT_L2_UP)
        {
            mHS2_SET_DOUT_L2_UP; // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1; // und Schnellerregen
        }
        uwTimer3 = 1000;    // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN; // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC3_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC3_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;        // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_OSC3);   // Status = Oszillieren 1
        mHS2_CLR_DOUT0_VALVES;             // Alle Ventile aus
        uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC3_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_OSC3_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_CLR_DOUT_READY;             // Ready nichtmehr ausgeben
            mHS2_SET_DOUT_SCODE_0;           // Zylinder nicht in OT
            mHS2_SET_DOUT_L2_UP;             // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1;             // und Schnellerregen
            uwTimer3 = 1000;                 // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC3_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC3_UP:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_SET_DOUT_READY;   // Ready ausgeben
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L2_UP;               // Spule Up Stromlos
            uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC3_DOWN); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC3_END:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;               // Spule Down Stromlos
            mHS2_CLR_DOUT_L2_UP;                 // Spule Up Stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;          // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                  // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Zurück
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT) // Timeout OT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC3_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}
/****************** Ende: MCYCLE.C ******************************************/
