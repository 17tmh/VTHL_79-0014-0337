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

#define BERO
#define POTI

#ORG 0x1000

void McycleStateMachine(int8 ubSignal)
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

        McycleHomeStateMachine(ubSignal);
        break;

    case MC_CYCLE_SEEK: // SEEK: POS1/2 wird angefahren

        if (mHS2_GET_HS2_FLAG_ECO_POTI)
        {
            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            else if (ubSignal == MC_SIGNAL_FORM)
            {
                mMC_SET_STATE(MC_STATE_FORM);
            }
            else
            {
                McycleSeekStateMachine(ubSignal);
            }
        }
        break;

    case MC_CYCLE_PUNCH: // PUNCH: Stanzzyklus läuft

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM: // FORM: Prägezyklus läuft

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_JOG:

        McycleJogStateMachine(ubSignal);

        break;

    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;
    } // Ende des Zustandsautomaten

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleBasicStateMachine( int8 ubSignal )
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft, wenn kein Maschinenzyklus (PUNCH, FORM, etc)
// aktiv ist.
//
//*********************************************************************

#ifdef F877

#ORG 0x1000

#endif

void McycleBasicStateMachine(int8 ubSignal)
{
    int8 ubTmp1, ubTmp2;

    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_HOME: // HOME geht immer

        mMC_SET_STATE(MC_STATE_HOME);
        break;

    default:

        break;
    } // Ende der globalen Signalverarbeitung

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
        break;

    case MC_CYCLE_BASIC_UNLOCKED: // Alles aus

        mHS2_CLR_DOUT0_VALVES;
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;

        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK) // Unlocked = HOME hat stattgefunden
        {
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Dann bei guten parameter auch READY
        }
        else
        {
            if (mHS2_GET_HS2_FLAG_ECO_BERO) // wenn Bero => Home
            {
                mMC_SET_STATE(MC_STATE_HOME); // und Home
            }
        }

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                uwParm_POS_OT = uwParm_POS1;  // Position 1 als OT
                mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
            }
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                uwParm_POS_OT = uwParm_POS2;  // Position 2 als OT
                mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
            }
            break;

        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_READY: // Signalauswertung wenn ready

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_PUNCH:

            mMC_SET_STATE(MC_STATE_PUNCH); // PUNCH starten
            break;

        case MC_SIGNAL_FORM:

            mMC_SET_STATE(MC_STATE_FORM); // FORM starten
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                uwParm_POS_OT = uwParm_POS1;  // Position 1 als OT
                mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
            }
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                uwParm_POS_OT = uwParm_POS2;  // Position 2 als OT
                mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
            }
            break;

        case MC_SIGNAL_JOG_START:

            mMC_SET_STATE(MC_STATE_JOG); // JOG starten
            break;

        default:

            break;
        }

        // READY erzeugen: ------------------------------------------------
        //
        //  - HOME muß stattgefunden haben ( = implizit in diesem Zustand )
        //  - Parameter müssen gut sein
        //	- RAMPOS > POS6
        //
        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK) // Wenn parameter gültig ?
        {
            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                if (!uwParm_POS_OT)
                {
                    uwParm_POS_OT = uwParm_POS1;
                }
                ubTmp1 = ubParm_PARM_OT2 + (ubParm_PARM_OT2 >> 1);
                ubTmp2 = ubParm_PARM_UT2 + (ubParm_PARM_UT2 >> 1);
                if ((uwParm_RAMPOS <= (uwParm_POS_OT - (int16)ubTmp2)) ||
                    (uwParm_RAMPOS >= (uwParm_POS_OT + (int16)ubTmp1)))
                {
                    mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
                }
                if (uwParm_RAMPOS <= uwParm_POS6)
                {
                    mHS2_SET_DOUT_READY;
                }
                else
                {
                    mHS2_CLR_DOUT_READY;
                }
            }

            if (mHS2_GET_HS2_FLAG_ECO_BERO)
            {
                if (mHS2_GET_DIN_OT) // OT
                {
                    mHS2_SET_DOUT_READY;
                }
                else
                {
                    mHS2_CLR_DOUT_READY;
                    mMC_SET_STATE(MC_STATE_HOME);
                }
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
//  Funktion    : void McyclePunchStateMachine(  int8 ubSignal )
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines PUNCH Zyklus.
//
//*********************************************************************

#ifdef F877

#ORG 0x1000

#endif

void McyclePunchStateMachine(int8 ubSignal)
{
    static int8 ubBoostTimeOld = 0;

#ifdef poti
    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_PUNCH_START0:

            mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

            if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
                mHS2_CLR_DOUT_NOERROR;                 // Fehler !
                return;
            }

            mHS2_CLR_DOUT0_VALVES;
            mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
            mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
            mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
            mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
            mHS2_SET_DOUT_F_DOWN;                      // Spule Fast Down bestromen
            mHS2_SET_BOOSTREQ_0;                       // und Schnellerregen
            uwTimer2 = 10;                             // Zeitverzögerung für Vorerregung 10 ms
            mTIMER_SET_TMR2RUN;                        // Timer starten
            uwTimer3 = 5000;                           // Timeoutcounter vorbelegen 5000 ms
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

            if (uwParm_RAMPOS > uwParm_POS_OT + (int16)ubParm_PARM_OT1) // OT verlassen ?
            {
                mHS2_SET_DOUT_F_UP;                 // Spule Fast Up vorerregen
                mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_DOWN:

            // Signal setzen

            if (uwParm_RAMPOS > uwParm_POS5 - (int16)ubParm_PARM_UT1) // UT erreicht ?
            {
                mHS2_SET_DOUT_UT;                 // Signal setzen
                mHS2_CLR_DOUT_F_DOWN;             // Spule Fast Down stromlos
                mHS2_SET_BOOSTREQ_1;              // Spule Fast Up schnellerregen
                uwTimer2 = 3;                     // Zeitverzögerung für UT verlassen
                mTIMER_SET_TMR2RUN;               // Timer starten
                mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UT:

            if (!mTIMER_GET_TMR2RUN)
            {
                if (uwParm_RAMPOS < uwParm_POS5 - (int16)ubParm_PARM_UT1) // UT verlassen ?
                {
                    mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
                }
                if (!mTIMER_GET_TMR3RUN) // Timeout?
                {
                    mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                    mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
                }
            }
            break;

        case MC_CYCLE_PUNCH_UP:

            if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_CLR_HS2_FLAG_PUNCHREQ;          // Request Flag löschen
                mHS2_SET_DOUT_READY;                 // Ready ausgeben
                mHS2_CLR_DOUT_UT;                    // UT Signal rücksetzen
                mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
            }
            if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT1) // OT Fenster erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                 // Spule Fast Up stromlos
                ubBoostTimeOld = ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;            // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                // L Down Schnellerregen
                mMC_SET_STATE(MC_STATE_PUNCH_UP_1); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UP_1:

            if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_CLR_HS2_FLAG_PUNCHREQ;       // Request Flag löschen
                mHS2_SET_DOUT_READY;              // Ready ausgeben
                mHS2_CLR_DOUT_UT;                 // UT Signal rücksetzen
                uwTimer2 = 15;                    // TIMEOUT COUNTER vorbelegen 4ms
                mTIMER_SET_TMR2RUN;               // TIMEOUT COUNTER starten
                mMC_SET_STATE(MC_STATE_PUNCH_OT); // Nächster Zustand
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }

            break;

        case MC_CYCLE_PUNCH_READY:

            if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT1) // OT erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                 // Spule Fast Up stromlos
                ubBoostTimeOld = ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;            // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                // L Down Schnellerregen  zum Stop
                uwTimer2 = 15;                      // TIMEOUT COUNTER vorbelegen 4ms
                mTIMER_SET_TMR2RUN;                 // TIMEOUT COUNTER starten
                mMC_SET_STATE(MC_STATE_PUNCH_OT);
            }

            if (ubSignal == MC_SIGNAL_PUNCH) // Signal für Neustart?
            {
                ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);      // Gleich wieder starten
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_OT:

            if (ubSignal == MC_SIGNAL_PUNCH) // Signal für Neustart?
            {
                ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);      // Gleich wieder starten
            }
            else
            {
                if (!mTIMER_GET_TMR2RUN)
                {
                    ubParm_PARM_BOOST = ubBoostTimeOld;     // Alte Boostzeit Zurück
                    mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK); // Status
                    mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nicht mehr Busy
                    mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Neuer Status
                    mTIMER_CLR_TMR3RUN;                     // TIMER wieder freigeben
                    mMC_SET_STATE(MC_STATE_BASIC_READY);
                }
            }
            break;

        case MC_CYCLE_PUNCH_TIMEOUT:

            // STATUS1 wurde bereits gesetzt, je nach Ursache !
            ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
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
#endif

