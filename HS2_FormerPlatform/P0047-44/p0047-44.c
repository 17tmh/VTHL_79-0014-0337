//---------------------------------------------------------------------------
//
// Modul    : P0047-44.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 29.04.03/Hai
//            Version für PIC16F874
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
// Änderung : 28.10.03/Bra P0047-40
//            Fanuc RS-232 Protokoll
//
// Änderung : 23.02.04/Hai P0047-42
//
//			  READY wenn RAMPOS > POS6
//			  UDSEL Anforderung merken
//			  Telegrammpuffer jedes mal neu aufsetzen
//			  Warmstart nach Softreset
//			  Punch/Form auch aus Pos1
// Änderung : 27.09.04/Hai P0047-44
//            FUSE NOBROWNOUT
//---------------------------------------------------------------------------

// #define debug 1
//
//  Prozessor Auswahl -----------------------------------------------
//
#include "16F877.h"

#fuses HS, NOWDT, PROTECT, NOBROWNOUT, PUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion

#reserve 0x70          // PIC16F877
#reserve 0xF0          // PIC16F877
#reserve 0x170         // PIC16F877
#reserve 0x18E : 0x18F // PIC16F877
#reserve 0x1EB : 0x1F0 // PIC16F877

#zero_ram // Alle Variablen werden NULL gesetzt

#ORG 0x0EDF, 0x0FFF {}

//
// RS-232 Protokoll
//
// Entweder RS232_HL     ( 4 Byte telegramme RX/TX)
// oder     RS232_FANUC  ( 2 * 5 Byte telegramme nur RX + REQ/ACK)
#define RS232_FANUC 1
#define RS232_HL    0

#include "version.h"

#include "asy232.h"
#include "timer.h"
#include "init.h"
#include "hs2.h"
#include "hs2fanuc.h"
#include "mcycle.h"
#include "selftest.h"
#include "p0047-44.h"

#include "asy232.c"
#include "timer.c"
#include "init.c"
#include "hs2.c"
#include "hs2fanuc.c"
#include "mcycle.c"
#include "selftest.c"

void main(void)
{
    int8 ubSignal;

    ubSignal = 0;
WarmStart:
    HwInitPic16f874();                      // Initialisierung Pic
    HS2InitVariables();                     // Vorbelegen
    Hs2MessageHandler(HS2_MSG_SIGNAL_INIT); // P0047-03: State Machine initialisieren
    Asy232init(ASY_BAUD_9600_8_20MHZ);      // Schnittstelleninitialisierung
    Hs2ReadDINs();                          // Dip-Switch lesen
    if (ubParm_MODE == 0x0F)                // Selbsttest ?
        Selftest();                         // Aufruf Selbsttest Funktion
    HS2InitParameters();                    // Für Parameter muß MODE schon eingelesen sein
    // mHS2_SET_DOUT_NOERROR;                          // Bis jetzt kein Fehler ...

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

    //    if( debug )
    //    	mHS2_SET_FLAG0_HLTEST;

    while (1) // Endlosschleife
    {
#if RS232_HL == 1
        if (!mHS2_GET_DIN_RUN) // RUN von PLC ?
            goto WarmStart;
#endif
        ubDIN0_OLD = ubParm_DIN0; // Vorgeschichte für Flankenerkennung
        Hs2ReadDINs();            // Digitale Eingänge lesen
        Hs2ReadAIN0();            // Analogwert lesen

        ubSignal = Hs2GetSignal();                        // HW Signal (braucht Flankenerkennung)
        McycleStateMachine(ubSignal);                     // Nachricht verarbeiten
        Hs2WriteDOUTs();                                  // Digitale Ausgänge schreiben
        ubSignal = Hs2MessageHandler(HS2_MSG_SIGNAL_NOP); // Telegramm verarbeten
        if (ubSignal == MC_SIGNAL_RESET)                  // Resetbehandlung
            goto WarmStart;
        McycleStateMachine(ubSignal); // Nachricht verarbeiten
        Hs2WriteDOUTs();              // Digitale Ausgänge schreiben

        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
    }                               // Endlosschleife
}

//-------------------- Ende: P0047-42.C ------------------------------------------
