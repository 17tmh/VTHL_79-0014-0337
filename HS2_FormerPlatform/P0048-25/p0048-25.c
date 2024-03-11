//---------------------------------------------------------------------------
//
// Modul    : P0048-25.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 06.09.05/Hai
//            Version für PIC16F877/A
//
// Änderung : 3 mal blinken nach Power up
//
//---------------------------------------------------------------------------

#include "../16F877.h"

#define uint8_t  int8
#define uint16_t int16

#include "version.h"
#include "timer.h"
#include "hs2.h"
#include "selftest.h"

#include "timer.c"
#include "hs2.c"
#include "selftest.c"
#include "init.c"

#fuses HS, NOWDT, PROTECT, NOBROWNOUT, PUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
#reserve 0x6D
#reserve 0xEB : 0xF0

// Description:
// This directive zero's out all of the internal registers that may be used to hold variables
// before program execution begins.
#zero_ram // Alle Variablen werden NULL gesetzt

void main()
{
    uint8_t ubCount;

    HwInitPic16f877();   // Initialisierung Pic 16F874
    Hs2InitVariables();  // Vorbelegen
    Hs2ReadDINs();       // Dip-Switch lesen
    HS2InitParameters(); // Für Parameter muß MODE schon eingelesen sein

    // Lebenszeichen
    for (ubCount = 0; ubCount < 3; ubCount++)
    {
        // 2023-02-13: Achtung, weil der Timer-Interrupt hier schon läfut, haut das mit den 250ms
        // nicht hin.
        //             Tatsächlich sind es ca. 330ms pro DELAY_MS(250).

        mHS2_SET_DOUT5;
        Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
        DELAY_MS(250);
        mHS2_CLR_DOUT5;
        Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
        DELAY_MS(250);
    }

    while (1)
    {
    }; // Aktionen im Timerinterrupt
}

//-------------------- Ende: P0048-25.C ------------------------------------------
