//---------------------------------------------------------------------------
//
// Modul    : P0047-78.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 12.01.06/Hai
//            Version für PIC16F877
//
// Datum    : 26.10.03/Bra
//            Basierend auf P0047-53
//            RS-232 für Fanuc READER PUNCHER Interface
//            Geänderte HW-Signale:
//            RUN      -> REQ       Fanuc will Daten senden
//            NOERR    -> ACK       HS2 ist bereit für Daten
//
//
// Datum    : 30.01.04/Bra      P0047-72
//            Hardware UNLOCK
//
// Datum	: 24.02.04/Hai		P0047-74
//			  READY wenn RAMPOS > POS6
//			  UDSEL Anforderung merken
//			  Telegrammpuffer jedes mal neu aufsetzen
//			  Warmstart nach Softreset
//			  Punch/Form auch aus Pos1
// Datum    : 28.09.04/Hai
//            Version für PIC16F877/A Fusebit Brouwnout nicht mehr gesetzt
//
// Datum    : 12.01.06/Hai
//            Version für PIC16F877/A ASY232.C prif Flag wird durch dummyread
//            des Empfangsregister gelöscht ( Flag ist readonly )
//
// Datum    : 20.10.06/Hai
//            Neues Kommando Seekpos5
//---------------------------------------------------------------------------

#include "16F877.h"

#include "version.h"

#include "asy232.h"
#include "timer.h"
#include "hs2.h"
#include "init.h"
#include "mcycle.h"
#include "hs2fanuc.h"
#include "selftest.h"

#include "asy232.c"
#include "timer.c"
#include "hs2.c"
#include "mcycle.c"
#include "HS2FANUC.C"
#include "init.c"
#include "selftest.c"

#fuses HS, NOWDT, PROTECT, PUT, NOBROWNOUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion

// 16F874: 0x6D, 0xEB-0xF0,  0x16D, 0x18E-0x18F, 0x1EB-0x1F0	CODE: 0x0EE0-0x0FFF
//    #reserve 0x6D               // PIC16F874
//    #reserve 0xEB:0xF0          // PIC16F874
//    #reserve 0x16D              // PIC16F874
//    #reserve 0x18E:0x18F        // PIC16F874
//    #reserve 0x1EB:0x1F0        // PIC16F874

// 16F877: 0x70, 0xF0, 0x170, 0x18E-0x18F, 0x1EB-0x1F0          CODE: 0x1F00-0x1FFF
#reserve 0x70          // PIC16F877
#reserve 0xF0          // PIC16F877
#reserve 0x170         // PIC16F877
#reserve 0x18E : 0x18F // PIC16F877
#reserve 0x1EB : 0x1F0 // PIC16F877

void main(void)
{
    int8 ubSignal;
    ubHomeCounter = 0;
    ubMsgCounter  = 0;

    ubSignal = 0;

WarmStart:
    HwInitPic16f877();                 // Initialisierung Pic
    HS2InitVariables();                // Vorbelegen
    Asy232init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen

    if (ubParm_MODE == 0x0F) // Selbsttest ?
        Selftest();          // Aufruf Selbsttest Funktion

    HS2InitParameters();                    // Für Parameter muß MODE schon eingelesen sein
    HS2MessageHandler(HS2_MSG_SIGNAL_INIT); // Messagehandler Initialisieren
    // mHS2_SET_DOUT_NOERROR;                       // Bis jetzt kein Fehler ...; P0047-70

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

    while (1) // Endlosschleife
    {
        // if ( ! mHS2_GET_DIN_RUN )					// RUN von PLC ?    P0047-70
        //     goto WarmStart;

        ubDIN0_OLD = ubParm_DIN0; // Vorgeschichte für Flankenerkennung
        Hs2ReadDINs();            // Digitale Eingänge lesen
        Hs2ReadAIN0();            // Analogwert lesen

        ubSignal = Hs2GetSignal();    // HW Signal (braucht Flankenerkennung)
        McycleStateMachine(ubSignal); // Nachricht verarbeiten

        ubSignal = Hs2MessageHandler(HS2_MSG_SIGNAL_NOP); // Telegramm verarbeten
        if (ubSignal == MC_SIGNAL_RESET)                  // Resetbehandlung
            goto WarmStart;
        McycleStateMachine(ubSignal); // Nachricht verarbeiten

        Hs2WriteDOUTs();            // Digitale Ausgänge schreiben
        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
    }                               // Endlosschleife
}

//-------------------- Ende: P0047-74.C ------------------------------------------
