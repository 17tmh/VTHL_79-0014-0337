//---------------------------------------------------------------------------
//
// Modul    : P0053-02.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 28.09.04/Hai
//            Version f�r PIC16F874/877A oder 628
//
// �nderung : Fusebit BROUWNOUT nicht mehr gesetzt
//
//---------------------------------------------------------------------------

#include "../16F874.h"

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

// Compiler-Direktiven ---------------------------------------------
#fuses HS, NOWDT, PROTECT, NOBROWNOUT, PUT, NOLVP
#use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
#reserve 0x6D
#reserve 0xEB : 0xF0
#zero_ram // Alle Variablen werden NULL gesetzt

//------------------------------------------------------------------
//
//  Funktion    : void main( void)
//  Parameter   : -
//  Return      : -
//
// Hauptprogramm mit Endlosschleife
//
//------------------------------------------------------------------
void main()
{
    uint8_t ubSignal;

    HwInitPic16f874();   // Initialisierung Pic 16F874
    Hs2InitVariables();  // Vorbelegen
    Hs2ReadDINs();       // Dip-Switch lesen
    HS2InitParameters(); // Für Parameter muss MODE schon eingelesen sein

    if (ubDilSwitch == 0x0F)
    {
        mHS2_SET_HS2_FULL;
        Selftest(); // selbsttest
    }
    if (ubDilSwitch == 0x0E)
    {
        Selftest(); // selbsttest
    }
}

//-------------------- Ende: P0053-01.C ------------------------------------------
