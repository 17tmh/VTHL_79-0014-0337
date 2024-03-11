//---------------------------------------------------------------------------
//
// Modul    : P0047-08.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 29.04.03/Hai
//            Version für PIC16F877
//
// Änderung : 31.07.02/Bra P0047-02
//
//	      08.10.02/Bra	- noch nicht freigegeben !
//				Synchronisiertes Lesen von RAMPOS_LO/HI
//
// Änderung : 08.10.02/Bra P0047-07
//            Behandlung von UdReached
//            WHEEL Mode
//
// Änderung : 19.02.04/Hai P0047-08
//			  READY wenn RAMPOS > POS6
//			  UDSEL Anforderung merken
//			  Resettelegramm Quitieren
//			  Warmstart nach Softreset
//			  Punch/Form auch aus Pos1
//
// Änderung : 27.09.04/Hai P0047-10
//            FUSE NOBROWNOUT
//---------------------------------------------------------------------------

//
// Prozessor Auswahl -----------------------------------------------
//

#include "16F877.h"

#include "version.h"

#include "asy232.h"
#include "timer.h"
#include "init.h"
#include "hs2.h"
#include "mcycle.h"
#include "selftest.h"

#ORG 0x0EDF, 0x0FFF {}

#include "asy232.c"
#include "timer.c"
#include "init.c"
#include "hs2.c"
#include "mcycle.c"
#include "selftest.c"

#fuses HS, NOWDT, PROTECT, NOBROWNOUT, PUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
#reserve 0x6D
#reserve 0x70
#reserve 0xEB : 0xF0
#reserve 0x16D
#reserve 0x18E : 0x18F
#reserve 0x1EB : 0x1F0 // Compiler Message: out of range

#zero_ram // Alle Variablen werden NULL gesetzt

void main(void)
{
    int8 ubSignal;

    ubSignal = 0;

WarmStart:
    HwInitPic16f874();                 // Initialisierung Pic
    HS2InitVariables();                // Vorbelegen
    Hs2MessageHandler(1);              // P0047-03: State Machine initialisieren
    Asy232init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen
    if (ubParm_MODE == 0x0F)           // Selbsttest ?
        Selftest();                    // Aufruf Selbsttest Funktion
    HS2InitParameters();               // Für Parameter muß MODE schon eingelesen sein

    // Lebenszeichen
    if (!ubSignal) // That's the startup blinky is only active at FIRST startup (not WarmStart!)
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

        ubSignal = Hs2GetSignal();       // HW Signal (braucht Flankenerkennung)
        McycleStateMachine(ubSignal);    // Nachricht verarbeiten
        Hs2WriteDOUTs();                 // Digitale Ausgänge schreiben
        ubSignal = Hs2MessageHandler(0); // Telegramm verarbeiten
        if (ubSignal == MC_SIGNAL_RESET) // Resetbehandlung
            goto WarmStart;
        McycleStateMachine(ubSignal); // Nachricht verarbeiten
        Hs2WriteDOUTs();              // Digitale Ausgänge schreiben

        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
    }                               // Endlosschleife
}

//-------------------- Ende: P0047-08.C ------------------------------------------
