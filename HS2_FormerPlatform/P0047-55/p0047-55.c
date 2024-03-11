//---------------------------------------------------------------------------
//
// Modul    : P0047-55.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 11.02.05/Hai
//            Version für PIC16F877/A
//
//			  READY wenn RAMPOS > POS6
//			  UDSEL Anforderung merken
//			  Resettelegramm Quittieren
//			  Warmstart nach Softreset
//			  Punch/Form auch aus Pos1
//
//			  Nach UDSEL Betätigung geht SeekPos nicht mehr -> behoben
//			  Nach UDSEL Betätigung vibriert Stößel -> behoben
//
//---------------------------------------------------------------------------

#define F877
#define full

#ifdef F877

#include "16F877.h"

#else

#include "16F874.h"

#endif

// #DEVICE ICD=TRUE

#include "version.h"
#include "asy232.h"
#include "timer.h"
#include "mcycle.h"
#include "hs2.h"
#include "selftest.h"

#ORG 0x0EDF, 0x0FFF {}

#include "timer.c"
#include "hs2.c"
#include "mcycle.c"
#include "init.c"
#include "asy232.c"
#include "selftest.c"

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
    HwInitPic16f877();                 // Initialisierung Pic
    HS2InitVariables();                // Vorbelegen
    Asy232init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen

#ifdef F877

    if (ubParm_MODE == 0x0F) // Selbsttest ?
        Selftest();          // Aufruf Selbsttest Funktion

#endif

    HS2InitParameters();  // Für Parameter muß MODE schon eingelesen sein
    Hs2MessageHandler(1); // Messagehandler Initialisieren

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

        ubDIN0_OLD = ubParm_DIN0; // Vorgeschichte für Flankenerkennung
        Hs2ReadDINs();            // Digitale Eingänge lesen
        Hs2ReadAIN0();            // Analogwert lesen

        ubSignal = Hs2GetSignal();    // HW Signal (braucht Flankenerkennung)
        McycleStateMachine(ubSignal); // Nachricht verarbeiten

        // Hs2WriteDOUTs();                         // Digitale Ausgänge schreiben

        ubSignal = Hs2MessageHandler(0); // Telegramm verarbeiten
        if (ubSignal == MC_SIGNAL_RESET)
            goto WarmStart;

        McycleStateMachine(ubSignal); // Nachricht verarbeiten

        Hs2WriteDOUTs();            // Digitale Ausgänge schreiben
        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
    }                               // Endlosschleife
}

//-------------------- Ende: P0047-55.C ------------------------------------------
