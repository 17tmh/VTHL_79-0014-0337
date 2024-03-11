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

#int_timer0
void timer0_isr()
{
#ifdef P16F628
    set_timer0(92); // Reload Wert
#else
    set_timer0(0x12); // Reload Wert
#endif
    enable_interrupts(INT_TIMER0); // Und INT wieder freigeben
    // Hs2ReadAIN0();                              // Analogwert lesen
    // Asy232comHandler();               // Zeichen aus Puffer empfangen / senden

    if (!mHS2_GET_SELFTEST)
    {
        Hs2ReadDINs(); // Digitale Eingänge lesen

        Hs2ProcessDinDout(); // Digitale Eingänge verarbeiten

        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge

        Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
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
#ifdef P16F877
                mHS2_CLR_BOOST_2;
                mHS2_CLR_BOOST_3;
#endif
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