#ifdef BERO

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_PUNCH_START0:

            mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

            if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
                mHS2_CLR_DOUT_NOERROR;                 // Fehler !
                return;
            }

            if (!mHS2_GET_DIN_OT) // Nur in OT starten
            {
                mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in OT
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
                return;
            }

            mHS2_CLR_DOUT0_VALVES;
            mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
            mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
            mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
            mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
            mHS2_SET_DOUT_F_DOWN;                      // Spule Fast Down bestromen
            mHS2_SET_BOOSTREQ_0;                       // und Schnellerregen
            uwTimer2 = 10;                             // Zeitverzögerung für Vorerregung 10 ms
            mTIMER_SET_TMR2RUN;                        // Timer starten
            uwTimer3 = 5000;                           // Timeoutcounter vorbelegen 5000 ms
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

            if (!mHS2_GET_DIN_OT) // OT verlassen ?
            {
                mHS2_SET_DOUT_F_UP;                 // Spule Fast Up vorerregen
                mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_DOWN:

            if (mHS2_GET_DIN_UT) // UT erreicht ?
            {
                mHS2_SET_DOUT_UT;                 // Signal setzen
                mHS2_CLR_DOUT_F_DOWN;             // Spule Fast Down stromlos
                mHS2_SET_BOOSTREQ_1;              // Spule Fast Up schnellerregen
                mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UT:

            if (!mHS2_GET_DIN_UT) // UT verlassen ?
            {
                mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UP:

            if (mHS2_GET_DIN_OT) // OT erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                  // Spule Fast Up stromlos
                ubBoostTimeOld = ubParm_PARM_BOOST;  // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;             // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                 // L Down Schnellerregen  zum Stop
                mHS2_CLR_HS2_FLAG_PUNCHREQ;          // Request Flag löschen
                mHS2_SET_DOUT_READY;                 // Ready ausgeben
                mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
                mHS2_CLR_DOUT_UT;                    // Signal rücksetzen
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_READY:

            if (mHS2_GET_DIN_OT) // OT erreicht ?
            {
                mMC_SET_STATE(MC_STATE_PUNCH_OT); // Fertig
            }
            if (ubSignal == MC_SIGNAL_PUNCH) // Sofortiger Neustart?
            {
                ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);      // Gleich wieder starten
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_OT:

            if (ubSignal == MC_SIGNAL_PUNCH) // Signal für Neustart?
            {
                ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);      // Gleich wieder starten
            }
            else
            {
                ubParm_PARM_BOOST = ubBoostTimeOld;     // Alte Boostzeit Zurück
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK); // Status
                mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nicht mehr Busy
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Neuer Status
                mTIMER_CLR_TMR3RUN;                     // TIMER wieder freigeben
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
            break;

        case MC_CYCLE_PUNCH_TIMEOUT:

            // STATUS1 wurde bereits gesetzt, je nach Ursache !
            ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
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

#endif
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

#ifdef F877

#ORG 0x1000

#endif

void McycleFormStateMachine(int8 ubSignal)
{
    static int8 ubBoostTimeOld = 0;

#ifdef POTI

    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_FORM_START0:

            mHS2_CLR_HS2_FLAG_FORMREQ; // Request Flag löschen

            if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
                mHS2_CLR_DOUT_NOERROR;                 // Fehler !
                return;
            }

            mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_FORM);         // Status = Prägen
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
            mHS2_CLR_DOUT_READY;                     // Zyklus aktiv
            mHS2_SET_DOUT_F_DOWN;                    // Spule schnell nach unten
            mMC_SET_STATE(MC_STATE_FORM_DOWN);       // nächster Zustand
            uwTimer3 = 2000;                         // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;                      // Timer starten

            if (ubSignal == MC_SIGNAL_FORM_END) // Signal = Ende ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nach OT fahren
            }

            break;

        case MC_CYCLE_FORM_DOWN:

            if (uwParm_RAMPOS > uwParm_POS_OT + (int16)ubParm_PARM_UT1) // OT verlassen
            {
                mMC_SET_STATE(MC_STATE_FORM_UT); // In UT warten
            }

            if (!mTIMER_GET_TMR3RUN) // OT nicht verlassen - Timeout !
            {
                mHS2_SET_STATUS1(100);                // Status = Prägen HS2_STATUS1_FORM_TMOUT_UT
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT); // nächster Zustand
            }

            if (ubSignal == MC_SIGNAL_FORM_END) // Signal = Ende ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nach OT fahren
            }

            break;

        case MC_CYCLE_FORM_UT:

            if (ubSignal == MC_SIGNAL_FORM_END) // Signal = Ende ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nach OT fahren
            }

            break;

        case MC_CYCLE_FORM_UP0: // Ventile schalten für: fahre nach OT

            mHS2_CLR_DOUT_F_DOWN; // Ja, Spule L1 stromlos
            mHS2_SET_DOUT_F_UP;
            uwTimer3 = 2000;                 // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;              // Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UP); // Nächster Zustand

            break;

        case MC_CYCLE_FORM_UP:

            if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_SET_DOUT_READY;                // Ready ausgeben
                mHS2_CLR_DOUT_UT;                   // Signal rücksetzen
                mHS2_CLR_HS2_FLAG_FORMREQ;          // Request Flag löschen
                mHS2_SET_STATUS0(MC_CYCLE_FORM);    // Status = Ready
                mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
            }

            if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT1) // OT Fenster erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                 // Spule schnell Up abschalten
                ubBoostTimeOld = ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;            // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                // L Down Schnellerregen  zum
                mMC_SET_STATE(MC_STATE_FORM_UP_1);  // Nächster Zustand
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_UP_1: // Auf Ready warten

            if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_SET_DOUT_READY;             // Ready ausgeben
                mHS2_CLR_DOUT_UT;                // Signal rücksetzen
                mHS2_CLR_HS2_FLAG_FORMREQ;       // Request Flag löschen
                mHS2_SET_STATUS0(MC_CYCLE_FORM); // Status = Ready
                mMC_SET_STATE(MC_STATE_FORM_OT); // Nächster Zustand
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }

            break;

        case MC_CYCLE_FORM_READY:

            ubParm_PARM_BOOST = ubBoostTimeOld;
            if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT1) // OT erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                 // Spule schnell Up abschalten
                ubBoostTimeOld = ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;            // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                // L Down Schnellerregen  zum Stop
                uwTimer2 = 15;                      // TIMER vorbelegen 15ms
                mTIMER_SET_TMR2RUN;                 // TIMER starten
                mMC_SET_STATE(MC_STATE_FORM_OT);    // Nächster Zustand
            }

            if (ubSignal == MC_SIGNAL_FORM) // Neustart?
            {
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
            }
            break;

        case MC_CYCLE_FORM_OT:

            ubParm_PARM_BOOST = ubBoostTimeOld;
            if (ubSignal == MC_SIGNAL_FORM) // Neustart?
            {
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }
            else
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK); // Neuer Status 1
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Neuer Status 0
                mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Nein, Zyklus nicht mehr aktiv
                mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
                mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
            }
            break;

        case MC_CYCLE_FORM_TIMEOUT: // Timeout Behandlung

            // STATUS1 wurde bereits je nach Ursache gesetzt
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            ubParm_PARM_BOOST = ubBoostTimeOld;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
            mHS2_CLR_DOUT_NOERROR;                // Fehler !
            mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
            mHS2_CLR_DOUT0_VALVES;                // Ventile aus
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
#endif

