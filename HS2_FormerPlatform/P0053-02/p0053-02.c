//---------------------------------------------------------------------------
//
// Modul    : P0053-02.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 28.09.04/Hai
//            Version für PIC16F874/877A oder 628
//
// Änderung : Fusebit BROUWNOUT nicht mehr gesetzt
//
//
//
//
//---------------------------------------------------------------------------
#define P16F874
//#define P16F877
#define full
//#define P16F628

#ifdef P16F874
    #include "16F874.h"
#endif

#ifdef P16F877
    #include "16F877.h"
#endif


#ifdef P16F628
    #include "16F628.h"
#endif

#define CCS_PIC_C 1

#ifdef  CCS_PIC_C
#define HLTYPE_LITTLE_ENDIAN 1              // Variablen: Low-High Byte Folge
#endif


#include "hltype.h"
#include "version.h"
#include "timer.h"
#include "hs2.h"
#include "selftest.h"

#include "timer.c"
#include "hs2.c"
#include "selftest.c"
#include "init.c"

//
// Compiler-Direktiven ---------------------------------------------
//
#fuses HS,NOWDT,PROTECT,NOBROWNOUT,PUT,NOLVP
#use delay(clock=20000000)					// Erlaubt Verwendung von delay()-Funktion
#reserve 0x6D
#reserve 0xEB:0xF0
#zero_ram									// Alle Variablen werden NULL gesetzt

//------------------------------------------------------------------
//
//  Funktion    : void main( void)
//  Parameter   : -
//  Return      : -
//
// Hauptprogramm mit Endlosschleife
//
//------------------------------------------------------------------
void main( void )
{
    UBYTE ubSignal;

#ifdef P16F874
    HwInitPic16f874( );                             // Initialisierung Pic 16F874
#endif

#ifdef P16F877
    HwInitPic16f874( );                             // Initialisierung Pic 16F877
#endif

#ifdef P16F628
    HwInitPic16f628( );                             // Initialisierung Pic 16F628
#endif

    HS2InitVariables( );                            // Vorbelegen
    Hs2ReadDINs( );                                 // Dip-Switch lesen
    HS2Initparameters( );                           // Für Parameter muß MODE schon eingelesen sein
#ifdef P16F628

    if( ubDilSwitch == 0x03 )
    {
        Selftest( );                                    // selbsttest
    }

#else
    if( ubDilSwitch == 0x0F )
    {
        mHS2_SET_HS2_FULL;
        Selftest( );                                    // selbsttest
    }
    if( ubDilSwitch == 0x0E )
    {
        Selftest( );                                    // selbsttest
    }
#endif
}




//-------------------- Ende: P0053-01.C ------------------------------------------
