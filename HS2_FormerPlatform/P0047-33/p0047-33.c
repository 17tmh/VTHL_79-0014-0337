//---------------------------------------------------------------------------
//
// Modul    : P0047-33.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 23.08.05/Hai
//            Version für PIC16F877
//
// Änderung :
//
//---------------------------------------------------------------------------
#define P16F877

#define full
#define selbsttest

#ifdef P16F874
#include "16F874.h"
#endif

#ifdef P16F877
#include "16F877.h"
#endif

#include "version.h"

#include "timer.h"
#include "mcycle.h"
#include "hs2.h"

#ifdef selbsttest
#include "selftest.h"
#endif

#include "timer.c"
#include "hs2.c"
#include "mcycle.c"

#ifdef selbsttest
#include "selftest.c"
#endif

#include "init.c"

#fuses HS, NOWDT, PROTECT, PUT, NOBROWNOUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
#reserve 0x6D
#reserve 0xEB : 0xF0
#zero_ram // Alle Variablen werden NULL gesetzt

void main(void)
{
    int8 ubSignal;
    ubSignal = 0;

WarmStart:
    HwInitPic16f874();   // Initialisierung Pic
    HS2InitVariables();  // Vorbelegen
    Hs2ReadDINs();       // Dip-Switch lesen
    HS2InitParameters(); // Für Parameter muß MODE schon eingelesen sein

    // Lebenszeichen
    if (!ubSignal)
    {
        for (ubSignal = 0; ubSignal < 3; ubSignal++)
        {
            mHS2_SET_DOUT_READY;
            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
            DELAY_MS(250);
            mHS2_CLR_DOUT_READY;
            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
            DELAY_MS(250);
        }
    }

    mHS2_SET_DOUT_NOERROR; // Bis jetzt kein Fehler ...

    while (1) // Endlosschleife
    {
        if (!mHS2_GET_DIN_RUN) // RUN von PLC ?
            goto WarmStart;

        ubDIN0_OLD = ubParm_DIN0;     // Vorgeschichte für Flankenerkennung
        Hs2ReadDINs();                // Digitale Eingänge lesen
        Hs2ReadAIN0();                // Analogwert lesen
        ubSignal = Hs2GetSignal();    // HW Signal (braucht Flankenerkennung)
        McycleStateMachine(ubSignal); // Nachricht verarbeiten
        Hs2WriteDOUTs();              // Digitale Ausgänge schreiben
        Hs2GenerateBoosterSignal();   // Bearbeitung Boostausgänge
    }                                 // Endlosschleife
}