#ifdef BERO
    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_FORM_START0:

            mHS2_CLR_HS2_FLAG_FORMREQ; // Request Flag löschen

            if (!mHS2_GET_DIN_OT) // Nur in OT starten
            {
                mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
                return;
            }

            mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_FORM);         // Status = Prägen
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventuile aus
            mHS2_CLR_DOUT_READY;                     // Zyklus aktiv
            mHS2_SET_DOUT_F_DOWN;                    // Spule schnell nach unten
            uwTimer3 = 2000;                         // Timeout-Timer mit 2000ms vorbelegen
            mTIMER_SET_TMR3RUN;                      // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_FORM_DOWN);       // nächster Zustand
            break;

        case MC_CYCLE_FORM_DOWN:

            if (!mHS2_GET_DIN_OT) // OT verlassen ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UT); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_UT:

            if (ubSignal == MC_SIGNAL_FORM_END) // Umsteuern ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_UP0:

            mHS2_CLR_DOUT_F_DOWN;            // Ja, Spule Schnell Down aus
            mHS2_SET_DOUT_F_UP;              // Spule Schnell UP ein
            uwTimer3 = 2000;                 // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;              // Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UP); // Nächster Zustand

            break;

        case MC_CYCLE_FORM_UP:

            if (mHS2_GET_DIN_OT) // OT erreicht ?
            {
                mHS2_CLR_DOUT_UT;                   // Signal rücksetzen
                mHS2_SET_DOUT_READY;                // Ready ausgeben
                ubBoostTimeOld = ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;            // Boostzeit 3.5 sek.
                mHS2_CLR_DOUT_F_UP;                 // Spule schnell Up abschalten
                mHS2_SET_BOOSTREQ_0;                // L Down Schnellerregen  zum Stop
                mHS2_CLR_HS2_FLAG_FORMREQ;          // Request Flag löschen
                mHS2_SET_STATUS0(MC_CYCLE_FORM);    // Status = Ready
                mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_READY:

            if (mHS2_GET_DIN_OT) // OT erreicht ? OT2 !! P0047-01/Bra
            {
                uwTimer2 = 15;                   // TIMER vorbelegen 15ms
                mTIMER_SET_TMR2RUN;              // TIMER starten
                mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig
            }
            if (ubSignal == MC_SIGNAL_FORM) // Sofortiger Neustart?
            {
                ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
            }
            break;

        case MC_CYCLE_FORM_OT:

            if (ubSignal == MC_SIGNAL_FORM) // Neustart?
            {
                ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }
            else
            {
                if (!mTIMER_GET_TMR2RUN)
                {
                    ubParm_PARM_BOOST = ubBoostTimeOld;
                    mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK); // Status
                    mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Nein, Zyklus nicht mehr aktiv
                    mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
                    mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
                }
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
#endif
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

#ifdef F877

#SEPARATE

#endif

void McycleHomeStateMachine(int8 ubSignal)
{
#ifdef poti
    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_HOME_START:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY); // Status
            mHS2_CLR_FLAG0_HOMEOK;                   // Neuer Versuch
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_HOME);         // Neuer Status
            mHS2_CLR_DOUT_READY;                     // Kein Ready
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
            mMC_SET_STATE(MC_STATE_HOME_F_UP);       // Nächster Zustand
            uwParm_POS_OT = 0;
            break;

        case MC_CYCLE_HOME_F_UP:

            mHS2_SET_DOUT_F_UP; // Spule Fast Up bestromen
            uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000 ms dezimal P0047-02/Bra
            mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
            mMC_SET_STATE(MC_STATE_HOME_SEEK_1); // Nächster Zustand
            break;

        case MC_CYCLE_HOME_SEEK_1:

            if (uwParm_RAMPOS < HS2_REFPOS1) // Stössel oberhalb Parameter 1?
            {
                mHS2_CLR_DOUT_F_UP;   // Spule Fast Up stromlos
                mHS2_SET_DOUT_F_DOWN; // Spule Fast Down bestromen
                uwTimer3 = 500;       // TIMEOUT COUNTER vorbelegen 500 ms dezimal P0047-01/Bra
                mTIMER_SET_TMR3RUN;   // TIMEOUT COUNTER starten
                mMC_SET_STATE(MC_STATE_HOME_SEEK_2); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_SEEK_2:

            if (uwParm_RAMPOS > HS2_REFPOS2) // Stössel unterhalb Parameter 2?
            {
                mHS2_CLR_DOUT_F_DOWN;               // Spule Slow Down stromlos
                mHS2_SET_BOOSTREQ_1;                // F_UP schnellerregen
                mMC_SET_STATE(MC_STATE_HOME_READY); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_READY:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_OK);  // Status
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Status Basic
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Zyklus nicht mehr aktiv
            mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED); // Zurück
            mHS2_SET_DOUT_NOERROR;                  // Fehlerbit löschen !
            mHS2_SET_FLAG0_HOMEOK;                  // Erfolg merken
            break;

        case MC_CYCLE_HOME_TIMEOUT:

            // STATUS0 wurde bereits je nach Ursache gesetzt !
            mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
            mHS2_CLR_DOUT_NOERROR;                // Fehler !
            break;

        default:

            mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
            mHS2_CLR_DOUT_NOERROR;                // Fehler !
            break;
        }
        return;
    }
