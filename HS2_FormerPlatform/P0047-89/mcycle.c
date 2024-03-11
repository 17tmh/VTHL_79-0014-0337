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
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 12:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 21:
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 22:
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

        default:

            break;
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
                mHS2_CLR_DOUT_L1_NH;
                mHS2_CLR_DOUT_L2_NH;
                mHS2_CLR_DOUT_L2_UP;
                mHS2_SET_FLAG0_HOMEOK;               // Erfolg merken
                mHS2_SET_STATUS1(HS2_STATUS1_NOERR); // Status
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_SET_DOUT_L1_NH;
                mHS2_SET_DOUT_L2_NH;
                mHS2_SET_DOUT_L2_UP;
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
        mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
        mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
        mHS2_CLR_HS2_FLAG_NH;                      // Niederhalter nicht entlastet
        mHS2_SET_DOUT_L1_NH;                       // Niederhalter runter
        mHS2_SET_BOOSTREQ_2;                       // und Schnellerregen
        uwTimer2 = 50;                             // Zeitverzögerung für Stössel down 50ms
        mTIMER_SET_TMR2RUN;                        // Timer starten
        uwTimer3 = 5000;                           // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;                        // Timer starten
        mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT); // Nächster Zustand
        break;

    case MC_CYCLE_PUNCH_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Wartezeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_PUNCH_START1); // Ja => weiter
        }
        break;

    case MC_CYCLE_PUNCH_START1:

        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;                // und Schnellerregen
        mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Nächster Zustand
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_L2_UP;              // L2 UP vorerregen
            mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
        }
        if (mHS2_GET_MODE4)
        {
            if (mHS2_GET_DIN_NH_OLD && !mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_CLR_DOUT_L1_NH;  // Niederhalter hoch
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }
        if (mHS2_GET_MODE3 || mHS2_GET_MODE5)
        {
            if (mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_SET_DOUT_L2_NH;  // Niederhalter hoch
                    mHS2_SET_BOOSTREQ_3;  // und Schnellerregen
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UT:

        if (mHS2_GET_MODE4)
        {
            if (mHS2_GET_DIN_NH_OLD && !mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_CLR_DOUT_L1_NH;  // Niederhalter hoch
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }
        if (mHS2_GET_MODE3 || mHS2_GET_MODE5)
        {
            if (mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_SET_DOUT_L2_NH;  // Niederhalter hoch
                    mHS2_SET_BOOSTREQ_3;  // und Schnellerregen
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }

        if (mHS2_GET_DIN_UT) // UT erreicht ?
        {
            mHS2_CLR_DOUT_L1_DOWN; // L1 aus ( hoch )
            if (!mHS2_GET_HS2_FLAG_NH)
            {
                mHS2_SET_DOUT_L2_NH; // Niederhalter hoch
                mHS2_SET_BOOSTREQ_3; // und Schnellerregen
            }
            mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (mHS2_GET_MODE4)
        {
            if (mHS2_GET_DIN_NH_OLD && !mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_CLR_DOUT_L1_NH;  // Niederhalter Hochdruck aus
                    mHS2_CLR_DOUT_L2_NH;  // Niederhalter Niederdruck aus
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }

        if (!mHS2_GET_DIN_UT && !mHS2_GET_MODE5) // UT verlassen ? P0047-88 / 31.03.05/Hai
        {
            mHS2_CLR_DOUT_L1_NH; // Niederhalter Hochdruck aus
        }

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            mHS2_CLR_HS2_FLAG_PUNCHREQ; // Request Flag löschen
            mHS2_SET_DOUT_READY;        // Ready ausgeben
            mHS2_CLR_DOUT0_VALVES;      // Alles aus
            mHS2_CLR_HS2_FLAG_NH;
            mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_READY:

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

        mHS2_SET_HS2_FLAG_ACK_BUSY;               // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_FORM);          // Status = Prägen
        mHS2_CLR_DOUT0_VALVES;                    // Alle Ventuile aus
        mHS2_CLR_DOUT_READY;                      // Zyklus aktiv
        mHS2_SET_DOUT_L1_NH;                      // Niederhalter runter
        mHS2_SET_BOOSTREQ_2;                      // und Schnellerregen
        uwTimer2 = 50;                            // Zeitverzögerung für Stössel down
        mTIMER_SET_TMR2RUN;                       // Timer starten
        uwTimer3 = 5000;                          // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;                       // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_FORM_START1_WAIT); // nächster Zustand
        break;

    case MC_CYCLE_FORM_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Ist Verzögerungszeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_FORM_START1); // Ja, nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_START1:

        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        mMC_SET_STATE(MC_STATE_FORM_DOWN); // Nächster Zustand
        break;

    case MC_CYCLE_FORM_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mMC_SET_STATE(MC_STATE_FORM_UT_WAIT); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_FORM_UT_WAIT:

        if (ubSignal == MC_SIGNAL_FORM_END)
        {
            mHS2_SET_DOUT_L2_NH;             // Niederhalter entlasten
            mHS2_SET_BOOSTREQ_3;             // und Schnellerregen
            uwTimer2 = 10;                   // Zeitverzögerung für
            mTIMER_SET_TMR2RUN;              // Timer starten
            uwTimer3 = 5000;                 // Timeoutcounter vorbelegen 5000 ms Global 5s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UT); // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (!mTIMER_GET_TMR2RUN) // Zeit abgelaufen ?
        {
            mHS2_CLR_DOUT_L1_DOWN;           // Spule Down stromlos
            mHS2_SET_DOUT_L2_UP;             // Spule Up bestromen
            mMC_SET_STATE(MC_STATE_FORM_UP); // nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            mHS2_CLR_DOUT0_VALVES;              // Ausgänge aus
            mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_READY:

        mHS2_SET_DOUT_READY;             // Ready ausgeben
        mHS2_CLR_HS2_FLAG_FORMREQ;       // Request Flag löschen
        mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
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

/****************** Ende: MCYCLE.C ******************************************/
