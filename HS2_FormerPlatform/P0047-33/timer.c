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

#int_timer0
void timer0_isr()
{
    uint8_t ubIndex;

    set_timer0(0x12); // Reload Wert

    // 2024-02-26 This next line is actually not necessary!
    // enable_interrupts( INT_TIMER0 );    // Und INT wieder freigeben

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
            BOOST0 = 0;         // Und Booster ausmachen
            BOOST1 = 0;
            BOOST2 = 0;
            BOOST3 = 0;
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

        // Hier wird die Überwachung der Maximalanzahl von 80 Boosts auf 2s bearbeitet
        // Der Überprüfungsintervall ist 40ms. Die Queue für die gleitende Messung ist 50 Einträge
        // gross
        // -> 40ms * 50 = 2s. Alle 40ms wird ein neuer Wert in die Queue geschrieben.
        // Die Variable ubBoostsIn2s hält den eigentlichen Mittelwert
        // bei jedem Durchgang wird der Wert vor 2s abgezogen und der neueste Wert aufaddiert.
        // wird die maximale Boostanzahl von 80 Boosts pro 2s überschritten, wird der Booster
        // gesperrt ( min für 40ms ) nach der Unterschreitung des Grenzwertes wieder freigegeben.

        ubQueuePrescale++;

        if (ubQueuePrescale >= 40)
        {
            // Boostereignisse in Queue
            ubBoostQueue[ubQueueIndex] = ubBoostCounter;

            // Index für Eintrag vor 2s berechnen
            ubIndex = ubQueueIndex + 1;
            // Wenn Queuegrösse überschritten zurück auf Anfang
            if (ubIndex == 50)
                ubIndex = 0;

            // Boosts von vor 2s von Mittelwertsvariable abziehen
            ubBoostsIn2s -= ubBoostQueue[ubIndex];
            // Aktuelle Boosts auf Mittelwertsvariable addieren
            ubBoostsIn2s += ubBoostQueue[ubQueueIndex];
            // Zähler der Boosts zurücksetzen
            ubBoostCounter = 0;
            // Neue Queuestelle berechnen
            ubQueueIndex++;

            if (ubQueueIndex == 50)
            {
                ubQueueIndex = 0;
            }
            // Überprüfung ob Boostanzahl überschritten
            if (ubBoostsIn2s >= 80)
            {
                mHS2_SET_HS2_FLAG_NO_BOOST;
            }
            else
            {
                mHS2_CLR_HS2_FLAG_NO_BOOST;
            }
            // Prescaller zurücksetzen.
            ubQueuePrescale = 0;
        }
    }
}
