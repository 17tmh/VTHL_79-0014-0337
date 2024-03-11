//---------------------------------------------------------------------------
//
// Modul    : P0047-89.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 03.05.05/Hai
//            Version für PIC16F877/A
//
// Änderung :
//
//---------------------------------------------------------------------------

#include "../16F877.h"

#define uint8_t  int8
#define uint16_t int16

#include "version.h"
#include "../asy232_hl.h"
#include "timer.h"
#include "mcycle.h"
#include "hs2.h"
#include "selftest.h"

#include "timer.c"
#include "hs2.c"
#include "mcycle.c"
#include "selftest.c"
#include "init.c"
#include "../asy232_hl.c"

#fuses HS, NOWDT, PROTECT, PUT, NOBROWNOUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
#reserve 0x6D
#reserve 0xEB : 0xF0
#zero_ram // Alle Variablen werden NULL gesetzt

void main()
{
    uint8_t ubSignal;
    ubSignal = 0;

WarmStart:
    HwInitPic16f874();                 // Initialisierung Pic
    Hs2InitVariables();                // Vorbelegen
    Asy232Init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen
    if (ubParm_MODE == 0x0F)           // Selbsttest ?
        Selftest();                    // Aufruf Selbsttest Funktion
    HS2InitParameters();               // Für Parameter muß MODE schon eingelesen sein
    Hs2MessageHandler(1);              // Messagehandler initialisieren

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

    // 2024-02-21 Replace 2-line-macro
    // mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
    // to show that the if only guards the first statement!!!
    if (ubParm_MODE == 0x03)
        // mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        ubMcCycle = (MC_STATE_BASIC_UNLOCKED >> 8);
    ubMcState = (MC_STATE_BASIC_UNLOCKED & 0x0FF);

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
        if (ubSignal == MC_SIGNAL_RESET)
            goto WarmStart;
        McycleStateMachine(ubSignal); // Nachricht verarbeiten
        Hs2WriteDOUTs();              // Digitale Ausgänge schreiben

        Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
    }                               // Endlosschleife
}

//-------------------- Ende: P0047-89.C ------------------------------------------