#endif

#ifdef BERO

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_HOME_START:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY); // Status
            mHS2_CLR_FLAG0_HOMEOK;                   // Neuer Versuch
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_HOME);         // Neuer Status
            mHS2_CLR_DOUT_READY;                     // Kein Ready
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
            mMC_SET_STATE(MC_STATE_HOME_F_UP);       // Nächster Zustand
            uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000 ms dezimal P0047-02/Bra
            mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
            break;

        case MC_CYCLE_HOME_F_UP:

            mHS2_SET_DOUT_F_UP;                     // Spule Fast Up bestromen
            mMC_SET_STATE(MC_STATE_HOME_F_UP_WAIT); // Nächster Zustand
            break;

        case MC_CYCLE_HOME_F_UP_WAIT:

            if (mHS2_GET_DIN_OT) // OT?
            {
                mHS2_CLR_DOUT_F_UP;                  // Spule Fast Up stromlos
                mHS2_SET_BOOSTREQ_0;                 // L Down schnellerregen
                mMC_SET_STATE(MC_STATE_HOME_SEEK_1); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_SEEK_1:

            if (!mHS2_GET_DIN_OT) // Stössel unterhalb OT
            {
                mHS2_SET_BOOSTREQ_1;                 // L Up schnellerregen
                uwTimer2 = 50;                       // Timer vorbelegen 50 ms
                mTIMER_SET_TMR2RUN;                  // Timer starten
                mMC_SET_STATE(MC_STATE_HOME_SEEK_2); // Nächster Zustand
            }
            else
            {
                mMC_SET_STATE(MC_STATE_HOME_READY); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_SEEK_2:

            if (!mTIMER_GET_TMR2RUN) // Zeit abgelaufen
            {
                if (mHS2_GET_DIN_OT)
                {
                    mMC_SET_STATE(MC_STATE_HOME_READY); // Nächster Zustand
                }
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_READY:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_OK);  // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Zyklus nicht mehr aktiv
            mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED); // Zurück
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Status Basic
            mHS2_SET_DOUT_NOERROR;                  // Fehlerbit löschen !
            mHS2_SET_FLAG0_HOMEOK;                  // Erfolg merken
            break;

        case MC_CYCLE_HOME_TIMEOUT:

            // STATUS0 wurde bereits je nach Ursache gesetzt !
            mHS2_CLR_DOUT_F_UP;                   // Spule Fast Up stromlos
            mHS2_CLR_DOUT_F_DOWN;                 // Spule Fast DN stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
            mHS2_CLR_DOUT_NOERROR;                // Fehler !
            break;

        default:

            mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
            mHS2_CLR_DOUT_NOERROR;                // Fehler !
            break;
        }
        return;
    }
