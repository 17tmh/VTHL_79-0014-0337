//---------------------------------------------------------------------------
//
// Modul        : MCYCLE.C
// Autor        : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt       : State Machines für HS2
//
// Datum        26.02.02/Bra (in Arbeit)
//              Version zum Test der PIC-C Compiler Eigenschaften
//
// Datum:       13.10.03/Bra
//              WHEEL Cycle
//              PUNCH Cycle
//
//---------------------------------------------------------------------------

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

        McycleHomeStateMachine(ubSignal);
        break;

    case MC_CYCLE_SEEK: // SEEK: POS1/2 wird angefahren

        McycleSeekStateMachine(ubSignal);
        break;

    case MC_CYCLE_PUNCH: // PUNCH: Stanzzyklus läuft

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM: // FORM: Prägezyklus läuft

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_WHEEL: // WHEEL: WHEEL-Zyklus läuft

        McycleWheelStateMachine(ubSignal);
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

        mHS2_CLR_DOUT0_VALVES; // P0047-40: ACK stehen lassen
        mHS2_CLR_DOUT_READY;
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

        if (mHS2_GET_FLAG0_PARMOK) // Unlocked = HOME hat stattgefunden
        {
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Dann bei guten parameter auch READY
        }

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            uwParm_POS_OT = uwParm_POS1;  // Position 1 als OT
            mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            uwParm_POS_OT = uwParm_POS2;  // Position 2 als OT
            mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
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

        case MC_SIGNAL_WHEEL_ON:

            mMC_SET_STATE(MC_STATE_WHEEL); // WHEEL starten
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            uwParm_POS_OT = uwParm_POS1;  // Position 1 als OT
            mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            uwParm_POS_OT = uwParm_POS2;  // Position 2 als OT
            mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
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
        //  - Stößel muß bei POS2 sein
        //
        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK) // Wenn parameter gültig ?
        {
            if (uwParm_RAMPOS <= uwParm_POS6) // OT < POS6
            {
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_CLR_DOUT_READY;
            }
        }

        // OT Drift-Überwachung -------------------------------------------
        //
        if (mHS2_GET_FLAG0_PARMOK) // Wenn parameter gültig ?
        {
            if (!mTIMER_GET_TMR3RUN           // Läuft beruhigungszeit ?
                && !mHS2_GET_HS2_FLAG_OTTIMER // Beruhigungszeit: 2000 ms
                && !mHS2_GET_HS2_FLAG_OTCORR  // Korrekturzyklus darf nicht schon laufen
            )
            {
                uwTimer3 = 2000;           // 2000 ms
                mTIMER_SET_TMR3RUN;        // Starten
                mHS2_SET_HS2_FLAG_OTTIMER; // Merken
            }

            if (!mTIMER_GET_TMR3RUN          // Beruhigungszeit schon fertig ?
                && mHS2_GET_HS2_FLAG_OTTIMER // Beruhigungszeit vorher gestartet ?
                && !mHS2_GET_HS2_FLAG_OTCORR // Korrekturzyklus darf nicht schon laufen
            )
            {
                mHS2_CLR_HS2_FLAG_OTTIMER; // Wurde gestartet und ist abgelaufen

                if (uwParm_POS_OT == uwParm_POS1) // OT = POS1
                {
                    // Stößel außerhalb des Fensters ?
                    if (uwParm_RAMPOS > (uwParm_POS_OT +
                                         ((uint16_t)ubParm_PARM_UT2 + (ubParm_PARM_UT2 >> 1))) ||
                        uwParm_RAMPOS <
                            (uwParm_POS_OT - ((uint16_t)ubParm_PARM_OT2 + (ubParm_PARM_OT2 >> 1))))
                    {
                        // Ja: korrigieren !
                        mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
                        mHS2_SET_HS2_FLAG_OTCORR;     // Besonderer SEEK
                        McycleSeekStateMachine(MC_SIGNAL_SEEK_UD_POS1);
                    }
                }
                if (uwParm_POS_OT == uwParm_POS2) // OT = POS2
                {
                    // Stößel im Pos._Fenster ?
                    if (uwParm_RAMPOS > uwParm_POS_OT + (uint16_t)ubParm_PARM_UT2 ||
                        uwParm_RAMPOS < uwParm_POS_OT - (uint16_t)ubParm_PARM_OT2)
                    {
                        // Nein: korrigieren !
                        mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
                        mHS2_SET_HS2_FLAG_OTCORR;     // Besonderer SEEK
                        McycleSeekStateMachine(MC_SIGNAL_SEEK_UD_POS2);
                    }
                }
            }
        }
        else
        {
            mHS2_CLR_HS2_FLAG_OTCORR; // Keine Parameter -> Kein OT watch
            mHS2_SET_HS2_FLAG_OTTIMER;
        }

        break;

    default: // Ungültiger Zustand !!!

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Im Zweifel alles Aus
        mHS2_CLR_DOUT_READY;                  // Fehler !
        break;
    } // Ende des Zustands-Automat

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleWheelStateMachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines WHEEL Zyklus.
//
// 09.10.03/Bra
//
//*********************************************************************
void McycleWheelStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // State-globale Signale ?
    {
    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_WHEEL_START0: // WHEEL beginnen

        mHS2_CLR_HS2_FLAG_WHEELREQ; // Request Flag löschen

        if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
            mHS2_CLR_DOUT_READY;                   // Fehler !
            return;
        }

        mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;               // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_WHEEL);         // Status = Wheel
        mHS2_CLR_DOUT0_VALVES;                    // Alle Ventile aus
        mHS2_SET_DOUT_READY;                      // READY während WHEEL aktiv !!!
        mHS2_SET_DOUT_DOWN_HP;                    // Hochdruck zuschalten
        mHS2_SET_DOUT_S_DOWN;                     // Spule langsam nach unten
        uwTimer3 = 2000;                          // Timeout-Timer mit 2000ms vorbelegen
        mTIMER_SET_TMR3RUN;                       // Timeout-Timer starten
        uwTimer2 = 20;                            // Verzögerung für Vorerregung UP 20 ms
        mTIMER_SET_TMR2RUN;                       // Timer starten
        mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS5);   // nächster Zustand

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2); // Nächster Zustand: zurück zu OT
        }

        break;

    case MC_CYCLE_WHEEL_SEEKPOS5: // WHEEL: POS5 nach unten anfahren

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_STAYPOS5); // In POS5 warten
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout UT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_WHEEL_TIMEOUT);        // Nächster Zustand
            break;
        }

        if (uwParm_RAMPOS >
            uwParm_POS5 - (uint16_t)ubParm_PARM_UT2) // UT erreicht ? UT2 !!! P0047-01/Bra
        {
            mHS2_SET_DOUT_UT;     // Signal setzen
            mHS2_CLR_DOUT_S_DOWN; // Spule langsam down abschalten
            // mHS2_SET_BOOSTREQ_3;                    // Spule langsam up 4ms schnellerregen
            mMC_SET_STATE(MC_STATE_WHEEL_STAYPOS5); // In POS5 warten
        }

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck abschalten
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2); // Nächster Zustand: zurück zu OT
        }

        break;

    case MC_CYCLE_WHEEL_STAYPOS5: // WHEEL: warte in POS5 bis START2 = 0

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck abschalten
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2); // Nächster Zustand: zurück zu OT
        }
        break;

    case MC_CYCLE_WHEEL_SEEKPOS2: // WHEEL: nach oben seek POS2

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_WHEEL_TIMEOUT);        // Fehler
            break;
        }

        if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
        {
            mHS2_CLR_DOUT_UT; // Signal rücksetzen
                              // mHS2_SET_DOUT_READY;                 // READY geht nie low während
                              // WHEEL
            mHS2_CLR_HS2_FLAG_WHEELREQ;       // Request Flag löschen
            mHS2_SET_STATUS0(MC_CYCLE_WHEEL); // Status = Ready
        }

        if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT2) // OT erreicht ? OT2 !! P0047-01/Bra
        {
            mHS2_SET_BOOSTREQ_2;              // Ja, Spule langsam down 4ms schnellerregen
            mHS2_CLR_DOUT_S_UP;               // Spule langsam Up abschalten
            mHS2_CLR_DOUT_DOWN_HP;            // Hochdruck abschalten
            mMC_SET_STATE(MC_STATE_WHEEL_OT); // Fertig
        }

        if (ubSignal == MC_SIGNAL_WHEEL_ON) // Sofortiger Neustart?
        {
            mMC_SET_STATE(MC_STATE_WHEEL); // Gleich wieder starten
            break;
        }

        break;

    case MC_CYCLE_WHEEL_OT:

        if (ubSignal == MC_SIGNAL_WHEEL_ON) // Neustart?
        {
            mMC_SET_STATE(MC_STATE_WHEEL); // Ja, gleich wieder starten
            break;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_OK); // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                     // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY);    // Zurück
        }

        break;

    case MC_CYCLE_WHEEL_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_WHEEL);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen

        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }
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

        mHS2_CLR_DOUT_UT;                         // Signal rücksetzen
        mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
        mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

        if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
            mHS2_CLR_DOUT_READY;                   // Fehler !
            return;
        }

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
        mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
        mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
        mHS2_SET_DOUT_DOWN_HP;                     // Hochdruck zuschalten
        mHS2_SET_DOUT_F_DOWN;                      // Spule Fast Down bestromen
        mHS2_SET_BOOSTREQ_0;                       // und Schnellerregen
        uwTimer2 = 10;                             // Zeitverzögerung für Vorerregung 10 ms
        mTIMER_SET_TMR2RUN;                        // Timer starten
        uwTimer3 = 1000;                           // Timeoutcounter vorbelegen 5000 ms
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

        if (uwParm_RAMPOS > uwParm_POS_OT + (uint16_t)ubParm_PARM_OT1) // OT verlassen ?
        {
            if (!mHS2_GET_FLAG0_HLTEST)
                mHS2_SET_DOUT_F_UP;             // Spule Fast Up vorerregen
            mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (uwParm_RAMPOS > (uwParm_POS5 - ubParm_UTREACHED)) // UT tatsächlich ?
            mHS2_SET_DOUT_UT;                                 // Signal setzen

        if (uwParm_RAMPOS > uwParm_POS5 - (uint16_t)ubParm_PARM_UT1) // UT erreicht ?
        {
            mHS2_SET_DOUT_F_UP;   // P0047-03: Spule Fast Up ein (nochmal wegen HLTEST )
            mHS2_CLR_DOUT_F_DOWN; // Spule Fast Down stromlos
            // mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck erst ab READY abschalten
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

        if (uwParm_RAMPOS > (uwParm_POS5 - ubParm_UTREACHED)) // UT tatsächlich ?
            mHS2_SET_DOUT_UT;                                 // Signal setzen

        if (uwParm_RAMPOS < uwParm_POS5 - (uint16_t)ubParm_PARM_UT1) // UT verlassen ?
        {
            if (!mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP; // Spule Fast Up stromlos

            mHS2_CLR_DOUT_DOWN_HP;            // 29.04.03 Daniel Haiber
            mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT1) // OT erreicht ?
        {
            mHS2_CLR_DOUT_DOWN_HP; // Hochdruck jetzt sicher abschalten
            if (mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP; // Spule Fast Up stromlos
        }
        if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
        {
            mHS2_CLR_DOUT_DOWN_HP;               // Hochdruck jetzt sicher abschalten
            mHS2_CLR_HS2_FLAG_PUNCHREQ;          // Request Flag löschen
            mHS2_SET_DOUT_READY;                 // Ready ausgeben
                                                 // mHS2_SET_DOUT_UT;						//
                                                 // P0047-07:
                                                 // UT Überwachung deaktiviert
            mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand

            // Ready wird ausgegeben, nun muß auch UT da gewesen sein !!!
            //
            // P0047-07: Keine Fehlererzeugung mehr !
            // if ( ! mHS2_GET_DOUT_UT )				// Muß da gewesen sein !!!
            //{
            //	mHS2_SET_STATUS1 ( HS2_STATUS1_PUNCH_NOUT);	// UT nicht erreicht
            //    mMC_SET_STATE( MC_STATE_PUNCH_TIMEOUT);     // Ja => Fehlerzustand !
            //}
            mHS2_CLR_DOUT_UT; // Signal rücksetzen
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
            if (mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP;           // Spule Fast Up stromlos
            mMC_SET_STATE(MC_STATE_PUNCH_OT); // Fertig
        }
        if (ubSignal == MC_SIGNAL_PUNCH) // Sofortiger Neustart?
        {
            mMC_SET_STATE(MC_STATE_PUNCH); // Gleich wieder starten
            break;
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
            mMC_SET_STATE(MC_STATE_PUNCH); // Gleich wieder starten
            break;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK); // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nicht mehr Busy
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Neuer Status

            mTIMER_CLR_TMR3RUN;        // P0047-04: TIMER wieder freigeben
            mHS2_CLR_HS2_FLAG_OTTIMER; // P0047-04: OT Korr. neue Wartezeit P0047-04

            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }
        break;

    case MC_CYCLE_PUNCH_TIMEOUT:

        // STATUS1 wurde bereits gesetzt, je nach Ursache !
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH); // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;   // Fehler !
        mHS2_CLR_FLAG0_HOMEOK; // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;   // Fehler !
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

        mHS2_CLR_HS2_FLAG_FORMREQ; // Request Flag löschen

        if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
            mHS2_CLR_DOUT_READY;                   // Fehler !
            return;
        }

        mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_FORM);         // Status = Prägen
        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventuile aus
        mHS2_CLR_DOUT_READY;                     // Zyklus aktiv
        mHS2_SET_DOUT_DOWN_HP;                   // Hochdruck zuschalten
        mHS2_SET_DOUT_S_DOWN;                    // Spule langsam nach unten
        // mHS2_SET_BOOSTREQ_2;                 // Ohne Schnellerregung P0047-01/Bra
        uwTimer3 = 0x07D0;                        // Timeout-Timer mit 2000ms vorbelegen
        mTIMER_SET_TMR3RUN;                       // Timeout-Timer starten
        uwTimer2 = 0x11;                          // Verzögerung für Vorerregung UP 17ms
        mTIMER_SET_TMR2RUN;                       // Timer starten
        mMC_SET_STATE(MC_STATE_FORM_START1_WAIT); // nächster Zustand
        break;

    case MC_CYCLE_FORM_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Ist Verzögerungszeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_FORM_START1); // Ja, nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_START1:

        if (uwParm_RAMPOS > uwParm_POS_OT + (uint16_t)ubParm_PARM_OT2) // OT verlassen ?
        {
            mMC_SET_STATE(MC_STATE_FORM_DOWN); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_DOWN:

        if (uwParm_RAMPOS >
            uwParm_POS5 - (uint16_t)ubParm_PARM_UT2) // UT erreicht ? UT2 !!! P0047-01/Bra
        {
            mHS2_SET_DOUT_UT;                     // Signal setzen
            mHS2_CLR_DOUT_S_DOWN;                 // Spule langsam down abschalten
            mHS2_SET_BOOSTREQ_3;                  // Spule langsam up 4ms schnellerregen
            uwTimer2 = (uint16_t)ubParm_TIME2;    // Wartezeit im UT setzen
            mTIMER_SET_TMR2RUN;                   // Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UT_WAIT); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout UT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_FORM_UT_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Wartezeit abgelaufen?
        {
            mHS2_SET_DOUT_S_UP; // Ja, Spule Langsam Up ein
            // mHS2_SET_BOOSTREQ_3;                 // Ohne Schnellerregung P0047-01/Bra
            uwTimer3 = 0x07d0;            // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;           // Timer starten
            ubMcState = MC_CYCLE_FORM_UT; // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (uwParm_RAMPOS < uwParm_POS5 - (uint16_t)ubParm_PARM_UT2) // UT verlassen ?
        {
            mMC_SET_STATE(MC_STATE_FORM_UP); // Ja nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
            break;
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (uwParm_RAMPOS < uwParm_POS6) // Ready Fenster erreicht ?
        {
            mHS2_CLR_DOUT_UT;                   // Signal rücksetzen
            mHS2_SET_DOUT_READY;                // Ready ausgeben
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

        if (uwParm_RAMPOS < uwParm_POS_OT + ubParm_PARM_OT2) // OT erreicht ? OT2 !! P0047-01/Bra
        {
            mHS2_SET_BOOSTREQ_2;             // Ja, Spule langsam down 4ms schnellerregen
            mHS2_CLR_DOUT_S_UP;              // Spule langsam Up abschalten
            mHS2_CLR_DOUT_DOWN_HP;           // Hochdruck abschalten
            mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig
        }
        if (ubSignal == MC_SIGNAL_FORM) // Sofortiger Neustart?
        {
            mHS2_SET_BOOSTREQ_2;          // Ja, Spule langsam down 4ms Schnellerregen
            mHS2_CLR_DOUT_S_UP;           // Spule langsam Up ausschalten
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
        mHS2_SET_STATUS0(MC_CYCLE_FORM);      // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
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
    switch (ubMcState)
    {
    case MC_CYCLE_HOME_START:

        mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY); // Status
        mHS2_CLR_FLAG0_HOMEOK;                   // Neuer Versuch
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_HOME);         // Neuer Status
        mHS2_CLR_DOUT_READY;                     // Kein Ready
        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventuile aus
        mMC_SET_STATE(MC_STATE_HOME_F_UP);       // Nächster Zustand
        uwParm_POS_OT = 0;
        break;

    case MC_CYCLE_HOME_F_UP:

        mHS2_SET_DOUT_DOWN_HP;                  // Hochdruck wieder ein - AUS P0047-02/Bra
        mHS2_SET_DOUT_F_UP;                     // Spule Fast Up bestromen
        uwTimer2 = 50;                          // Timer vorbelegen 50 ms P0047-01/Bra
        mTIMER_SET_TMR2RUN;                     // Timer starten
        mMC_SET_STATE(MC_STATE_HOME_F_UP_WAIT); // Nächster Zustand
        break;

    case MC_CYCLE_HOME_F_UP_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Ist Zeit abgelaufen?
        {
            mHS2_CLR_DOUT_F_UP; // Spule Fast Up stromlos
            mHS2_SET_DOUT_S_UP; // Spule Slow Up bestromen
            uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000 ms dezimal P0047-02/Bra
            mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
            mMC_SET_STATE(MC_STATE_HOME_SEEK_1); // Nächster Zustand
        }
        break;

    case MC_CYCLE_HOME_SEEK_1:

        if (uwParm_RAMPOS < HS2_REFPOS1) // Stössel oberhalb Parameter 1?
        {
            mHS2_CLR_DOUT_S_UP;   // Spule Slow Up stromlos
            mHS2_SET_DOUT_S_DOWN; // Spule Slow Down bestromen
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
            mHS2_CLR_DOUT_S_DOWN;               // Spule Slow Down stromlos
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
        mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow Down stromlos
        mHS2_CLR_DOUT_S_UP;                     // Spule Slow Up stromlos
        mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Zyklus nicht mehr aktiv
        mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck abschalten
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED); // Zurück
        // mHS2_SET_DOUT_NOERROR;                  // Fehlerbit löschen !
        mHS2_SET_FLAG0_HOMEOK; // Erfolg merken
        break;

    case MC_CYCLE_HOME_TIMEOUT:

        // STATUS0 wurde bereits je nach Ursache gesetzt !
        mHS2_CLR_DOUT_DOWN_HP;                // Hochdruck abschalten
        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
        break;
    }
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
    // uint8_t ubOffset = 0;                      // Offset ist Richtungsabhängig !

    if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
    {
        mMC_SET_STATE(MC_CYCLE_BASIC_LOCKED); // Befehl abweisen !
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        return;
    }

    switch (ubSignal)
    {
    case MC_SIGNAL_SEEK_UD_POS1: // Position 1 ?

        uwParm_POS_OT = uwParm_POS1;
        mHS2_CLR_HS2_FLAG_SEEKPOS1REQ;
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    case MC_SIGNAL_SEEK_UD_POS2: // Position 2 ?

        uwParm_POS_OT = uwParm_POS2;
        mHS2_CLR_HS2_FLAG_SEEKPOS2REQ;
        mMC_SET_STATE(MC_STATE_SEEK);
        break;
    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_SEEK_START:

        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_SEEK);         // Status seek
        // ubOffset =  ubParm_PARM_OT2;     		// Fenster: muß Richtungsabhängig sein !
        // P0047-01/Bra
        uwTimer3 = 5000;               // TIMEOUT COUNTER vorbelegen 5000ms P0047-01/Bra Dezimal !
        mTIMER_SET_TMR3RUN;            // TIMEOUT COUNTER starten
        if (!mHS2_GET_HS2_FLAG_OTCORR) // Ist es ein OT-Drift Kompensationszyklus ?
        {
            mHS2_CLR_DOUT_READY; // "Normaler" Seek, READY geht low
        }

        if (uwParm_RAMPOS < uwParm_POS_OT) // Stössel oberhalb?
        {
            // Wieder mit Hochdruck (P0047-02/Bra), "ubOffset" wird implizit bestimmt P0047-01/Bra
            mHS2_SET_DOUT_DOWN_HP;             // Hochdruck zuschalten
            mHS2_SET_DOUT_S_DOWN;              // Spule Slow Down bestromen
            mHS2_CLR_DOUT_S_UP;                // Andere Spule AUS P0047-01/Bra
            mMC_SET_STATE(MC_STATE_SEEK_DOWN); // Nächster Zustand: auf Position warten
            break;
        }
        else if (uwParm_RAMPOS > uwParm_POS_OT) // Stössel unterhalb?
        {
            // Wieder mit Hochdruck (P0047-02/Bra), "ubOffset" wird implizit bestimmt P0047-01/Bra
            mHS2_SET_DOUT_DOWN_HP;           // Hochdruck zuschalten
            mHS2_SET_DOUT_S_UP;              // Spule Slow Up bestromen
            mHS2_CLR_DOUT_S_DOWN;            // Andere Spule AUS P0047-01/Bra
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

        if (uwParm_RAMPOS > (uwParm_POS_OT - (uint16_t)ubParm_PARM_UT2)) // Stössel unterhalb oberer
        {                                                                // Grenze?
            mHS2_CLR_DOUT_S_DOWN;                                        // Spule Slow Down Stromlos
            mHS2_SET_BOOSTREQ_3;                                         // Boost Puls auf Slow-UP
            mMC_SET_STATE(MC_STATE_SEEK_END);                            // Fertig ! P0047-01/Bra
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
        }
        break;

    case MC_CYCLE_SEEK_UP:

        if (uwParm_RAMPOS < (uwParm_POS_OT + (uint16_t)ubParm_PARM_OT2)) // Stössel oberhalb unterer
        {                                                                // Grenze?
            mHS2_CLR_DOUT_S_UP;                                          // Spule Slow Up Stromlos
            mHS2_SET_BOOSTREQ_2;                                         // Boost Puls auf Slow-DOWN
            mMC_SET_STATE(MC_STATE_SEEK_END);                            // Fertig ! P0047-01/Bra
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
        }

        break;

    case MC_CYCLE_SEEK_END:

        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK); // Status
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Status Ready
        mHS2_CLR_DOUT_DOWN_HP;                 // Hochdruck abschalten
        mHS2_CLR_DOUT_S_UP;                    // Spule Slow Up Stromlos
        mHS2_CLR_DOUT_S_DOWN;                  // Spule Slow Down Stromlos
        mHS2_SET_DOUT_READY;                   // Ready ausgeben
        mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Zyklus nicht mehr aktiv
        mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
        mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
        mHS2_SET_HS2_FLAG_SEEKFINISH;          // Beendigung signalisieren
        if (mHS2_GET_HS2_FLAG_OTCORR)          // Ist es ein OT-Drift Kompensationszyklus ?
            mHS2_CLR_HS2_FLAG_OTCORR;          // Ja: fertig melden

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
static void McycleJogStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_JOG_STOP: // JOG Ende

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
            mHS2_CLR_DOUT_S_UP;    // Spule Slow Up aus
            mHS2_SET_DOUT_S_DOWN;  // Spule Slow Down bestromen
            mHS2_SET_DOUT_DOWN_HP; // Hochdruck zuschalten
        }
        else if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_S_DOWN;  // Spule Slow Down aus
            mHS2_SET_DOUT_S_UP;    // Spule Slow Up bestromen
            mHS2_SET_DOUT_DOWN_HP; // Hochdruck zuschalten
        }
        else
        {
            mHS2_CLR_DOUT_S_DOWN;  // Spule Slow Down aus
            mHS2_CLR_DOUT_S_UP;    // Spule Slow Up aus
            mHS2_CLR_DOUT_DOWN_HP; // Hochdruck aus
        }
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_READY;                  // Fehler !
        break;
    }
    return;
}

/****************** Ende: MCYCLE.C ******************************************/
