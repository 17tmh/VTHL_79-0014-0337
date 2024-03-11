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

void Selftest(void);
int8 SelftestBoost01(void);
int8 SelftestBoost23(void);
int8 SelftestDout014(void);
int8 SelftestDout235(void);
int8 SelftestDout67Ana0(void);
int8 SelftestComRS232(void);

/*------------------------------ Ende: SELFTEST.H -------------------------------------*/