#endif
}

//*********************************************************************
//
//  Funktion    : void McycleSeekStateMachine( int8 ubSignal )
//  Parameter   : Signal
//  Return      : -
//  Aktion      : SEEK kommando ausführen
//
//  OT Controlle + Korrektur
//
//*********************************************************************

#ifdef F877

#SEPARATE

#endif

void McycleSeekStateMachine(int8 ubSignal)
{
    static int8 ubCounter = 0;
    int8        ubTmp;

    ubTmp = 0;

    if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
    {
        mMC_SET_STATE(MC_CYCLE_BASIC_LOCKED); // Befehl abweisen !
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_DOUT_READY;                  // Fehler !
        return;
    }

    switch (ubSignal)
    {
    case MC_SIGNAL_SEEK_UD_POS1: // Position 1 ?

        uwParm_POS_OT = uwParm_POS1;
        mHS2_CLR_HS2_FLAG_SEEKPOS1REQ; // P0047-55
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    case MC_SIGNAL_SEEK_UD_POS2: // Position 2 ?

        uwParm_POS_OT = uwParm_POS2;
        mHS2_CLR_HS2_FLAG_SEEKPOS2REQ; // P0047-55
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_SEEK_START:

        ubCounter++;
        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_SEEK);         // Status seek
        uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000ms P0047-01/Bra Dezimal !
        mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
        uwTimer2 = 15;      // TIMER vorbelegen 15 ms
        mTIMER_SET_TMR2RUN; // TIMER starten

        if (uwParm_RAMPOS < uwParm_POS_OT) // Stössel oberhalb?
        {
            mHS2_SET_DOUT_F_DOWN;              // Spule Slow Down bestromen
            mHS2_CLR_DOUT_F_UP;                // Andere Spule AUS P0047-01/Bra
            mMC_SET_STATE(MC_STATE_SEEK_DOWN); // Nächster Zustand: auf Position warten
            break;
        }
        else if (uwParm_RAMPOS > uwParm_POS_OT) // Stössel unterhalb?
        {
            mHS2_SET_DOUT_F_UP;              // Spule Slow Up bestromen
            mHS2_CLR_DOUT_F_DOWN;            // Andere Spule AUS P0047-01/Bra
            mMC_SET_STATE(MC_STATE_SEEK_UP); // Nächster Zustand: auf Position warten
            break;
        }
        else
        {
            mMC_SET_STATE(MC_STATE_SEEK_END); // Stössel im Fenster => Ende
            break;
        }

        break;

    case MC_CYCLE_SEEK_DOWN:

        if (!mTIMER_GET_TMR2RUN) // hat F_DN sicher angezogen ?
        {
            mHS2_SET_DOUT_F_UP; // Spule Slow Up vor-bestromen
        }

        if (1) // ! mTIMER_GET_TMR2RUN )
        {
            ubTmp = ubParm_PARM_UT2 - (ubParm_PARM_UT2 >> 2);
            if (uwParm_RAMPOS > (uwParm_POS_OT - (int16)ubTmp)) // Stössel unterhalb oberer
            {                                                   // Grenze?
                mHS2_CLR_DOUT_F_DOWN;                           // Spule Slow Down Stromlos
                mHS2_CLR_DOUT_F_UP;               // Spule Slow Up war bereits voreeregt
                mHS2_SET_BOOSTREQ_1;              // Boost Puls auf Fast-UP
                uwTimer2 = 4;                     // TIMER vorbelegen 4 ms
                mTIMER_SET_TMR2RUN;               // TIMER starten
                mMC_SET_STATE(MC_STATE_SEEK_END); // Fertig ! P0047-01/Bra
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
            }
        }
        break;

    case MC_CYCLE_SEEK_UP:

        if (!mTIMER_GET_TMR2RUN) // hat F_UP sicher angezogen ?
        {
            mHS2_SET_DOUT_F_DOWN; // Spule Slow Up vor-bestromen
        }

        if (1) // ! mTIMER_GET_TMR2RUN )
        {
            ubTmp = ubParm_PARM_OT2 - (ubParm_PARM_OT2 >> 2);
            if (uwParm_RAMPOS < (uwParm_POS_OT + (int16)ubTmp)) // Stössel oberhalb unterer
            {                                                   // Grenze?
                mHS2_CLR_DOUT_F_UP;                             // Spule Fast Up Stromlos
                mHS2_CLR_DOUT_F_DOWN;             // Spule Fast Dn war bereits voreeregt
                mHS2_SET_BOOSTREQ_0;              // Boost Puls auf Fast-DOWN
                uwTimer2 = 4;                     // TIMER vorbelegen 4 ms
                mTIMER_SET_TMR2RUN;               // TIMER starten
                mMC_SET_STATE(MC_STATE_SEEK_END); // Fertig ! P0047-01/Bra
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
            }
        }
        break;

    case MC_CYCLE_SEEK_END:

        ubCounter = 0;
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK); // Status
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Status Ready
        mHS2_CLR_DOUT_F_UP;                    // Spule Slow Up Stromlos
        mHS2_CLR_DOUT_F_DOWN;                  // Spule Slow Down Stromlos
        mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Zyklus nicht mehr aktiv
        mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
        mHS2_SET_HS2_FLAG_SEEKFINISH;          // Beendigung signalisieren
        break;

        if (!mTIMER_GET_TMR2RUN)
        {
            if ((uwParm_RAMPOS > (uwParm_POS_OT - (int16)ubParm_PARM_OT2)) &&
                (uwParm_RAMPOS < (uwParm_POS_OT + (int16)ubParm_PARM_UT2)))
            {
                ubCounter = 0;
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK); // Status
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Status Ready
                mHS2_CLR_DOUT_F_UP;                    // Spule Slow Up Stromlos
                mHS2_CLR_DOUT_F_DOWN;                  // Spule Slow Down Stromlos
                mHS2_SET_DOUT_READY;                   // Ready ausgeben
                mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Zyklus nicht mehr aktiv
                mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
                mHS2_SET_HS2_FLAG_SEEKFINISH;          // Beendigung signalisieren
            }
            else
            {
                if (ubCounter > 5)
                {
                    mHS2_SET_STATUS1(HS2_STATUS1_SEEK_ERR);
                    mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT); // Timeout Behandlung
                }
                mMC_SET_STATE(MC_STATE_SEEK); // Zurück zum Start
            }
        }
        break;

    case MC_CYCLE_SEEK_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    }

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

