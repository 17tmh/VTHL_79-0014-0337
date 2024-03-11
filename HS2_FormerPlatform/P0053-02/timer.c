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

#define THIS_IS_TIMER 1
//#define CCS_PIC_C 1*/

//#include "16f874.h"
//#include "hltype.h"
//#include "asy232.h
//#include "hs2.h"
//#include "timer.h"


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
void timer0_isr( )
{
    set_timer0( 0x12 );                 // Reload Wert
    enable_interrupts( INT_TIMER0 );    // Und INT wieder freigeben
    //Hs2ReadAIN0();                    // Analogwert lesen
    //Asy232comHandler();               // Zeichen aus Puffer empfangen / senden


    if( mTIMER_GET_TMR0RUN )            // 1. Kurzzeit-Timer
    {
        if ( ubTimer0 )                 // Läuft ?
            --ubTimer0;                 // Ja: zählen
        if ( ubTimer0 == 0 )            // Abgelaufen ?
            mTIMER_CLR_TMR0RUN;         // Ja: Flag löschen
    }

    if( mTIMER_GET_TMR1RUN )            // 2. Kurzzeit-Timer, löscht alle BOOSTER
    {
        if ( ubTimer1 )                 // Läuft ?
            --ubTimer1;                 // Ja: zählen
        if ( ubTimer1 == 0 )            // Abgelaufen ?
        {
            mTIMER_CLR_TMR1RUN;         // Ja: Flag löschen
            BOOST0 = 0;                 // Und Booster ausmachen
            BOOST1 = 0;
            
#ifdef P16F874 
            
            BOOST2 = 0;
            BOOST3 = 0;
#endif         
#ifdef P16F877 
            
            BOOST2 = 0;
            BOOST3 = 0;
#endif            
        }
    }

    ++ ubTimer1msPrescale;              // Vorteiler für Langzeit-Timer: 1 ms
    if ( ubTimer1msPrescale >= 5 )      // Vorteiler = 5
    {
        ubTimer1msPrescale = 0;         // Neu aufziehen

        if( mTIMER_GET_TMR2RUN )        // 1. Langzeit-Timer
        {
            if ( uwTimer2 )             // Läuft ?
                --uwTimer2;             // Ja: zählen
            if(  uwTimer2 == 0 )        // Abgelaufen ?
                mTIMER_CLR_TMR2RUN;     // Ja: Flag löschen
        }

        if( mTIMER_GET_TMR3RUN )        // 2. Langzeit-Timer
        {
            if ( uwTimer3 )             // Läuft ?
                --uwTimer3;             // Ja: zählen
            if(  uwTimer3 == 0 )        // Abgelaufen ?
                mTIMER_CLR_TMR3RUN;     // Ja: Flag löschen
        }
    }
}


//---------------- Ende: TIMER.C ----------------------------------------
