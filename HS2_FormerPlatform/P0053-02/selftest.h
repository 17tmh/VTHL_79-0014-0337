/*********************************************************************
 *
 * Modul	: SELFTEST.H
 * Autor	: Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Deklarationen und Definitionen für Selftest.C
 *
 * Datum    : 13.08.02/Hai
 *            
 *
 *********************************************************************
*/


// ERRORCODES BOOSTER


// ERRORCODES NORMAL EA's


// ERRORCODES ANALOG


// ERRORCODES COM RS232


void Selftest( void );
UBYTE SelftestBoost01( void );
UBYTE SelftestBoost23( void );
UBYTE SelftestDout014( void );
UBYTE SelftestDout235( void );
UBYTE SelftestDout67Ana0( void );
UBYTE SelftestComRS232( void );



/*------------------------------ Ende: SELFTEST.H -------------------------------------*/