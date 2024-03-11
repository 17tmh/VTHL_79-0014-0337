//------------------------------------------------------------------
//
// Modul    : TIMER.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Routienen f�r Zeitgennerierung
//
// Datum    : 02.07.02/Hai (in Arbeit)
//            Version f�r PIC16F874
//
// Datum    : 31.07.02/Bra P0047-02
//            Vern�nftige Kommentare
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

#int_timer0
void timer0_isr()
{
    set_timer0(0x12);              // Reload Wert
    enable_interrupts(INT_TIMER0); // Und INT wieder freigeben

    if (mTIMER_GET_TMR0RUN) // 1. Kurzzeit-Timer
    {
        if (ubTimer0)           // L�uft ?
            --ubTimer0;         // Ja: z�hlen
        if (ubTimer0 == 0)      // Abgelaufen ?
            mTIMER_CLR_TMR0RUN; // Ja: Flag l�schen
    }

    if (mTIMER_GET_TMR1RUN) // 2. Kurzzeit-Timer, l�scht alle BOOSTER
    {
        if (ubTimer1)      // L�uft ?
            --ubTimer1;    // Ja: z�hlen
        if (ubTimer1 == 0) // Abgelaufen ?
        {
            mTIMER_CLR_TMR1RUN; // Ja: Flag l�schen
            BOOST0 = 0;         // Und Booster ausmachen
            BOOST1 = 0;
            BOOST2 = 0;
            BOOST3 = 0;
        }
    }

    ++ubTimer1msPrescale;        // Vorteiler f�r Langzeit-Timer: 1 ms
    if (ubTimer1msPrescale >= 5) // Vorteiler = 5
    {
        ubTimer1msPrescale = 0; // Neu aufziehen

        if (mTIMER_GET_TMR2RUN) // 1. Langzeit-Timer
        {
            if (uwTimer2)           // L�uft ?
                --uwTimer2;         // Ja: z�hlen
            if (uwTimer2 == 0)      // Abgelaufen ?
                mTIMER_CLR_TMR2RUN; // Ja: Flag l�schen
        }

        if (mTIMER_GET_TMR3RUN) // 2. Langzeit-Timer
        {
            if (uwTimer3)           // L�uft ?
                --uwTimer3;         // Ja: z�hlen
            if (uwTimer3 == 0)      // Abgelaufen ?
                mTIMER_CLR_TMR3RUN; // Ja: Flag l�schen
        }
    }
}

//---------------- Ende: TIMER.C ----------------------------------------
