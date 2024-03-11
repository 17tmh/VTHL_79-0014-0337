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

#ORG 0x1800
void Selftest(void);
#ORG 0x1800
int8 SelftestBoost01(void);
#ORG 0x1800
int8 SelftestBoost23(void);
#ORG 0x1800
int8 SelftestDout014(void);
#ORG 0x1800
int8 SelftestDout235(void);
#ORG 0x1800
int8 SelftestDout67Ana0(void);
#ORG 0x1800
int8 SelftestComRS232(void);

/*------------------------------ Ende: SELFTEST.H -------------------------------------*/