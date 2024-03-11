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
//
//
//
//---------------------------------------------------------------------------
#define P16F877
// #define full
// #define P16F628

#ifdef P16F877
#include "16F877.h"
#endif

#ifdef P16F628
#include "16F628.h"
#endif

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
#zero_ram // Alle Variablen werden NULL gesetzt

void main(void)
{
    int8 ubCount;

#ifdef P16F877
    HwInitPic16f877(); // Initialisierung Pic 16F874
#endif

#ifdef P16F628
    HwInitPic16f628(); // Initialisierung Pic 16F628
#endif

    HS2InitVariables();  // Vorbelegen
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