#ifdef F877

#SEPARATE

#endif

void McycleJogStateMachine(int8 ubSignal)
{
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_JOG_STOP: // JOG Ende

        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_READY);
        break;

    default:

        break;
    }

    if (ubMcCycle != MC_CYCLE_JOG) // Durch globales Signal geändert ?
        return;

    switch (ubMcState)
    {
    case MC_CYCLE_JOG_START:

        uwParm_POS_OT = 0;                // Bei Rückkehr zu NORMAL kein OT-Seek !
        mHS2_SET_STATUS0(MC_CYCLE_JOG);   // Status: JOG
        mHS2_CLR_DOUT0_VALVES;            // Alle Ventuile aus
        mHS2_CLR_DOUT_READY;              // Zyklus aktiv
        mMC_SET_STATE(MC_STATE_JOG_WAIT); // Nächster Zustand: warten auf Signal
        break;

    case MC_CYCLE_JOG_WAIT:

        if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_F_UP;   // Spule Fast Up aus
            mHS2_SET_DOUT_F_DOWN; // Spule Fast Down bestromen
        }
        else if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_F_DOWN; // Spule Fast Down aus
            mHS2_SET_DOUT_F_UP;   // Spule Fast Up bestromen
        }
        else
        {
            mHS2_CLR_DOUT_F_DOWN; // Spule Fast Down aus
            mHS2_CLR_DOUT_F_UP;   // Spule Fast Up aus
        }
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    }
    return;
}

/****************** Ende: MCYCLE.C ******************************************/
